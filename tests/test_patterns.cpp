#include <gtest/gtest.h>
#include "core/patterns/IInterestStrategy.h"
#include "core/patterns/AccountFactory.h"
#include "core/patterns/ITransactionCommand.h"
#include "core/services/BankService.h"
#include "core/services/AccountType.h"
#include "core/storage/Repository.h"
#include "core/domain/AccountBase.h"
#include "core/value/Money.h"

TEST(StrategyTest, SavingsInterestOnPositiveBalance)
{
    patterns::SavingsInterestStrategy strategy(0.05);
    auto interest = strategy.calculateInterest(value::Money(100000));
    EXPECT_EQ(interest.kopecks(), 5000);
    EXPECT_DOUBLE_EQ(strategy.getRate(), 0.05);
}

TEST(StrategyTest, SavingsInterestOnZeroBalance)
{
    patterns::SavingsInterestStrategy strategy(0.05);
    auto interest = strategy.calculateInterest(value::Money::zero());
    EXPECT_EQ(interest.kopecks(), 0);
}

TEST(StrategyTest, CreditInterestOnNegativeBalance)
{
    patterns::CreditInterestStrategy strategy(0.10);
    auto interest = strategy.calculateInterest(value::Money(-50000));
    EXPECT_EQ(interest.kopecks(), -5000);
    EXPECT_DOUBLE_EQ(strategy.getRate(), 0.10);
}

TEST(StrategyTest, CreditInterestOnPositiveBalance)
{
    patterns::CreditInterestStrategy strategy(0.10);
    auto interest = strategy.calculateInterest(value::Money(50000));
    EXPECT_EQ(interest.kopecks(), 0);
}

TEST(StrategyTest, NoInterestAlwaysZero)
{
    patterns::NoInterestStrategy strategy;
    EXPECT_EQ(strategy.calculateInterest(value::Money(100000)).kopecks(), 0);
    EXPECT_EQ(strategy.calculateInterest(value::Money(-100000)).kopecks(), 0);
    EXPECT_DOUBLE_EQ(strategy.getRate(), 0.0);
}

TEST(FactoryTest, CreateCheckingAccount)
{
    auto acc = patterns::AccountFactory::create(
        services::AccountType::Checking,
        value::AccountId("ACC-1"), value::ClientId("CL-1"),
        "Test Checking", value::Money(50000));
    ASSERT_NE(acc, nullptr);
    EXPECT_EQ(acc->getId().value(), "ACC-1");
    EXPECT_EQ(acc->getBalance().kopecks(), 0);
}

TEST(FactoryTest, CreateSavingsAccount)
{
    auto acc = patterns::AccountFactory::create(
        services::AccountType::Savings,
        value::AccountId("ACC-2"), value::ClientId("CL-1"),
        "Test Savings", value::Money(0), 0.03, value::Money(1000));
    ASSERT_NE(acc, nullptr);
    acc->deposit(value::Money(100000));
    acc->accrueInterest();
    EXPECT_GT(acc->getBalance().kopecks(), 100000);
}

TEST(FactoryTest, CreateCreditAccount)
{
    auto acc = patterns::AccountFactory::create(
        services::AccountType::Credit,
        value::AccountId("ACC-3"), value::ClientId("CL-1"),
        "Test Credit", value::Money(100000), 0.15);
    ASSERT_NE(acc, nullptr);
    acc->deposit(value::Money(50000));
    acc->withdraw(value::Money(100000));
    acc->accrueInterest();
    EXPECT_LT(acc->getBalance().kopecks(), -50000);
}

TEST(CommandTest, DepositCommandExecutesAndUndoes)
{
    storage::Repository<value::AccountId, domain::AccountBase> accounts;
    services::CategoryLedger ledger;

    auto acc = patterns::AccountFactory::create(
        services::AccountType::Checking,
        value::AccountId("ACC-1"), value::ClientId("CL-1"), "Test");
    accounts.add(value::AccountId("ACC-1"),
                 std::shared_ptr<domain::AccountBase>(std::move(acc)));

    patterns::DepositCommand cmd(accounts, ledger, value::AccountId("ACC-1"), value::Money(50000));
    cmd.execute();
    EXPECT_EQ(accounts.find(value::AccountId("ACC-1"))->getBalance().kopecks(), 50000);

    cmd.undo();
    EXPECT_EQ(accounts.find(value::AccountId("ACC-1"))->getBalance().kopecks(), 0);
}

TEST(CommandTest, WithdrawCommandExecutesAndUndoes)
{
    storage::Repository<value::AccountId, domain::AccountBase> accounts;
    services::CategoryLedger ledger;

    auto acc = patterns::AccountFactory::create(
        services::AccountType::Checking,
        value::AccountId("ACC-1"), value::ClientId("CL-1"), "Test", value::Money(100000));
    accounts.add(value::AccountId("ACC-1"),
                 std::shared_ptr<domain::AccountBase>(std::move(acc)));
    accounts.find(value::AccountId("ACC-1"))->deposit(value::Money(100000));

    patterns::WithdrawCommand cmd(accounts, ledger, value::AccountId("ACC-1"), value::Money(30000));
    cmd.execute();
    EXPECT_EQ(accounts.find(value::AccountId("ACC-1"))->getBalance().kopecks(), 70000);

    cmd.undo();
    EXPECT_EQ(accounts.find(value::AccountId("ACC-1"))->getBalance().kopecks(), 100000);
}

TEST(CommandTest, TransferCommandExecutesAndUndoes)
{
    storage::Repository<value::AccountId, domain::AccountBase> accounts;
    services::CategoryLedger ledger;

    auto acc1 = patterns::AccountFactory::create(
        services::AccountType::Checking,
        value::AccountId("ACC-1"), value::ClientId("CL-1"), "From", value::Money(100000));
    auto acc2 = patterns::AccountFactory::create(
        services::AccountType::Checking,
        value::AccountId("ACC-2"), value::ClientId("CL-1"), "To");
    accounts.add(value::AccountId("ACC-1"),
                 std::shared_ptr<domain::AccountBase>(std::move(acc1)));
    accounts.add(value::AccountId("ACC-2"),
                 std::shared_ptr<domain::AccountBase>(std::move(acc2)));
    accounts.find(value::AccountId("ACC-1"))->deposit(value::Money(100000));

    patterns::TransferCommand cmd(accounts, ledger,
                                   value::AccountId("ACC-1"),
                                   value::AccountId("ACC-2"),
                                   value::Money(40000));
    cmd.execute();
    EXPECT_EQ(accounts.find(value::AccountId("ACC-1"))->getBalance().kopecks(), 60000);
    EXPECT_EQ(accounts.find(value::AccountId("ACC-2"))->getBalance().kopecks(), 40000);

    cmd.undo();
    EXPECT_EQ(accounts.find(value::AccountId("ACC-1"))->getBalance().kopecks(), 100000);
    EXPECT_EQ(accounts.find(value::AccountId("ACC-2"))->getBalance().kopecks(), 0);
}

TEST(BankServiceUndoTest, UndoLastDeposit)
{
    services::BankService service;
    auto clientId = service.createClient("Test", "1234");
    auto accId = service.createAccount(clientId, services::AccountType::Checking, "Test");
    service.deposit(accId, value::Money(50000));
    EXPECT_EQ(service.getBalance(accId).kopecks(), 50000);

    service.undoLast();
    EXPECT_EQ(service.getBalance(accId).kopecks(), 0);
}

TEST(BankServiceUndoTest, UndoLastWithdraw)
{
    services::BankService service;
    auto clientId = service.createClient("Test", "1234");
    auto accId = service.createAccount(clientId, services::AccountType::Checking, "Test", value::Money(100000));
    service.deposit(accId, value::Money(100000));
    service.withdraw(accId, value::Money(30000));
    EXPECT_EQ(service.getBalance(accId).kopecks(), 70000);

    service.undoLast();
    EXPECT_EQ(service.getBalance(accId).kopecks(), 100000);
}

TEST(BankServiceUndoTest, UndoLastTransfer)
{
    services::BankService service;
    auto clientId = service.createClient("Test", "1234");
    auto acc1 = service.createAccount(clientId, services::AccountType::Checking, "From", value::Money(100000));
    auto acc2 = service.createAccount(clientId, services::AccountType::Checking, "To");
    service.deposit(acc1, value::Money(100000));
    service.transfer(acc1, acc2, value::Money(40000));
    EXPECT_EQ(service.getBalance(acc1).kopecks(), 60000);
    EXPECT_EQ(service.getBalance(acc2).kopecks(), 40000);

    service.undoLast();
    EXPECT_EQ(service.getBalance(acc1).kopecks(), 100000);
    EXPECT_EQ(service.getBalance(acc2).kopecks(), 0);
}
