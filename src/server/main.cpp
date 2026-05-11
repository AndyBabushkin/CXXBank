#include "server/BankServer.h"
#include <iostream>
#include <csignal>

static server::BankServer* g_server = nullptr;

void signalHandler(int) { if (g_server) g_server->stop(); }

int main(int argc, char* argv[])
{
    uint16_t port = 5000;
    for (int i = 1; i < argc - 1; ++i)
    {
        if (std::string(argv[i]) == "--port") port = static_cast<uint16_t>(std::stoi(argv[i + 1]));
    }

    services::BankService service;
    server::BankServer server(service, port);
    g_server = &server;
    std::signal(SIGINT, signalHandler);
    server.start();
    return 0;
}
