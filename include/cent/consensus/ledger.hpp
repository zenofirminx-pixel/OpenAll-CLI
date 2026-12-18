#pragma once
#include "cent/core/types.hpp"
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace cent {
struct Account { Amount balance{0}; std::uint64_t nonce{0}; };
using Ledger = std::map<std::string, Account>;
std::string make_payment_payload(const std::string& from,const std::string& to,Amount amount,std::uint64_t nonce,const std::string& pub,const std::string& signature);
std::string payment_signing_hash(const std::string& from,const std::string& to,Amount amount,std::uint64_t nonce,const std::string& pub);
bool apply_block_to_ledger(const Block& block, Ledger& ledger, std::string& error);
bool rebuild_ledger(const std::vector<Block>& chain, Ledger& ledger, std::string& error);
bool valid_cent_address(const std::string& address);
bool parse_cent_amount(const std::string& text, Amount& amount);
std::string format_cent_amount(Amount amount);
}
