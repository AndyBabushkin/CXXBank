#pragma once

#include <chrono>
#include <optional>
#include "core/value/TransactionId.h"
#include "core/value/OperationType.h"
#include "core/value/Money.h"
#include "core/value/AccountId.h"

namespace domain
{

struct Transaction
{
    value::TransactionId id;
    value::OperationType type{value::OperationType::Deposit};
    value::Money amount;
    std::chrono::system_clock::time_point timestamp{std::chrono::system_clock::now()};
    std::optional<value::AccountId> sourceAccount;
    std::optional<value::AccountId> targetAccount;
};

} // namespace domain
