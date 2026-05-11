#include <gtest/gtest.h>
#include "core/domain/CheckingAccount.h"
#include "core/domain/SavingsAccount.h"
#include "core/domain/CreditAccount.h"
#include "core/exceptions/BankExceptions.h"

TEST(CheckingAccountTest, DepositIncreasesBalance)
{
    domain::CheckingAccount acc(value::AccountId("A1"), value::ClientId("C1"), "main", value::Money(50000));
    acc.deposit(value::Money(10000));
    EXPECT_EQ(acc.getBalance(), value::Money(10000));
}

TEST(CheckingAccountTest, WithdrawDecreasesBalance)
{
    domain::CheckingAccount acc(value::AccountId("A1"), value::ClientId("C1"), "main", value::Money(50000));
    acc.deposit(value::Money(10000));
    acc.withdraw(value::Money(3000));
    EXPECT_EQ(acc.getBalance(), value::Money(7000));
}

TEST(CheckingAccountTest, OverdraftAllowed)
{
    domain::CheckingAccount acc(value::AccountId("A1"), value::ClientId("C1"), "main", value::Money(5000));
    acc.deposit(value::Money(1000));
    acc.withdraw(value::Money(4000));
    EXPECT_EQ(acc.getBalance(), value::Money(-3000));
}

TEST(CheckingAccountTest, OverdraftLimitExceeded)
{
    domain::CheckingAccount acc(value::AccountId("A1"), value::ClientId("C1"), "main", value::Money(5000));
    acc.deposit(value::Money(1000));
    EXPECT_THROW(acc.withdraw(value::Money(7000)), exceptions::InsufficientFundsError);
}

TEST(SavingsAccountTest, AccrueInterest)
{
    domain::SavingsAccount acc(value::AccountId("A2"), value::ClientId("C1"), "savings", 0.05, value::Money(0));
    acc.deposit(value::Money(100000));
    acc.accrueInterest();
    EXPECT_GT(acc.getBalance(), value::Money(100000));
}

TEST(SavingsAccountTest, MinBalanceEnforced)
{
    domain::SavingsAccount acc(value::AccountId("A2"), value::ClientId("C1"), "savings", 0.05, value::Money(10000));
    acc.deposit(value::Money(20000));
    EXPECT_THROW(acc.withdraw(value::Money(15000)), exceptions::InsufficientFundsError);
}

TEST(CreditAccountTest, CreditWithdraw)
{
    domain::CreditAccount acc(value::AccountId("A3"), value::ClientId("C1"), "credit", value::Money(50000), 0.1);
    acc.withdraw(value::Money(30000));
    EXPECT_EQ(acc.getBalance(), value::Money(-30000));
}

TEST(CreditAccountTest, CreditLimitExceeded)
{
    domain::CreditAccount acc(value::AccountId("A3"), value::ClientId("C1"), "credit", value::Money(50000), 0.1);
    EXPECT_THROW(acc.withdraw(value::Money(60000)), exceptions::LimitExceededError);
}

TEST(CreditAccountTest, AccrueInterestOnDebt)
{
    domain::CreditAccount acc(value::AccountId("A3"), value::ClientId("C1"), "credit", value::Money(50000), 0.1);
    acc.withdraw(value::Money(10000));
    acc.accrueInterest();
    EXPECT_LT(acc.getBalance(), value::Money(-10000));
}

TEST(AccountTest, HistoryRecorded)
{
    domain::CheckingAccount acc(value::AccountId("A1"), value::ClientId("C1"), "main", value::Money(0));
    acc.deposit(value::Money(1000));
    acc.withdraw(value::Money(500));
    EXPECT_EQ(acc.getHistory().size(), 2u);
}
