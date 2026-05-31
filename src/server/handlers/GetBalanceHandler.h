#pragma once

#include "server/handlers/IRequestHandler.h"
#include "core/value/AccountId.h"

namespace server::handlers
{

class GetBalanceHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& params,
                                        services::BankService& service) override
    {
        auto bal = service.getBalance(value::AccountId(params["accountId"].get<std::string>()));
        network::Protocol::Response resp;
        resp.ok = true;
        resp.data["status"] = "ok";
        resp.data["balanceKopecks"] = bal.kopecks();
        return resp;
    }
};

} // namespace server::handlers
