#pragma once

#include "core/domain/AccountBase.h"
#include "core/exceptions/BankExceptions.h"
#include "core/patterns/IInterestStrategy.h"

namespace domain
{

class CheckingAccount final : public AccountBase
{
public:
    CheckingAccount(value::AccountId id, value::ClientId ownerId,
                    std::string accountName, value::Money overdraftLimit)
        : AccountBase(std::move(id), std::move(ownerId), std::move(accountName),
                      std::make_unique<patterns::NoInterestStrategy>()),
          overdraftLimit_(overdraftLimit) {}

    void withdraw(value::Money amount) override
    {
        if (amount.isNegative())
            throw exceptions::BankException("Cannot withdraw negative amount");
        if (balance_ - amount < value::Money(-overdraftLimit_.kopecks()))
            throw exceptions::InsufficientFundsError(balance_, amount);
        balance_ -= amount;
        addTransaction(value::OperationType::Withdrawal, amount, std::optional(id_), std::nullopt);
    }

    services::AccountType getAccountType() const override { return services::AccountType::Checking; }
    value::Money getOverdraftLimit() const { return overdraftLimit_; }

private:
    value::Money overdraftLimit_;
};

} // namespace domain
