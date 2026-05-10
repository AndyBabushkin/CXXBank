#pragma once

#include <string>
#include <compare>

namespace value
{

class TransactionId final
{
public:
    TransactionId() = default;
    explicit TransactionId(std::string id) : id_(std::move(id)) {}

    const std::string& value() const { return id_; }

    std::strong_ordering operator<=>(const TransactionId&) const = default;

private:
    std::string id_;
};

} // namespace value
