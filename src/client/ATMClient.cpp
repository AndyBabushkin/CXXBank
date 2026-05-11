#include "client/ATMClient.h"
#include "core/exceptions/BankExceptions.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

namespace client
{

ATMClient::ATMClient(const std::string& host, uint16_t port)
    : host_(host), port_(port) {}

ATMClient::~ATMClient() { disconnect(); }

bool ATMClient::connect()
{
    socketFd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFd_ < 0) return false;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    inet_pton(AF_INET, host_.c_str(), &addr.sin_addr);

    if (::connect(socketFd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0)
    {
        close(socketFd_);
        socketFd_ = -1;
        return false;
    }
    return true;
}

void ATMClient::disconnect()
{
    if (socketFd_ >= 0) { close(socketFd_); socketFd_ = -1; }
}

network::Protocol::Response ATMClient::sendSync(const network::Protocol::Request& req)
{
    auto msg = network::Protocol::serializeRequest(req);
    std::lock_guard<std::mutex> lock(socketMutex_);
    write(socketFd_, msg.c_str(), msg.size());

    char buf[4096];
    auto n = read(socketFd_, buf, sizeof(buf) - 1);
    if (n <= 0) throw exceptions::NetworkError("Connection lost");
    buf[n] = '\0';
    std::string line(buf);
    if (!line.empty() && line.back() == '\n') line.pop_back();
    return network::Protocol::parseResponse(line);
}

std::future<network::Protocol::Response> ATMClient::sendAsync(network::Protocol::Request req)
{
    return std::async(std::launch::async, [this, req = std::move(req)]() mutable
    {
        return sendSync(req);
    });
}

std::future<bool> ATMClient::authenticateAsync(const value::ClientId& clientId, const std::string& pin)
{
    return std::async(std::launch::async, [this, clientId, pin]()
    {
        network::Protocol::Request req;
        req.op = "AUTH";
        nlohmann::json p;
        p["clientId"] = clientId.value();
        p["pin"] = pin;
        req.params = std::move(p);
        auto resp = sendSync(req);
        return resp.ok;
    });
}

std::future<value::Money> ATMClient::getBalanceAsync(const value::AccountId& accountId)
{
    return std::async(std::launch::async, [this, accountId]()
    {
        network::Protocol::Request req;
        req.op = "GET_BALANCE";
        nlohmann::json p;
        p["accountId"] = accountId.value();
        req.params = std::move(p);
        auto resp = sendSync(req);
        return value::Money(resp.data["balanceKopecks"].get<int64_t>());
    });
}

std::future<value::Money> ATMClient::depositAsync(const value::AccountId& accountId, value::Money amount)
{
    return std::async(std::launch::async, [this, accountId, amount]()
    {
        network::Protocol::Request req;
        req.op = "DEPOSIT";
        nlohmann::json p;
        p["accountId"] = accountId.value();
        p["amountKopecks"] = amount.kopecks();
        req.params = std::move(p);
        auto resp = sendSync(req);
        return value::Money(resp.data["newBalanceKopecks"].get<int64_t>());
    });
}

std::future<value::Money> ATMClient::withdrawAsync(const value::AccountId& accountId, value::Money amount)
{
    return std::async(std::launch::async, [this, accountId, amount]()
    {
        network::Protocol::Request req;
        req.op = "WITHDRAW";
        nlohmann::json p;
        p["accountId"] = accountId.value();
        p["amountKopecks"] = amount.kopecks();
        req.params = std::move(p);
        auto resp = sendSync(req);
        return value::Money(resp.data["newBalanceKopecks"].get<int64_t>());
    });
}

std::future<bool> ATMClient::transferAsync(const value::AccountId& from, const value::AccountId& to, value::Money amount)
{
    return std::async(std::launch::async, [this, from, to, amount]()
    {
        network::Protocol::Request req;
        req.op = "TRANSFER";
        nlohmann::json p;
        p["fromAccountId"] = from.value();
        p["toAccountId"] = to.value();
        p["amountKopecks"] = amount.kopecks();
        req.params = std::move(p);
        auto resp = sendSync(req);
        return resp.ok;
    });
}

} // namespace client
