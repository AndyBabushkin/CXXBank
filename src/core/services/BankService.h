#pragma once

#include <memory>
#include <string>
#include <vector>
#include "core/value/ClientId.h"
#include "core/value/AccountId.h"
#include "core/value/Money.h"
#include "core/domain/Client.h"
#include "core/domain/AccountBase.h"
#include "core/storage/Repository.h"
#include "core/domain/AccountType.h"
#include "core/services/CategoryLedger.h"
#include "core/patterns/AccountFactory.h"
#include "core/patterns/ITransactionCommand.h"
#include "core/exceptions/BankExceptions.h"
#include "core/storage/IPersistence.h"

namespace services
{

class BankService
{
public:
    value::ClientId createClient(const std::string& name, const std::string& pin);
    bool authenticate(const value::ClientId& clientId, const std::string& pin) const;

    value::AccountId createAccount(const value::ClientId& clientId, AccountType type,
                                    const std::string& accountName,
                                    value::Money overdraftOrCreditLimit = value::Money(0),
                                    double interestRate = 0.0,
                                    value::Money minBalance = value::Money(0));

    void deposit(const value::AccountId& accountId, value::Money amount);
    void withdraw(const value::AccountId& accountId, value::Money amount);
    void transfer(const value::AccountId& from, const value::AccountId& to, value::Money amount);

    value::Money getBalance(const value::AccountId& accountId) const;
    std::vector<domain::Transaction> getHistory(const value::AccountId& accountId) const;
    void accrueAllInterest();

    const domain::Client* findClient(const value::ClientId& clientId) const;
    const domain::AccountBase* findAccount(const value::AccountId& accountId) const;

    services::CategoryLedger& ledger() { return ledger_; }

    void undoLast();

    void setPersistence(std::shared_ptr<storage::IPersistence> persistence) { persistence_ = std::move(persistence); }
    void loadFromPersistence();
    void saveToPersistence() const;

private:
    void persistIfNeeded() const;

    storage::Repository<value::ClientId, domain::Client> clients_;
    storage::Repository<value::AccountId, domain::AccountBase> accounts_;
    services::CategoryLedger ledger_;
    std::vector<std::unique_ptr<patterns::ITransactionCommand>> commandHistory_;
    int clientCounter_ = 0;
    int accountCounter_ = 0;
    std::shared_ptr<storage::IPersistence> persistence_;
};

} // namespace services
