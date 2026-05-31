#pragma once

#include <string>
#include <compare>

namespace value
{

class AccountId final
{
public:
    AccountId() = default;
    explicit AccountId(std::string id) : id_(std::move(id)) {}

    const std::string& value() const { return id_; }

    std::strong_ordering operator<=>(const AccountId&) const = default;

private:
    std::string id_;
};

} // namespace value

template<>
struct std::hash<value::AccountId>
{
    size_t operator()(const value::AccountId& id) const noexcept
    {
        return std::hash<std::string>{}(id.value());
    }
};
