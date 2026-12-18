#pragma once
#include <string>
namespace cent {
struct KeyPair { std::string private_key_hex; std::string public_key_hex; };
KeyPair generate_keypair();
std::string public_key_from_private(const std::string& private_hex);
std::string sign_digest(const std::string& private_hex, const std::string& digest_hex);
bool verify_digest(const std::string& public_hex, const std::string& digest_hex, const std::string& signature_hex);
std::string address_from_public_key(const std::string& public_hex);
}
