#pragma once

#include "core/network/Protocol.h"
#include "core/services/BankService.h"

namespace server::handlers
{

class IRequestHandler
{
public:
    virtual ~IRequestHandler() = default;

    virtual network::Protocol::Response handle(const network::Protocol::Json& params,
                                                services::BankService& service) = 0;
};

} // namespace server::handlers
