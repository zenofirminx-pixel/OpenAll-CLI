#pragma once
#include <filesystem>
#include <string>
namespace cent {
struct WalletInfo { std::string address, public_key_hex; };
bool create_encrypted_wallet(const std::filesystem::path&, const std::string&, WalletInfo&, std::string&);
}
