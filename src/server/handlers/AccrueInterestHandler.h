#pragma once

#include "server/handlers/IRequestHandler.h"

namespace server::handlers
{

class AccrueInterestHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& /*params*/,
                                        services::BankService& service) override
    {
        service.accrueAllInterest();
        network::Protocol::Response resp;
        resp.ok = true;
        resp.data["status"] = "ok";
        return resp;
    }
};

} // namespace server::handlers
