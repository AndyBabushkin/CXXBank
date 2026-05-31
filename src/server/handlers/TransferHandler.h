#pragma once

#include "server/handlers/IRequestHandler.h"
#include "core/value/AccountId.h"
#include "core/value/Money.h"

namespace server::handlers
{

class TransferHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& params,
                                        services::BankService& service) override
    {
        service.transfer(value::AccountId(params["fromAccountId"].get<std::string>()),
                         value::AccountId(params["toAccountId"].get<std::string>()),
                         value::Money(params["amountKopecks"].get<int64_t>()));
        network::Protocol::Response resp;
        resp.ok = true;
        resp.data["status"] = "ok";
        return resp;
    }
};

} // namespace server::handlers
