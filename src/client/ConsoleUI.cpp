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
            if (!(std::cin >> choice)) break;
            if (choice == 0) break;
            if (choice == 1)
            {
                std::string name, pin;
                std::cout << "Name: "; if (!(std::cin >> name)) break;
                std::cout << "PIN: "; if (!(std::cin >> pin)) break;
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
                std::cout << "Client ID: "; if (!(std::cin >> id)) break;
                std::cout << "PIN: "; if (!(std::cin >> pin)) break;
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
    std::cout << "1. Create account\n2. Check balance\n3. Deposit\n4. Withdraw\n5. Transfer\n0. Logout\nChoice: ";
    int choice;
    if (!(std::cin >> choice)) { authenticated_ = false; return; }
    switch (choice)
    {
    case 1: handleCreateAccount(); break;
    case 2: handleBalanceInquiry(); break;
    case 3: handleDeposit(); break;
    case 4: handleWithdraw(); break;
    case 5: handleTransfer(); break;
    case 0: authenticated_ = false; break;
    }
}

void ConsoleUI::handleCreateAccount()
{
    int type;
    std::cout << "Account type (0=Checking, 1=Savings, 2=Credit): "; if (!(std::cin >> type)) return;
    std::string name;
    std::cout << "Account name: "; if (!(std::cin >> name)) return;
    double rate = 0.0;
    int64_t overdraft = 0;
    if (type == 1) { std::cout << "Interest rate (%): "; if (!(std::cin >> rate)) return; }
    if (type == 2) { std::cout << "Overdraft limit (kopecks): "; if (!(std::cin >> overdraft)) return; std::cout << "Interest rate (%): "; if (!(std::cin >> rate)) return; }
    network::Protocol::Request req;
    req.op = "CREATE_ACCOUNT";
    nlohmann::json p;
    p["clientId"] = currentClientId_;
    p["accountType"] = type;
    p["accountName"] = name;
    p["overdraftKopecks"] = overdraft;
    p["interestRate"] = rate;
    p["minBalanceKopecks"] = 0;
    req.params = std::move(p);
    auto resp = client_.sendAsync(std::move(req)).get();
    if (resp.ok) std::cout << "Account created: " << resp.data["accountId"].get<std::string>() << "\n";
    else std::cout << "Error: " << resp.data["message"].get<std::string>() << "\n";
}

void ConsoleUI::handleBalanceInquiry()
{
    std::string accId;
    std::cout << "Account ID: "; if (!(std::cin >> accId)) return;
    try {
        auto bal = client_.getBalanceAsync(value::AccountId(accId)).get();
        std::cout << "Balance: " << bal.toString() << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleDeposit()
{
    std::string accId;
    int64_t kopecks;
    std::cout << "Account ID: "; if (!(std::cin >> accId)) return;
    std::cout << "Amount (kopecks): "; if (!(std::cin >> kopecks)) return;
    try {
        auto bal = client_.depositAsync(value::AccountId(accId), value::Money(kopecks)).get();
        std::cout << "New balance: " << bal.toString() << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleWithdraw()
{
    std::string accId;
    int64_t kopecks;
    std::cout << "Account ID: "; if (!(std::cin >> accId)) return;
    std::cout << "Amount (kopecks): "; if (!(std::cin >> kopecks)) return;
    try {
        auto bal = client_.withdrawAsync(value::AccountId(accId), value::Money(kopecks)).get();
        std::cout << "New balance: " << bal.toString() << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

void ConsoleUI::handleTransfer()
{
    std::string from, to;
    int64_t kopecks;
    std::cout << "From account: "; if (!(std::cin >> from)) return;
    std::cout << "To account: "; if (!(std::cin >> to)) return;
    std::cout << "Amount (kopecks): "; if (!(std::cin >> kopecks)) return;
    try {
        auto ok = client_.transferAsync(value::AccountId(from), value::AccountId(to), value::Money(kopecks)).get();
        std::cout << (ok ? "Transfer successful" : "Transfer failed") << "\n";
    } catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
}

} // namespace client
