#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include "core/network/Protocol.h"
#include "core/services/BankService.h"
#include "server/handlers/IRequestHandler.h"

namespace server
{

class RequestHandler
{
public:
    RequestHandler();

    network::Protocol::Response handle(const network::Protocol::Request& req,
                                        services::BankService& service);

private:
    void registerHandler(const std::string& op, std::unique_ptr<handlers::IRequestHandler> handler);

    std::unordered_map<std::string, std::unique_ptr<handlers::IRequestHandler>> handlers_;
};

} // namespace server
