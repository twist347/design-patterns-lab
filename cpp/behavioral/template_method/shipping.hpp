#pragma once

#include <expected>
#include <print>
#include <string_view>

using Money = long long;
using Result = std::expected<Money, std::string_view>;

inline constexpr Money standard_fee = 100;
inline constexpr Money express_fee = 300;
inline constexpr Money price_per_kg = 10;

inline void show(std::string_view name, const Result &result) {
    if (result) {
        std::println("{} - {}", name, *result);
    } else {
        std::println("{} - {}", name, result.error());
    }
}
