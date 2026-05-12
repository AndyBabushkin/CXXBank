#pragma once

#include <string>
#include "client/ATMClient.h"
#include "core/value/ClientId.h"

namespace client
{

class ConsoleUI
{
public:
    ConsoleUI(ATMClient& client) : client_(client) {}
    void run();

private:
    void showMainMenu();
    void handleCreateAccount();
    void handleBalanceInquiry();
    void handleDeposit();
    void handleWithdraw();
    void handleTransfer();

    ATMClient& client_;
    std::string currentClientId_;
    bool authenticated_ = false;
};

} // namespace client
