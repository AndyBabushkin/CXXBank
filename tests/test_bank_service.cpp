#include <gtest/gtest.h>
#include "core/services/BankService.h"

class BankServiceTest : public ::testing::Test
{
protected:
    services::BankService service;
};

TEST_F(BankServiceTest, CreateClient)
{
    auto id = service.createClient("Ivan", "1234");
    EXPECT_FALSE(id.value().empty());
    auto client = service.findClient(id);
    ASSERT_NE(client, nullptr);
    EXPECT_EQ(client->getName(), "Ivan");
}

TEST_F(BankServiceTest, AuthenticateSuccess)
{
    auto id = service.createClient("Ivan", "1234");
    EXPECT_TRUE(service.authenticate(id, "1234"));
}

TEST_F(BankServiceTest, AuthenticateFailure)
{
    auto id = service.createClient("Ivan", "1234");
    EXPECT_FALSE(service.authenticate(id, "wrong"));
}

TEST_F(BankServiceTest, CreateAccount)
{
    auto clientId = service.createClient("Ivan", "1234");
    auto accId = service.createAccount(clientId, services::AccountType::Checking, "main");
    EXPECT_FALSE(accId.value().empty());
    auto acc = service.findAccount(accId);
    ASSERT_NE(acc, nullptr);
}

TEST_F(BankServiceTest, DepositAndWithdraw)
{
    auto clientId = service.createClient("Ivan", "1234");
    auto accId = service.createAccount(clientId, services::AccountType::Checking, "main");
    service.deposit(accId, value::Money(10000));
    EXPECT_EQ(service.getBalance(accId), value::Money(10000));
    service.withdraw(accId, value::Money(3000));
    EXPECT_EQ(service.getBalance(accId), value::Money(7000));
}

TEST_F(BankServiceTest, Transfer)
{
    auto c1 = service.createClient("A", "1111");
    auto c2 = service.createClient("B", "2222");
    auto a1 = service.createAccount(c1, services::AccountType::Checking, "a1");
    auto a2 = service.createAccount(c2, services::AccountType::Checking, "a2");
    service.deposit(a1, value::Money(10000));
    service.transfer(a1, a2, value::Money(3000));
    EXPECT_EQ(service.getBalance(a1), value::Money(7000));
    EXPECT_EQ(service.getBalance(a2), value::Money(3000));
}

TEST_F(BankServiceTest, AccountNotFound)
{
    EXPECT_THROW(service.getBalance(value::AccountId("nonexistent")), exceptions::AccountNotFoundError);
}

TEST_F(BankServiceTest, AccrueInterest)
{
    auto c = service.createClient("S", "1111");
    auto a = service.createAccount(c, services::AccountType::Savings, "sav", value::Money(0), 0.05, value::Money(0));
    service.deposit(a, value::Money(100000));
    service.accrueAllInterest();
    EXPECT_GT(service.getBalance(a), value::Money(100000));
}

TEST_F(BankServiceTest, CategoryLedger)
{
    auto c = service.createClient("L", "1111");
    auto a = service.createAccount(c, services::AccountType::Checking, "main");
    service.deposit(a, value::Money(10000));
    service.withdraw(a, value::Money(3000));
    EXPECT_EQ(service.ledger().getTotal(value::OperationType::Deposit), value::Money(10000));
    EXPECT_EQ(service.ledger().getTotal(value::OperationType::Withdrawal), value::Money(3000));
}
