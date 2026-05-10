#pragma once

#include <cstdint>
#include <compare>
#include <string>
#include <format>

namespace value
{

class Money final
{
public:
    Money() = default;
    explicit Money(int64_t kopecks) : kopecks_(kopecks) {}

    int64_t kopecks() const { return kopecks_; }

    Money operator+(const Money& other) const { return Money(kopecks_ + other.kopecks_); }
    Money operator-(const Money& other) const { return Money(kopecks_ - other.kopecks_); }
    Money operator*(int64_t multiplier) const { return Money(kopecks_ * multiplier); }

    Money& operator+=(const Money& other) { kopecks_ += other.kopecks_; return *this; }
    Money& operator-=(const Money& other) { kopecks_ -= other.kopecks_; return *this; }

    std::strong_ordering operator<=>(const Money&) const = default;

    bool isNegative() const { return kopecks_ < 0; }
    bool isZero() const { return kopecks_ == 0; }

    std::string toString() const
    {
        auto rub = kopecks_ / 100;
        auto kop = kopecks_ % 100;
        if (kop < 0) kop = -kop;
        return std::format("{}.{:02d}", rub, kop);
    }

    static Money fromRubles(double rubles)
    {
        return Money(static_cast<int64_t>(rubles * 100 + 0.5));
    }

    static Money zero() { return Money(0); }

private:
    int64_t kopecks_ = 0;
};

} // namespace value

template<>
struct std::formatter<value::Money> : std::formatter<std::string>
{
    auto format(const value::Money& m, std::format_context& ctx) const
    {
        return std::formatter<std::string>::format(m.toString(), ctx);
    }
};
