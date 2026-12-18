#pragma once
#include "cent/core/types.hpp"
#include <cstdint>
namespace cent {
inline constexpr std::uint64_t HALVING_INTERVAL = 2'100'000;
inline constexpr Amount INITIAL_SUBSIDY = 100 * COIN;
Amount block_subsidy(std::uint64_t height);
}
