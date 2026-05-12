#pragma once

#include <memory>
#include <string>
#include "core/value/Money.h"
#include "core/value/AccountId.h"
#include "core/value/OperationType.h"
#include "core/storage/Repository.h"
#include "core/domain/AccountBase.h"
#include "core/domain/Client.h"
#include "core/exceptions/BankExceptions.h"
#include "core/services/CategoryLedger.h"

namespace patterns
{

class ITransactionCommand
{
public:
    virtual ~ITransactionCommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual value::OperationType type() const = 0;
    virtual value::Money amount() const = 0;
};

class DepositCommand final : public ITransactionCommand
{
public:
    DepositCommand(storage::Repository<value::AccountId, domain::AccountBase>& accounts,
                   services::CategoryLedger& ledger,
                   const value::AccountId& accountId, value::Money amount)
        : accounts_(accounts), ledger_(ledger), accountId_(accountId), amount_(amount) {}

    void execute() override
    {
        auto account = accounts_.find(accountId_);
        if (!account) throw exceptions::AccountNotFoundError(accountId_);
        account->deposit(amount_);
        ledger_.record(value::OperationType::Deposit, amount_);
    }

    void undo() override
    {
        auto account = accounts_.find(accountId_);
        if (!account) throw exceptions::AccountNotFoundError(accountId_);
        account->withdraw(amount_);
    }

    value::OperationType type() const override { return value::OperationType::Deposit; }
    value::Money amount() const override { return amount_; }

private:
    storage::Repository<value::AccountId, domain::AccountBase>& accounts_;
    services::CategoryLedger& ledger_;
    value::AccountId accountId_;
    value::Money amount_;
};

class WithdrawCommand final : public ITransactionCommand
{
public:
    WithdrawCommand(storage::Repository<value::AccountId, domain::AccountBase>& accounts,
                    services::CategoryLedger& ledger,
                    const value::AccountId& accountId, value::Money amount)
        : accounts_(accounts), ledger_(ledger), accountId_(accountId), amount_(amount) {}

    void execute() override
    {
        auto account = accounts_.find(accountId_);
        if (!account) throw exceptions::AccountNotFoundError(accountId_);
        account->withdraw(amount_);
        ledger_.record(value::OperationType::Withdrawal, amount_);
    }

    void undo() override
    {
        auto account = accounts_.find(accountId_);
        if (!account) throw exceptions::AccountNotFoundError(accountId_);
        account->deposit(amount_);
    }

    value::OperationType type() const override { return value::OperationType::Withdrawal; }
    value::Money amount() const override { return amount_; }

private:
    storage::Repository<value::AccountId, domain::AccountBase>& accounts_;
    services::CategoryLedger& ledger_;
    value::AccountId accountId_;
    value::Money amount_;
};

class TransferCommand final : public ITransactionCommand
{
public:
    TransferCommand(storage::Repository<value::AccountId, domain::AccountBase>& accounts,
                    services::CategoryLedger& ledger,
                    const value::AccountId& from, const value::AccountId& to, value::Money amount)
        : accounts_(accounts), ledger_(ledger), from_(from), to_(to), amount_(amount) {}

    void execute() override
    {
        auto fromAcc = accounts_.find(from_);
        auto toAcc = accounts_.find(to_);
        if (!fromAcc) throw exceptions::AccountNotFoundError(from_);
        if (!toAcc) throw exceptions::AccountNotFoundError(to_);
        fromAcc->withdraw(amount_);
        toAcc->deposit(amount_);
        ledger_.record(value::OperationType::Transfer, amount_);
    }

    void undo() override
    {
        auto fromAcc = accounts_.find(from_);
        auto toAcc = accounts_.find(to_);
        if (!fromAcc) throw exceptions::AccountNotFoundError(from_);
        if (!toAcc) throw exceptions::AccountNotFoundError(to_);
        toAcc->withdraw(amount_);
        fromAcc->deposit(amount_);
    }

    value::OperationType type() const override { return value::OperationType::Transfer; }
    value::Money amount() const override { return amount_; }

private:
    storage::Repository<value::AccountId, domain::AccountBase>& accounts_;
    services::CategoryLedger& ledger_;
    value::AccountId from_;
    value::AccountId to_;
    value::Money amount_;
};

} // namespace patterns
