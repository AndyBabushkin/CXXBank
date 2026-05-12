#pragma once

#include <memory>
#include <string>
#include "core/domain/CheckingAccount.h"
#include "core/domain/SavingsAccount.h"
#include "core/domain/CreditAccount.h"
#include "core/services/AccountType.h"
#include "core/value/ClientId.h"
#include "core/value/AccountId.h"
#include "core/value/Money.h"

namespace patterns
{

class AccountFactory
{
public:
    static std::unique_ptr<domain::AccountBase> create(
        services::AccountType type,
        value::AccountId id,
        value::ClientId ownerId,
        const std::string& accountName,
        value::Money overdraftOrCreditLimit = value::Money(0),
        double interestRate = 0.0,
        value::Money minBalance = value::Money(0))
    {
        switch (type)
        {
        case services::AccountType::Checking:
            return std::make_unique<domain::CheckingAccount>(
                std::move(id), std::move(ownerId), accountName, overdraftOrCreditLimit);
        case services::AccountType::Savings:
            return std::make_unique<domain::SavingsAccount>(
                std::move(id), std::move(ownerId), accountName, interestRate, minBalance);
        case services::AccountType::Credit:
            return std::make_unique<domain::CreditAccount>(
                std::move(id), std::move(ownerId), accountName, overdraftOrCreditLimit, interestRate);
        }
        return nullptr;
    }
};

} // namespace patterns
