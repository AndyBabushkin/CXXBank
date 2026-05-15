#pragma once

#include "server/handlers/IRequestHandler.h"
#include "core/value/ClientId.h"
#include "core/value/Money.h"
#include "core/services/AccountType.h"

namespace server::handlers
{

class CreateAccountHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& params,
                                        services::BankService& service) override
    {
        auto type = static_cast<services::AccountType>(params["accountType"].get<int>());
        auto id = service.createAccount(
            value::ClientId(params["clientId"].get<std::string>()),
            type,
            params.value("accountName", ""),
            value::Money(params.value("overdraftKopecks", 0)),
            params.value("interestRate", 0.0),
            value::Money(params.value("minBalanceKopecks", 0)));
        network::Protocol::Response resp;
        resp.ok = true;
        resp.data["status"] = "ok";
        resp.data["accountId"] = id.value();
        return resp;
    }
};

} // namespace server::handlers
