#pragma once

#include "server/handlers/IRequestHandler.h"
#include "core/value/AccountId.h"
#include "core/value/Money.h"

namespace server::handlers
{

class WithdrawHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& params,
                                        services::BankService& service) override
    {
        service.withdraw(value::AccountId(params["accountId"].get<std::string>()),
                         value::Money(params["amountKopecks"].get<int64_t>()));
        auto bal = service.getBalance(value::AccountId(params["accountId"].get<std::string>()));
        network::Protocol::Response resp;
        resp.ok = true;
        resp.data["status"] = "ok";
        resp.data["newBalanceKopecks"] = bal.kopecks();
        return resp;
    }
};

} // namespace server::handlers
