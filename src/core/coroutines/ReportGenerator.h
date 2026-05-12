#pragma once

#include <string>
#include <format>
#include "core/coroutines/Task.h"
#include "core/coroutines/FutureAwaiter.h"
#include "client/ATMClient.h"
#include "core/value/AccountId.h"
#include "core/value/Money.h"
#include "core/utils/Functional.h"

namespace coroutines
{

inline task<std::string> generateAccountReport(const value::AccountId& id, client::ATMClient& atmClient)
{
    auto balance = co_await FutureAwaiter<value::Money>(atmClient.getBalanceAsync(id));

    auto report = std::format("Account Report: {}\nBalance: {}\n", id.value(), balance.toString());
    co_return report;
}

} // namespace coroutines
