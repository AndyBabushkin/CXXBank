#pragma once

#include "core/domain/AccountBase.h"
#include "core/exceptions/BankExceptions.h"

namespace domain
{

class SavingsAccount final : public AccountBase
{
public:
    SavingsAccount(value::AccountId id, value::ClientId ownerId,
                   std::string accountName, double interestRate, value::Money minBalance)
        : AccountBase(std::move(id), std::move(ownerId), std::move(accountName)),
          interestRate_(interestRate), minBalance_(minBalance) {}

    void withdraw(value::Money amount) override
    {
        if (amount.isNegative())
            throw exceptions::BankException("Cannot withdraw negative amount");
        if (balance_ - amount < minBalance_)
            throw exceptions::InsufficientFundsError(balance_, amount);
        balance_ -= amount;
        addTransaction(value::OperationType::Withdrawal, amount, std::optional(id_), std::nullopt);
    }

    void accrueInterest() override
    {
        if (balance_ > value::Money::zero())
        {
            auto interest = value::Money(static_cast<int64_t>(
                static_cast<double>(balance_.kopecks()) * interestRate_));
            balance_ += interest;
            addTransaction(value::OperationType::Interest, interest, std::nullopt, std::optional(id_));
        }
    }

    double getInterestRate() const { return interestRate_; }
    value::Money getMinBalance() const { return minBalance_; }

private:
    double interestRate_;
    value::Money minBalance_;
};

} // namespace domain
