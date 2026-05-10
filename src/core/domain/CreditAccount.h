#pragma once

#include "core/domain/AccountBase.h"
#include "core/exceptions/BankExceptions.h"

namespace domain
{

class CreditAccount final : public AccountBase
{
public:
    CreditAccount(value::AccountId id, value::ClientId ownerId,
                  std::string accountName, value::Money creditLimit, double interestRate)
        : AccountBase(std::move(id), std::move(ownerId), std::move(accountName)),
          creditLimit_(creditLimit), interestRate_(interestRate) {}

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

    void accrueInterest() override
    {
        if (balance_.isNegative())
        {
            auto interest = value::Money(static_cast<int64_t>(
                static_cast<double>(-balance_.kopecks()) * interestRate_));
            balance_ -= interest;
            addTransaction(value::OperationType::Interest, interest, std::nullopt, std::optional(id_));
        }
    }

    value::Money getCreditLimit() const { return creditLimit_; }
    double getInterestRate() const { return interestRate_; }

private:
    value::Money creditLimit_;
    double interestRate_;
};

} // namespace domain
