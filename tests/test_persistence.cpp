#include <gtest/gtest.h>
#include "core/storage/FilePersistence.h"
#include "core/domain/Client.h"
#include "core/patterns/AccountFactory.h"
#include <filesystem>

TEST(FilePersistenceTest, SaveCreatesFiles)
{
    auto dir = std::filesystem::temp_directory_path() / "cxxbank_test";
    std::filesystem::create_directories(dir);
    storage::Repository<value::ClientId, domain::Client> clients;
    storage::Repository<value::AccountId, domain::AccountBase> accounts;
    storage::FilePersistence persist(dir.string());
    EXPECT_NO_THROW(persist.save(clients, accounts, 0, 0));
    std::filesystem::remove_all(dir);
}

TEST(FilePersistenceTest, SaveAndLoadRoundTrip)
{
    auto dir = std::filesystem::temp_directory_path() / "cxxbank_test_roundtrip";
    std::filesystem::create_directories(dir);

    storage::Repository<value::ClientId, domain::Client> clients;
    storage::Repository<value::AccountId, domain::AccountBase> accounts;

    auto clientId = value::ClientId("CL-1");
    auto client = std::make_shared<domain::Client>(clientId, "TestUser", "1234");
    client->addAccount(value::AccountId("ACC-1"));
    clients.add(clientId, client);

    auto accId = value::AccountId("ACC-1");
    auto account = patterns::AccountFactory::create(
        services::AccountType::Checking, accId, clientId, "Main", value::Money(0));
    account->deposit(value::Money(50000));
    accounts.add(accId, std::shared_ptr<domain::AccountBase>(std::move(account)));

    storage::FilePersistence persist(dir.string());
    persist.save(clients, accounts, 1, 1);

    storage::Repository<value::ClientId, domain::Client> loadedClients;
    storage::Repository<value::AccountId, domain::AccountBase> loadedAccounts;
    int clientCounter = 0, accountCounter = 0;
    persist.load(loadedClients, loadedAccounts, clientCounter, accountCounter);

    EXPECT_EQ(clientCounter, 1);
    EXPECT_EQ(accountCounter, 1);
    EXPECT_EQ(loadedClients.size(), 1u);
    EXPECT_EQ(loadedAccounts.size(), 1u);

    auto loadedClient = loadedClients.find(clientId);
    ASSERT_NE(loadedClient, nullptr);
    EXPECT_EQ(loadedClient->getName(), "TestUser");
    EXPECT_EQ(loadedClient->getAccounts().size(), 1u);

    auto loadedAccount = loadedAccounts.find(accId);
    ASSERT_NE(loadedAccount, nullptr);
    EXPECT_EQ(loadedAccount->getBalance(), value::Money(50000));
    EXPECT_EQ(loadedAccount->getId(), accId);

    std::filesystem::remove_all(dir);
}
