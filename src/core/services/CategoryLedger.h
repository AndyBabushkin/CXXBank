#pragma once

#include <unordered_map>
#include "core/value/OperationType.h"
#include "core/value/Money.h"

namespace services
{

class CategoryLedger
{
public:
    void record(value::OperationType type, value::Money amount)
    {
        totals_[type] += amount;
    }

    value::Money getTotal(value::OperationType type) const
    {
        auto it = totals_.find(type);
        return it != totals_.end() ? it->second : value::Money::zero();
    }

    value::Money getGrandTotal() const
    {
        auto total = value::Money::zero();
        for (const auto& [_, amount] : totals_)
            total += amount;
        return total;
    }

    void reset() { totals_.clear(); }

private:
    std::unordered_map<value::OperationType, value::Money> totals_;
};

} // namespace services
