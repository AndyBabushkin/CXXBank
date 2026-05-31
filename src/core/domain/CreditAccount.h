#pragma once

#include "core/domain/AccountBase.h"
#include "core/exceptions/BankExceptions.h"
#include "core/patterns/IInterestStrategy.h"

namespace domain
{

class CreditAccount final : public AccountBase
{
public:
    CreditAccount(value::AccountId id, value::ClientId ownerId,
                  std::string accountName, value::Money creditLimit, double interestRate)
        : AccountBase(std::move(id), std::move(ownerId), std::move(accountName),
                      std::make_unique<patterns::CreditInterestStrategy>(interestRate)),
          creditLimit_(creditLimit) {}

    void withdraw(value::Money amount) override
    {
        if (amount.isNegative())
            throw exceptions::BankException("Cannot withdraw negative amount");
        auto maxDebt = value::Money(-creditLimit_.kopecks());
        if (balance_ - amount < maxDebt)
            throw exceptions::LimitExceededError(creditLimit_, amount);
        balance_ -= amount;
        addTransaction(value::OperationType::Withdrawal, amount, std::optional(id_), std::nullopt);
    }

    services::AccountType getAccountType() const override { return services::AccountType::Credit; }
    value::Money getCreditLimit() const { return creditLimit_; }
    double getInterestRate() const { return strategy_->getRate(); }

private:
    value::Money creditLimit_;
};

} // namespace domain
