#include "core/domain/AccountBase.h"
#include "core/exceptions/BankExceptions.h"
#include <format>

namespace domain
{

AccountBase::AccountBase(value::AccountId id, value::ClientId ownerId, std::string accountName,
                         std::unique_ptr<patterns::IInterestStrategy> strategy)
    : id_(std::move(id)), ownerId_(std::move(ownerId)),
      accountName_(std::move(accountName)), strategy_(std::move(strategy)) {}

void AccountBase::deposit(value::Money amount)
{
    if (amount.isNegative())
        throw exceptions::BankException("Cannot deposit negative amount");
    balance_ += amount;
    addTransaction(value::OperationType::Deposit, amount, std::nullopt, std::optional(id_));
}

void AccountBase::accrueInterest()
{
    auto interest = strategy_->calculateInterest(balance_);
    if (interest != value::Money::zero())
    {
        balance_ += interest;
        addTransaction(value::OperationType::Interest, interest, std::nullopt, std::optional(id_));
    }
}

void AccountBase::addTransaction(value::OperationType type, value::Money amount,
                                  std::optional<value::AccountId> source,
                                  std::optional<value::AccountId> target)
{
    Transaction tx;
    tx.id = value::TransactionId(std::format("TX-{}", ++transactionCounter_));
    tx.type = type;
    tx.amount = amount;
    tx.timestamp = std::chrono::system_clock::now();
    tx.sourceAccount = std::move(source);
    tx.targetAccount = std::move(target);
    history_.push_back(std::move(tx));
}

} // namespace domain
