#pragma once

#include <stdexcept>
#include <string>
#include "core/value/Money.h"
#include "core/value/AccountId.h"

namespace exceptions
{

class BankException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

class InsufficientFundsError final : public BankException
{
public:
    InsufficientFundsError(value::Money balance, value::Money requested)
        : BankException("Insufficient funds"),
          balance_(balance), requested_(requested) {}

    value::Money balance() const { return balance_; }
    value::Money requested() const { return requested_; }

private:
    value::Money balance_;
    value::Money requested_;
};

class LimitExceededError final : public BankException
{
public:
    LimitExceededError(value::Money limit, value::Money requested)
        : BankException("Limit exceeded"),
          limit_(limit), requested_(requested) {}

    value::Money limit() const { return limit_; }
    value::Money requested() const { return requested_; }

private:
    value::Money limit_;
    value::Money requested_;
};

class AccountNotFoundError final : public BankException
{
public:
    explicit AccountNotFoundError(value::AccountId id)
        : BankException("Account not found"), id_(std::move(id)) {}

    const value::AccountId& accountId() const { return id_; }

private:
    value::AccountId id_;
};

class AuthenticationError final : public BankException
{
public:
    AuthenticationError() : BankException("Authentication failed") {}
};

class NetworkError final : public BankException
{
public:
    explicit NetworkError(const std::string& detail)
        : BankException("Network error: " + detail), detail_(detail) {}

    const std::string& detail() const { return detail_; }

private:
    std::string detail_;
};

} // namespace exceptions
