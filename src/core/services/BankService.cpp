#include "core/services/BankService.h"
#include <format>

namespace services
{

value::ClientId BankService::createClient(const std::string& name, const std::string& pin)
{
    auto id = value::ClientId(std::format("CL-{}", ++clientCounter_));
    auto client = std::make_shared<domain::Client>(id, name, pin);
    clients_.add(id, std::move(client));
    persistIfNeeded();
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
    auto account = patterns::AccountFactory::create(
        type, accId, clientId, accountName,
        overdraftOrCreditLimit, interestRate, minBalance);

    accounts_.add(accId, std::shared_ptr<domain::AccountBase>(std::move(account)));
    client->addAccount(accId);
    persistIfNeeded();
    return accId;
}

void BankService::deposit(const value::AccountId& accountId, value::Money amount)
{
    auto cmd = std::make_unique<patterns::DepositCommand>(accounts_, ledger_, accountId, amount);
    cmd->execute();
    commandHistory_.push_back(std::move(cmd));
    persistIfNeeded();
}

void BankService::withdraw(const value::AccountId& accountId, value::Money amount)
{
    auto cmd = std::make_unique<patterns::WithdrawCommand>(accounts_, ledger_, accountId, amount);
    cmd->execute();
    commandHistory_.push_back(std::move(cmd));
    persistIfNeeded();
}

void BankService::transfer(const value::AccountId& from, const value::AccountId& to, value::Money amount)
{
    auto cmd = std::make_unique<patterns::TransferCommand>(accounts_, ledger_, from, to, amount);
    cmd->execute();
    commandHistory_.push_back(std::move(cmd));
    persistIfNeeded();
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
    persistIfNeeded();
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

void BankService::undoLast()
{
    if (commandHistory_.empty()) return;
    commandHistory_.back()->undo();
    commandHistory_.pop_back();
    persistIfNeeded();
}

void BankService::loadFromPersistence()
{
    if (!persistence_) return;
    persistence_->load(clients_, accounts_, clientCounter_, accountCounter_);
}

void BankService::saveToPersistence() const
{
    if (!persistence_) return;
    persistence_->save(clients_, accounts_, clientCounter_, accountCounter_);
}

void BankService::persistIfNeeded() const
{
    saveToPersistence();
}

} // namespace services
