#pragma once

#include <thread>
#include <vector>
#include <atomic>
#include <mutex>
#include "core/services/BankService.h"
#include "server/RequestHandler.h"

namespace server
{

class BankServer
{
public:
    BankServer(services::BankService& service, uint16_t port);
    ~BankServer();

    void start();
    void stop();
    int activeConnections() const;

private:
    void acceptLoop();
    void handleClient(int clientFd);

    services::BankService& service_;
    uint16_t port_;
    int serverFd_{-1};
    std::mutex serviceMutex_;
    RequestHandler handler_;
    std::vector<std::thread> workers_;
    std::atomic<bool> running_{false};
    std::atomic<int> connectionCount_{0};
};

} // namespace server
