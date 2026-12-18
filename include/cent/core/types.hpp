#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace cent {
using Amount = std::int64_t;
inline constexpr Amount COIN = 100'000'000;
inline constexpr Amount MAX_MONEY = 2'000'000'000LL * COIN;
inline constexpr std::uint32_t NETWORK_MAGIC = 0x434E5431; // "CNT1"
inline constexpr std::uint32_t BLOCK_VERSION = 1;
struct BlockHeader {
    std::uint32_t network_magic{NETWORK_MAGIC};
    std::uint32_t version{BLOCK_VERSION};
    std::uint64_t height{0};
    std::string previous_hash;
    std::string merkle_root;
    std::uint64_t timestamp{0};
    std::uint64_t nonce{0};
    std::uint8_t pow_bits{8};
};
struct Block {
    BlockHeader header;
    std::vector<std::string> transactions;
};
}
