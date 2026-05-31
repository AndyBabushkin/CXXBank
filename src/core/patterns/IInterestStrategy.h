#pragma once

#include "core/value/Money.h"

namespace patterns
{

class IInterestStrategy
{
public:
    virtual ~IInterestStrategy() = default;
    virtual value::Money calculateInterest(value::Money balance) const = 0;
    virtual double getRate() const = 0;
};

class SavingsInterestStrategy final : public IInterestStrategy
{
public:
    explicit SavingsInterestStrategy(double rate) : rate_(rate) {}

    value::Money calculateInterest(value::Money balance) const override
    {
        if (balance > value::Money::zero())
            return value::Money(static_cast<int64_t>(
                static_cast<double>(balance.kopecks()) * rate_));
        return value::Money::zero();
    }

    double getRate() const override { return rate_; }

private:
    double rate_;
};

class CreditInterestStrategy final : public IInterestStrategy
{
public:
    explicit CreditInterestStrategy(double rate) : rate_(rate) {}

    value::Money calculateInterest(value::Money balance) const override
    {
        if (balance.isNegative())
            return value::Money(-static_cast<int64_t>(
                static_cast<double>(-balance.kopecks()) * rate_));
        return value::Money::zero();
    }

    double getRate() const override { return rate_; }

private:
    double rate_;
};

class NoInterestStrategy final : public IInterestStrategy
{
public:
    value::Money calculateInterest(value::Money) const override
    {
        return value::Money::zero();
    }

    double getRate() const override { return 0.0; }
};

} // namespace patterns
