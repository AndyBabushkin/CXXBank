#pragma once

#include "server/handlers/IRequestHandler.h"
#include "core/value/ClientId.h"

namespace server::handlers
{

class CreateClientHandler final : public IRequestHandler
{
public:
    network::Protocol::Response handle(const network::Protocol::Json& params,
                                        services::BankService& service) override
    {
        auto id = service.createClient(params["name"].get<std::string>(),
                                       params["pin"].get<std::string>());
        network::Protocol::Response resp;
        resp.ok = true;
        resp.data["status"] = "ok";
        resp.data["clientId"] = id.value();
        return resp;
    }
};

} // namespace server::handlers
