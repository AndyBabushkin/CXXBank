# CXXBank

Банковский симулятор на C++20 — сервер + 2 ATM-клиента, общаются по TCP через JSON.

## Что умеет

- Создание клиентов и счетов (дебетовый, сберегательный, кредитный)
- Пополнение, снятие, перевод между счетами
- Начисление процентов (у каждого типа счета своя стратегия)
- Отмена последней операции (undo)
- Асинхронные запросы от ATM-клиента к серверу
- Корутина для генерации отчёта по счёту
- Всё это крутится в Docker-контейнерах

## Сборка

Нужен CMake 3.20+, GCC 13+ (с поддержкой корутин).

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

Запуск тестов:
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=ON
cmake --build . -j$(nproc)
ctest --output-on-failure
```

## Запуск локально

Терминал 1 — сервер:
```bash
./build/CXXBankServer --port 5000
```

Терминал 2 — клиент:
```bash
./build/CXXBankClient --host 127.0.0.1 --port 5000
```

## Запуск через Docker

```bash
cd docker
docker compose up --build
```

Подключиться к ATM:
```bash
docker attach cxxbank-atm-1
# или
docker attach cxxbank-atm-2
```

## Архитектура

```
src/
├── core/
│   ├── value/          — Money, ClientId, AccountId, TransactionId, OperationType
│   ├── domain/         — Client, AccountBase, CheckingAccount, SavingsAccount, CreditAccount, Transaction
│   ├── exceptions/     — BankException + 5 наследников
│   ├── storage/        — Repository<Id,Entity>, IPersistence, FilePersistence
│   ├── services/       — BankService (Facade), CategoryLedger, AccountType
│   ├── network/        — Protocol (JSON serialization)
│   ├── patterns/       — IInterestStrategy (Strategy), AccountFactory (Factory Method), ITransactionCommand (Command)
│   ├── coroutines/     — task<T>, FutureAwaiter, ReportGenerator
│   └── utils/          — Functional (accumulateByCategory, filterAndSort), HashUtils (FNV-1a)
├── server/             — BankServer (TCP, threads, mutex), RequestHandler, main.cpp
└── client/             — ATMClient (std::async), ConsoleUI, main.cpp
```

## Паттерны

| Паттерн | Где | Зачем |
|---------|-----|-------|
| Strategy | IInterestStrategy → Savings/Credit/NoInterest | Разные формулы процентов, OCP |
| Factory Method | AccountFactory | Создание счетов без switch в BankService |
| Command | DepositCommand, WithdrawCommand, TransferCommand | Undo, логирование, очередь |
| Facade | BankService | Один интерфейс ко всем подсистемам |

## SOLID

- **SRP** — каждый класс делает одну вещь (Money — хранит копейки, CategoryLedger — считает итоги)
- **OCP** — новый тип процентов = новый IInterestStrategy, новый тип счета = новый case в AccountFactory
- **LSP** — CheckingAccount/SavingsAccount/CreditAccount подставляются вместо AccountBase
- **ISP** — IPersistence с одним методом save/load, IInterestStrategy с одним calculateInterest
- **DIP** — BankService зависит от IInterestStrategy (абстракция), а не от конкретных стратегий

## C++20 фичи

- Корутины (`co_await`, `co_return`, `task<T>`, `FutureAwaiter`)
- `std::format`, `std::chrono`, `std::strong_ordering`
- `std::unique_ptr`, `std::shared_ptr`, `std::optional`
- `std::async`, `std::future`, `std::mutex`, `std::lock_guard`
- Шаблоны с концептами (`Repository<Id, Entity>`)
- `std::formatter<Money>` — кастомный форматтер
- FNV-1a хеш для PIN
