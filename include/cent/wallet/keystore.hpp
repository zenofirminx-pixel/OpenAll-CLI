#pragma once
#include <filesystem>
#include <string>
#include "cent/cryptography/secp256k1.hpp"
namespace cent {
struct WalletInfo { std::string address, public_key_hex; };
bool unlock_wallet(const std::filesystem::path&, const std::string&, KeyPair&, WalletInfo&, std::string&);
bool create_encrypted_wallet(const std::filesystem::path&, const std::string&, WalletInfo&, std::string&);
}
