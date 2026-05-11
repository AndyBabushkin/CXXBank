#include <gtest/gtest.h>
#include "core/services/CategoryLedger.h"

TEST(CategoryLedgerTest, RecordAndGetTotal)
{
    services::CategoryLedger ledger;
    ledger.record(value::OperationType::Deposit, value::Money(10000));
    ledger.record(value::OperationType::Deposit, value::Money(5000));
    EXPECT_EQ(ledger.getTotal(value::OperationType::Deposit), value::Money(15000));
    EXPECT_EQ(ledger.getTotal(value::OperationType::Withdrawal), value::Money::zero());
}

TEST(CategoryLedgerTest, GrandTotal)
{
    services::CategoryLedger ledger;
    ledger.record(value::OperationType::Deposit, value::Money(10000));
    ledger.record(value::OperationType::Withdrawal, value::Money(3000));
    EXPECT_EQ(ledger.getGrandTotal(), value::Money(13000));
}

TEST(CategoryLedgerTest, Reset)
{
    services::CategoryLedger ledger;
    ledger.record(value::OperationType::Deposit, value::Money(10000));
    ledger.reset();
    EXPECT_EQ(ledger.getTotal(value::OperationType::Deposit), value::Money::zero());
}
