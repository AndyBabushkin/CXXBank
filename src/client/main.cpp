#include "client/ATMClient.h"
#include "client/ConsoleUI.h"
#include <iostream>

int main(int argc, char* argv[])
{
    std::string host = "127.0.0.1";
    uint16_t port = 5000;

    for (int i = 1; i < argc - 1; ++i)
    {
        std::string arg(argv[i]);
        if (arg == "--host") host = argv[i + 1];
        else if (arg == "--port") port = static_cast<uint16_t>(std::stoi(argv[i + 1]));
    }

    const char* envHost = std::getenv("BANK_SERVER_HOST");
    const char* envPort = std::getenv("BANK_SERVER_PORT");
    if (envHost) host = envHost;
    if (envPort) port = static_cast<uint16_t>(std::stoi(envPort));

    client::ATMClient atmClient(host, port);
    if (!atmClient.connect())
    {
        std::cerr << "Failed to connect to " << host << ":" << port << std::endl;
        return 1;
    }

    client::ConsoleUI ui(atmClient);
    ui.run();
    return 0;
}
