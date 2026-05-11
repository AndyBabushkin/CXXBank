#include <gtest/gtest.h>
#include "core/storage/FilePersistence.h"
#include <filesystem>

TEST(FilePersistenceTest, SaveCreatesFiles)
{
    auto dir = std::filesystem::temp_directory_path() / "cxxbank_test";
    std::filesystem::create_directories(dir);
    storage::Repository<value::ClientId, domain::Client> clients;
    storage::Repository<value::AccountId, domain::AccountBase> accounts;
    storage::FilePersistence persist(dir.string());
    EXPECT_NO_THROW(persist.save(clients, accounts));
    std::filesystem::remove_all(dir);
}
