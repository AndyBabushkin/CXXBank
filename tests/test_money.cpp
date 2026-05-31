#include <gtest/gtest.h>
#include "core/value/Money.h"

TEST(MoneyTest, DefaultConstructorIsZero)
{
    value::Money m;
    EXPECT_TRUE(m.isZero());
    EXPECT_EQ(m.kopecks(), 0);
}

TEST(MoneyTest, ConstructorSetsKopecks)
{
    value::Money m(15050);
    EXPECT_EQ(m.kopecks(), 15050);
}

TEST(MoneyTest, ArithmeticOperations)
{
    value::Money a(1000);
    value::Money b(500);
    EXPECT_EQ((a + b).kopecks(), 1500);
    EXPECT_EQ((a - b).kopecks(), 500);
    EXPECT_EQ((a * 3).kopecks(), 3000);
}

TEST(MoneyTest, CompoundAssignment)
{
    value::Money m(1000);
    m += value::Money(500);
    EXPECT_EQ(m.kopecks(), 1500);
    m -= value::Money(200);
    EXPECT_EQ(m.kopecks(), 1300);
}

TEST(MoneyTest, Comparison)
{
    value::Money a(1000);
    value::Money b(500);
    EXPECT_TRUE(a > b);
    EXPECT_TRUE(b < a);
    EXPECT_TRUE(a != b);
    EXPECT_TRUE(value::Money(1000) == value::Money(1000));
}

TEST(MoneyTest, IsNegative)
{
    EXPECT_TRUE(value::Money(-100).isNegative());
    EXPECT_FALSE(value::Money(100).isNegative());
    EXPECT_FALSE(value::Money(0).isNegative());
}

TEST(MoneyTest, ToString)
{
    EXPECT_EQ(value::Money(15050).toString(), "150.50");
    EXPECT_EQ(value::Money(0).toString(), "0.00");
    EXPECT_EQ(value::Money(99).toString(), "0.99");
}

TEST(MoneyTest, FromRubles)
{
    auto m = value::Money::fromRubles(10.50);
    EXPECT_EQ(m.kopecks(), 1050);
}
