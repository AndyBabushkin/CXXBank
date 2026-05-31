#pragma once

#include <string>
#include <compare>

namespace value
{

class ClientId final
{
public:
    ClientId() = default;
    explicit ClientId(std::string id) : id_(std::move(id)) {}

    const std::string& value() const { return id_; }

    std::strong_ordering operator<=>(const ClientId&) const = default;

private:
    std::string id_;
};

} // namespace value

template<>
struct std::hash<value::ClientId>
{
    size_t operator()(const value::ClientId& id) const noexcept
    {
        return std::hash<std::string>{}(id.value());
    }
};
