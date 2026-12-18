#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace cent {
std::vector<std::uint8_t> sha256(const std::vector<std::uint8_t>& data);
std::vector<std::uint8_t> double_sha256(const std::vector<std::uint8_t>& data);
std::string hex_encode(const std::vector<std::uint8_t>& data);
std::vector<std::uint8_t> hex_decode(const std::string& hex);
std::string hash256_hex(const std::string& data);
}
