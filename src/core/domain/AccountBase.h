#pragma once

#include <vector>
#include <memory>
#include <string>
#include "core/value/AccountId.h"
#include "core/value/ClientId.h"
#include "core/value/Money.h"
#include "core/domain/Transaction.h"
#include "core/domain/AccountType.h"
#include "core/patterns/IInterestStrategy.h"

namespace domain
{

class AccountBase
{
public:
    AccountBase(value::AccountId id, value::ClientId ownerId, std::string accountName,
                std::unique_ptr<patterns::IInterestStrategy> strategy);
    AccountBase(const AccountBase&) = delete;
    AccountBase& operator=(const AccountBase&) = delete;
    AccountBase(AccountBase&&) noexcept = default;
    AccountBase& operator=(AccountBase&&) noexcept = default;
    virtual ~AccountBase() = default;

    void deposit(value::Money amount);
    virtual void withdraw(value::Money amount) = 0;
    void accrueInterest();

    value::Money getBalance() const { return balance_; }
    const value::AccountId& getId() const { return id_; }
    const value::ClientId& getOwnerId() const { return ownerId_; }
    const std::string& getName() const { return accountName_; }
    const std::vector<Transaction>& getHistory() const { return history_; }
    const patterns::IInterestStrategy* getStrategy() const { return strategy_.get(); }

    virtual services::AccountType getAccountType() const = 0;

    void setBalanceForLoad(value::Money balance) { balance_ = balance; }
    void setTransactionCounterForLoad(int counter) { transactionCounter_ = counter; }

protected:
    void addTransaction(value::OperationType type, value::Money amount,
                        std::optional<value::AccountId> source = std::nullopt,
                        std::optional<value::AccountId> target = std::nullopt);

    value::AccountId id_;
    value::ClientId ownerId_;
    value::Money balance_;
    std::string accountName_;
    std::vector<Transaction> history_;
    int transactionCounter_ = 0;
    std::unique_ptr<patterns::IInterestStrategy> strategy_;
};

} // namespace domain
