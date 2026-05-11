#pragma once

#include "core/network/Protocol.h"
#include "core/services/BankService.h"

namespace server
{

class RequestHandler
{
public:
    static network::Protocol::Response handle(const network::Protocol::Request& req,
                                               services::BankService& service);
};

} // namespace server
