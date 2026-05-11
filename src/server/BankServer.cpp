#include "server/BankServer.h"
#include "server/RequestHandler.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>

namespace server
{

BankServer::BankServer(services::BankService& service, uint16_t port)
    : service_(service), port_(port) {}

BankServer::~BankServer() { stop(); }

void BankServer::start()
{
    serverFd_ = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(serverFd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port_);

    bind(serverFd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    listen(serverFd_, 5);
    running_ = true;
    std::cout << "BankServer listening on port " << port_ << std::endl;
    acceptLoop();
}

void BankServer::stop()
{
    running_ = false;
    if (serverFd_ >= 0) { close(serverFd_); serverFd_ = -1; }
    for (auto& w : workers_) if (w.joinable()) w.join();
    workers_.clear();
}

int BankServer::activeConnections() const { return connectionCount_.load(); }

void BankServer::acceptLoop()
{
    while (running_)
    {
        auto clientFd = accept(serverFd_, nullptr, nullptr);
        if (clientFd < 0) break;
        connectionCount_++;
        workers_.emplace_back(&BankServer::handleClient, this, clientFd);
    }
}

void BankServer::handleClient(int clientFd)
{
    char buf[4096];
    while (running_)
    {
        auto n = read(clientFd, buf, sizeof(buf) - 1);
        if (n <= 0) break;
        buf[n] = '\0';
        std::string line(buf);
        if (!line.empty() && line.back() == '\n') line.pop_back();

        auto req = network::Protocol::parseRequest(line);
        std::lock_guard<std::mutex> lock(serviceMutex_);
        auto resp = RequestHandler::handle(req, service_);
        auto out = network::Protocol::serializeResponse(resp);
        write(clientFd, out.c_str(), out.size());
    }
    close(clientFd);
    connectionCount_--;
}

} // namespace server
