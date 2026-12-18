#pragma once
#include "cent/core/types.hpp"
#include <string>
namespace cent {
std::string serialize_header(const BlockHeader& header);
std::string block_hash(const BlockHeader& header);
bool check_proof_of_work(const BlockHeader& header);
void mine_block(BlockHeader& header);
bool validate_block_structure(const Block& block, std::string& error);
std::uint64_t unix_time_now();
}
