#include "core/services/BankService.h"
#include <format>

namespace services
{

value::ClientId BankService::createClient(const std::string& name, const std::string& pin)
{
    auto id = value::ClientId(std::format("CL-{}", ++clientCounter_));
    auto client = std::make_shared<domain::Client>(id, name, pin);
    clients_.add(id, std::move(client));
    return id;
}

bool BankService::authenticate(const value::ClientId& clientId, const std::string& pin) const
{
    auto client = clients_.find(clientId);
    if (!client) throw exceptions::AuthenticationError();
    return client->verifyPin(pin);
}

value::AccountId BankService::createAccount(const value::ClientId& clientId, AccountType type,
                                             const std::string& accountName,
                                             value::Money overdraftOrCreditLimit,
                                             double interestRate,
                                             value::Money minBalance)
{
    auto client = clients_.find(clientId);
    if (!client) throw exceptions::BankException("Client not found");

    auto accId = value::AccountId(std::format("ACC-{}", ++accountCounter_));
    std::unique_ptr<domain::AccountBase> account;

    switch (type)
    {
    case AccountType::Checking:
        account = std::make_unique<domain::CheckingAccount>(accId, clientId, accountName, overdraftOrCreditLimit);
        break;
    case AccountType::Savings:
        account = std::make_unique<domain::SavingsAccount>(accId, clientId, accountName, interestRate, minBalance);
        break;
    case AccountType::Credit:
        account = std::make_unique<domain::CreditAccount>(accId, clientId, accountName, overdraftOrCreditLimit, interestRate);
        break;
    }

    accounts_.add(accId, std::shared_ptr<domain::AccountBase>(std::move(account)));
    client->addAccount(accId);
    return accId;
}

void BankService::deposit(const value::AccountId& accountId, value::Money amount)
{
    auto account = accounts_.find(accountId);
    if (!account) throw exceptions::AccountNotFoundError(accountId);
    account->deposit(amount);
    ledger_.record(value::OperationType::Deposit, amount);
}

void BankService::withdraw(const value::AccountId& accountId, value::Money amount)
{
    auto account = accounts_.find(accountId);
    if (!account) throw exceptions::AccountNotFoundError(accountId);
    account->withdraw(amount);
    ledger_.record(value::OperationType::Withdrawal, amount);
}

void BankService::transfer(const value::AccountId& from, const value::AccountId& to, value::Money amount)
{
    auto fromAcc = accounts_.find(from);
    auto toAcc = accounts_.find(to);
    if (!fromAcc) throw exceptions::AccountNotFoundError(from);
    if (!toAcc) throw exceptions::AccountNotFoundError(to);
    fromAcc->withdraw(amount);
    toAcc->deposit(amount);
    ledger_.record(value::OperationType::Transfer, amount);
}

value::Money BankService::getBalance(const value::AccountId& accountId) const
{
    auto account = accounts_.find(accountId);
    if (!account) throw exceptions::AccountNotFoundError(accountId);
    return account->getBalance();
}

std::vector<domain::Transaction> BankService::getHistory(const value::AccountId& accountId) const
{
    auto account = accounts_.find(accountId);
    if (!account) throw exceptions::AccountNotFoundError(accountId);
    return account->getHistory();
}

void BankService::accrueAllInterest()
{
    for (auto& account : accounts_.findAll())
    {
        account->accrueInterest();
    }
}

const domain::Client* BankService::findClient(const value::ClientId& clientId) const
{
    auto client = clients_.find(clientId);
    return client ? client.get() : nullptr;
}

const domain::AccountBase* BankService::findAccount(const value::AccountId& accountId) const
{
    auto account = accounts_.find(accountId);
    return account ? account.get() : nullptr;
}

} // namespace services
