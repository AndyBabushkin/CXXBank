#include "server/RequestHandler.h"
#include "core/exceptions/BankExceptions.h"

namespace server
{

network::Protocol::Response RequestHandler::handle(const network::Protocol::Request& req,
                                                    services::BankService& service)
{
    network::Protocol::Response resp;
    try
    {
        auto& p = req.params;
        if (req.op == "CREATE_CLIENT")
        {
            auto id = service.createClient(p["name"].get<std::string>(), p["pin"].get<std::string>());
            resp.ok = true;
            resp.data["status"] = "ok";
            resp.data["clientId"] = id.value();
        }
        else if (req.op == "AUTH")
        {
            auto ok = service.authenticate(value::ClientId(p["clientId"].get<std::string>()),
                                            p["pin"].get<std::string>());
            resp.ok = ok;
            resp.data["status"] = ok ? "ok" : "error";
            resp.data["success"] = ok;
        }
        else if (req.op == "CREATE_ACCOUNT")
        {
            auto type = static_cast<services::AccountType>(p["accountType"].get<int>());
            auto id = service.createAccount(
                value::ClientId(p["clientId"].get<std::string>()),
                type,
                p.value("accountName", ""),
                value::Money(p.value("overdraftKopecks", 0)),
                p.value("interestRate", 0.0),
                value::Money(p.value("minBalanceKopecks", 0)));
            resp.ok = true;
            resp.data["status"] = "ok";
            resp.data["accountId"] = id.value();
        }
        else if (req.op == "DEPOSIT")
        {
            service.deposit(value::AccountId(p["accountId"].get<std::string>()),
                           value::Money(p["amountKopecks"].get<int64_t>()));
            auto bal = service.getBalance(value::AccountId(p["accountId"].get<std::string>()));
            resp.ok = true;
            resp.data["status"] = "ok";
            resp.data["newBalanceKopecks"] = bal.kopecks();
        }
        else if (req.op == "WITHDRAW")
        {
            service.withdraw(value::AccountId(p["accountId"].get<std::string>()),
                            value::Money(p["amountKopecks"].get<int64_t>()));
            auto bal = service.getBalance(value::AccountId(p["accountId"].get<std::string>()));
            resp.ok = true;
            resp.data["status"] = "ok";
            resp.data["newBalanceKopecks"] = bal.kopecks();
        }
        else if (req.op == "TRANSFER")
        {
            service.transfer(value::AccountId(p["fromAccountId"].get<std::string>()),
                           value::AccountId(p["toAccountId"].get<std::string>()),
                           value::Money(p["amountKopecks"].get<int64_t>()));
            resp.ok = true;
            resp.data["status"] = "ok";
        }
        else if (req.op == "GET_BALANCE")
        {
            auto bal = service.getBalance(value::AccountId(p["accountId"].get<std::string>()));
            resp.ok = true;
            resp.data["status"] = "ok";
            resp.data["balanceKopecks"] = bal.kopecks();
        }
        else if (req.op == "ACCRUE_INTEREST")
        {
            service.accrueAllInterest();
            resp.ok = true;
            resp.data["status"] = "ok";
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
