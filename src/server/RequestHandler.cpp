#include "server/RequestHandler.h"
#include "server/handlers/CreateClientHandler.h"
#include "server/handlers/AuthHandler.h"
#include "server/handlers/CreateAccountHandler.h"
#include "server/handlers/DepositHandler.h"
#include "server/handlers/WithdrawHandler.h"
#include "server/handlers/TransferHandler.h"
#include "server/handlers/GetBalanceHandler.h"
#include "server/handlers/AccrueInterestHandler.h"
#include "core/exceptions/BankExceptions.h"

namespace server
{

RequestHandler::RequestHandler()
{
    registerHandler("CREATE_CLIENT",  std::make_unique<handlers::CreateClientHandler>());
    registerHandler("AUTH",           std::make_unique<handlers::AuthHandler>());
    registerHandler("CREATE_ACCOUNT", std::make_unique<handlers::CreateAccountHandler>());
    registerHandler("DEPOSIT",        std::make_unique<handlers::DepositHandler>());
    registerHandler("WITHDRAW",       std::make_unique<handlers::WithdrawHandler>());
    registerHandler("TRANSFER",       std::make_unique<handlers::TransferHandler>());
    registerHandler("GET_BALANCE",    std::make_unique<handlers::GetBalanceHandler>());
    registerHandler("ACCRUE_INTEREST",std::make_unique<handlers::AccrueInterestHandler>());
}

void RequestHandler::registerHandler(const std::string& op,
                                      std::unique_ptr<handlers::IRequestHandler> handler)
{
    handlers_[op] = std::move(handler);
}

network::Protocol::Response RequestHandler::handle(const network::Protocol::Request& req,
                                                    services::BankService& service)
{
    network::Protocol::Response resp;
    try
    {
        auto it = handlers_.find(req.op);
        if (it != handlers_.end())
        {
            resp = it->second->handle(req.params, service);
        }
        else
        {
            resp.ok = false;
            resp.data["status"] = "error";
            resp.data["code"] = "UnknownOperation";
        }
    }
    catch (const exceptions::BankException& e)
    {
        resp.ok = false;
        resp.data["status"] = "error";
        resp.data["message"] = e.what();
    }
    return resp;
}

} // namespace server
