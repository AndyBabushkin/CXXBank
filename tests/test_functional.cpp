#include <gtest/gtest.h>
#include "core/utils/Functional.h"
#include "core/utils/HashUtils.h"
#include <vector>

TEST(FunctionalTest, AccumulateByCategory)
{
    std::vector<domain::Transaction> txs;
    domain::Transaction t1;
    t1.type = value::OperationType::Deposit;
    t1.amount = value::Money(10000);
    domain::Transaction t2;
    t2.type = value::OperationType::Withdrawal;
    t2.amount = value::Money(3000);
    domain::Transaction t3;
    t3.type = value::OperationType::Deposit;
    t3.amount = value::Money(5000);
    txs.push_back(std::move(t1));
    txs.push_back(std::move(t2));
    txs.push_back(std::move(t3));

    auto total = utils::accumulateByCategory(txs,
        [](const auto& tx) { return tx.type; },
        value::OperationType::Deposit);
    EXPECT_EQ(total, value::Money(15000));
}

TEST(FunctionalTest, FilterAndSort)
{
    std::vector<int> data{5, 2, 8, 1, 9, 3};
    auto result = utils::filterAndSort(data,
        [](int x) { return x > 3; },
        std::greater<int>{});
    std::vector<int> expected{9, 8, 5};
    EXPECT_EQ(result, expected);
}

TEST(HashUtilsTest, Fnv1aDeterministic)
{
    auto h1 = utils::fnv1aHash("1234");
    auto h2 = utils::fnv1aHash("1234");
    EXPECT_EQ(h1, h2);
}

TEST(HashUtilsTest, Fnv1aDifferentInputs)
{
    auto h1 = utils::fnv1aHash("1234");
    auto h2 = utils::fnv1aHash("5678");
    EXPECT_NE(h1, h2);
}
