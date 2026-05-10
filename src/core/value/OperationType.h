#pragma once

#include <string>

namespace value
{

enum class OperationType
{
    Deposit,
    Withdrawal,
    Transfer,
    Interest
};

inline std::string operationTypeToString(OperationType type)
{
    switch (type)
    {
    case OperationType::Deposit: return "Deposit";
    case OperationType::Withdrawal: return "Withdrawal";
    case OperationType::Transfer: return "Transfer";
    case OperationType::Interest: return "Interest";
    }
    return "Unknown";
}

} // namespace value
