#pragma once

#include <string>
#include <string_view>
#include <vector>
#include "core/value/ClientId.h"
#include "core/value/AccountId.h"
#include "core/utils/HashUtils.h"

namespace domain
{

class Client
{
public:
    Client(value::ClientId id, std::string name, std::string_view pin)
        : id_(std::move(id)), name_(std::move(name)), pinHash_(utils::fnv1aHash(pin)) {}

    Client(value::ClientId id, std::string name, std::string pinHash,
           std::vector<value::AccountId> accounts)
        : id_(std::move(id)), name_(std::move(name)), pinHash_(std::move(pinHash)),
          accounts_(std::move(accounts)) {}

    bool verifyPin(std::string_view pin) const
    {
        return pinHash_ == utils::fnv1aHash(pin);
    }

    const value::ClientId& getId() const { return id_; }
    const std::string& getName() const { return name_; }
    const std::string& getPinHash() const { return pinHash_; }

    void addAccount(value::AccountId accId) { accounts_.push_back(std::move(accId)); }
    const std::vector<value::AccountId>& getAccounts() const { return accounts_; }

private:
    value::ClientId id_;
    std::string name_;
    std::string pinHash_;
    std::vector<value::AccountId> accounts_;
};

} // namespace domain
