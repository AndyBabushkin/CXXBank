#pragma once

#include "server/handlers/IRequestHandler.h"
#include "core/value/ClientId.h"

namespace server::handlers
{

class AuthHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& params,
                                        services::BankService& service) override
    {
        auto ok = service.authenticate(value::ClientId(params["clientId"].get<std::string>()),
                                       params["pin"].get<std::string>());
        network::Protocol::Response resp;
        resp.ok = ok;
        resp.data["status"] = ok ? "ok" : "error";
        resp.data["success"] = ok;
        return resp;
    }
};

} // namespace server::handlers
