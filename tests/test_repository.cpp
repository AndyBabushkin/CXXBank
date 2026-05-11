#include <gtest/gtest.h>
#include "core/storage/Repository.h"
#include "core/domain/Client.h"

TEST(RepositoryTest, AddAndFind)
{
    storage::Repository<value::ClientId, domain::Client> repo;
    auto id = value::ClientId("C1");
    auto client = std::make_shared<domain::Client>(id, "Ivan", "1234");
    repo.add(id, client);
    auto found = repo.find(id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getName(), "Ivan");
}

TEST(RepositoryTest, FindReturnsNullForMissing)
{
    storage::Repository<value::ClientId, domain::Client> repo;
    EXPECT_EQ(repo.find(value::ClientId("missing")), nullptr);
}

TEST(RepositoryTest, FindAll)
{
    storage::Repository<value::ClientId, domain::Client> repo;
    repo.add(value::ClientId("C1"), std::make_shared<domain::Client>(value::ClientId("C1"), "A", "1"));
    repo.add(value::ClientId("C2"), std::make_shared<domain::Client>(value::ClientId("C2"), "B", "2"));
    EXPECT_EQ(repo.findAll().size(), 2u);
}

TEST(RepositoryTest, Remove)
{
    storage::Repository<value::ClientId, domain::Client> repo;
    auto id = value::ClientId("C1");
    repo.add(id, std::make_shared<domain::Client>(id, "Ivan", "1234"));
    EXPECT_TRUE(repo.remove(id));
    EXPECT_EQ(repo.find(id), nullptr);
    EXPECT_FALSE(repo.remove(value::ClientId("nonexistent")));
}

TEST(RepositoryTest, Size)
{
    storage::Repository<value::ClientId, domain::Client> repo;
    EXPECT_EQ(repo.size(), 0u);
    repo.add(value::ClientId("C1"), std::make_shared<domain::Client>(value::ClientId("C1"), "A", "1"));
    EXPECT_EQ(repo.size(), 1u);
}
