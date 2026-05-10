#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace utils
{

inline std::string fnv1aHash(std::string_view input)
{
    uint64_t hash = 0xcbf29ce484222325ULL;
    constexpr uint64_t prime = 0x100000001b3ULL;
    for (char c : input)
    {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(c));
        hash *= prime;
    }
    return std::to_string(hash);
}

} // namespace utils
