#pragma once

#include <string>
#include <future>
#include <mutex>
#include "core/network/Protocol.h"
#include "core/value/ClientId.h"
#include "core/value/AccountId.h"
#include "core/value/Money.h"
#include "core/domain/Transaction.h"

namespace client
{

class ATMClient
{
public:
    ATMClient(const std::string& host, uint16_t port);
    ~ATMClient();

    bool connect();
    void disconnect();

    std::future<network::Protocol::Response> sendAsync(network::Protocol::Request req);

    std::future<bool> authenticateAsync(const value::ClientId& clientId, const std::string& pin);
    std::future<value::Money> getBalanceAsync(const value::AccountId& accountId);
    std::future<value::Money> depositAsync(const value::AccountId& accountId, value::Money amount);
    std::future<value::Money> withdrawAsync(const value::AccountId& accountId, value::Money amount);
    std::future<bool> transferAsync(const value::AccountId& from, const value::AccountId& to, value::Money amount);

private:
    network::Protocol::Response sendSync(const network::Protocol::Request& req);

    std::string host_;
    uint16_t port_;
    int socketFd_{-1};
    std::mutex socketMutex_;
};

} // namespace client
