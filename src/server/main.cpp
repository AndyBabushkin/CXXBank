#include "server/BankServer.h"
#include "core/storage/FilePersistence.h"
#include <iostream>
#include <csignal>
#include <cstdlib>

static server::BankServer* g_server = nullptr;

void signalHandler(int) { if (g_server) g_server->stop(); }

int main(int argc, char* argv[])
{
    uint16_t port = 5000;
    std::string dataPath = "/data";

    for (int i = 1; i < argc - 1; ++i)
    {
        std::string arg(argv[i]);
        if (arg == "--port") port = static_cast<uint16_t>(std::stoi(argv[i + 1]));
        else if (arg == "--data-path") dataPath = argv[i + 1];
    }

    const char* envPort = std::getenv("BANK_SERVER_PORT");
    const char* envDataPath = std::getenv("BANK_DATA_PATH");
    if (envPort) port = static_cast<uint16_t>(std::stoi(envPort));
    if (envDataPath) dataPath = envDataPath;

    services::BankService service;
    auto persistence = std::make_shared<storage::FilePersistence>(dataPath);
    service.setPersistence(persistence);
    service.loadFromPersistence();

    server::BankServer server(service, port);
    g_server = &server;
    std::signal(SIGINT, signalHandler);
    server.start();
    return 0;
}
