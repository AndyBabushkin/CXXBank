#pragma once

#include "core/domain/AccountBase.h"
#include "core/exceptions/BankExceptions.h"
#include "core/patterns/IInterestStrategy.h"

namespace domain
{

class SavingsAccount final : public AccountBase
{
public:
    SavingsAccount(value::AccountId id, value::ClientId ownerId,
                   std::string accountName, double interestRate, value::Money minBalance)
        : AccountBase(std::move(id), std::move(ownerId), std::move(accountName),
                      std::make_unique<patterns::SavingsInterestStrategy>(interestRate)),
          minBalance_(minBalance) {}

    void withdraw(value::Money amount) override
    {
        if (amount.isNegative())
            throw exceptions::BankException("Cannot withdraw negative amount");
        if (balance_ - amount < minBalance_)
            throw exceptions::InsufficientFundsError(balance_, amount);
        balance_ -= amount;
        addTransaction(value::OperationType::Withdrawal, amount, std::optional(id_), std::nullopt);
    }

    services::AccountType getAccountType() const override { return services::AccountType::Savings; }
    double getInterestRate() const { return strategy_->getRate(); }
    value::Money getMinBalance() const { return minBalance_; }

private:
    value::Money minBalance_;
};

} // namespace domain
