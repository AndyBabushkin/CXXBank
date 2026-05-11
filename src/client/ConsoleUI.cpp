#include "client/ConsoleUI.h"
#include <iostream>
#include <string>

namespace client
{

void ConsoleUI::run()
{
    while (true)
    {
        if (!authenticated_)
        {
            std::cout << "\n=== CXXBank ATM ===\n";
            std::cout << "1. Create client\n";
            std::cout << "2. Authenticate\n";
            std::cout << "0. Exit\n";
            std::cout << "Choice: ";
            int choice;
            std::cin >> choice;
            if (choice == 0) break;
            if (choice == 1)
            {
                std::string name, pin;
                std::cout << "Name: "; std::cin >> name;
                std::cout << "PIN: "; std::cin >> pin;
                network::Protocol::Request req;
                req.op = "CREATE_CLIENT";
                nlohmann::json p;
                p["name"] = name;
                p["pin"] = pin;
                req.params = std::move(p);
                auto resp = client_.sendAsync(std::move(req)).get();
                if (resp.ok)
                {
                    currentClientId_ = resp.data["clientId"].get<std::string>();
                    authenticated_ = true;
                    std::cout << "Client created: " << currentClientId_ << "\n";
                }
                else std::cout << "Error: " << resp.data["message"].get<std::string>() << "\n";
            }
            else if (choice == 2)
            {
                std::string id, pin;
                std::cout << "Client ID: "; std::cin >> id;
                std::cout << "PIN: "; std::cin >> pin;
                auto ok = client_.authenticateAsync(value::ClientId(id), pin).get();
                if (ok) { currentClientId_ = id; authenticated_ = true; std::cout << "Authenticated!\n"; }
                else std::cout << "Authentication failed.\n";
            }
        }
        else
        {
            showMainMenu();
        }
    }
}

void ConsoleUI::showMainMenu()
{
    std::cout << "\n=== Main Menu ===\n";
    std::cout << "1. Check balance\n2. Deposit\n3. Withdraw\n4. Transfer\n0. Logout\nChoice: ";
    int choice;
    std::cin >> choice;
    switch (choice)
    {
    case 1: handleBalanceInquiry(); break;
    case 2: handleDeposit(); break;
    case 3: handleWithdraw(); break;
    case 4: handleTransfer(); break;
    case 0: authenticated_ = false; break;
    }
}

void ConsoleUI::handleBalanceInquiry()
{
    std::string accId;
    std::cout << "Account ID: "; std::cin >> accId;
    try {
        auto bal = client_.getBalanceAsync(value::AccountId(accId)).get();
        std::cout << "Balance: " << bal.toString() << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleDeposit()
{
    std::string accId;
    int64_t kopecks;
    std::cout << "Account ID: "; std::cin >> accId;
    std::cout << "Amount (kopecks): "; std::cin >> kopecks;
    try {
        auto bal = client_.depositAsync(value::AccountId(accId), value::Money(kopecks)).get();
        std::cout << "New balance: " << bal.toString() << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleWithdraw()
{
    std::string accId;
    int64_t kopecks;
    std::cout << "Account ID: "; std::cin >> accId;
    std::cout << "Amount (kopecks): "; std::cin >> kopecks;
    try {
        auto bal = client_.withdrawAsync(value::AccountId(accId), value::Money(kopecks)).get();
        std::cout << "New balance: " << bal.toString() << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleTransfer()
{
    std::string from, to;
    int64_t kopecks;
    std::cout << "From account: "; std::cin >> from;
    std::cout << "To account: "; std::cin >> to;
    std::cout << "Amount (kopecks): "; std::cin >> kopecks;
    try {
        auto ok = client_.transferAsync(value::AccountId(from), value::AccountId(to), value::Money(kopecks)).get();
        std::cout << (ok ? "Transfer successful" : "Transfer failed") << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

} // namespace client
