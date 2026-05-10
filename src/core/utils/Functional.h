#pragma once

#include <vector>
#include <algorithm>
#include <numeric>
#include "core/value/Money.h"
#include "core/value/OperationType.h"
#include "core/domain/Transaction.h"

namespace utils
{

template<typename Container, typename CategorySelector>
value::Money accumulateByCategory(const Container& transactions,
                                   CategorySelector selector,
                                   value::OperationType category)
{
    value::Money total = value::Money::zero();
    for (const auto& tx : transactions)
    {
        if (selector(tx) == category)
            total += tx.amount;
    }
    return total;
}

template<typename Container, typename Predicate, typename Comparator>
auto filterAndSort(const Container& items, Predicate pred, Comparator comp)
    -> std::vector<typename Container::value_type>
{
    std::vector<typename Container::value_type> result;
    std::copy_if(items.begin(), items.end(), std::back_inserter(result), pred);
    std::sort(result.begin(), result.end(), comp);
    return result;
}

} // namespace utils
