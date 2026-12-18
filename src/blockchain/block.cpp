#include "cent/blockchain/block.hpp"
#include "cent/blockchain/merkle.hpp"
#include "cent/cryptography/hash.hpp"
#include <chrono>
#include <sstream>
#include <stdexcept>
namespace cent {
static void put_le(std::string& s, std::uint64_t v, unsigned n) {
    for (unsigned i=0;i<n;++i) s.push_back(static_cast<char>((v>>(8*i))&255));
}
static void put_string(std::string& s, const std::string& v) {
    if (v.size()>255) throw std::invalid_argument("header field too long");
    s.push_back(static_cast<char>(v.size())); s += v;
}
std::string serialize_header(const BlockHeader& h) {
    std::string s; s.reserve(128);
    put_le(s,h.network_magic,4); put_le(s,h.version,4); put_le(s,h.height,8);
    put_string(s,h.previous_hash); put_string(s,h.merkle_root);
    put_le(s,h.timestamp,8); put_le(s,h.nonce,8); put_le(s,h.pow_bits,1);
    return s;
}
std::string block_hash(const BlockHeader& h) {
    const auto s=serialize_header(h);
    return hex_encode(double_sha256(std::vector<std::uint8_t>(s.begin(),s.end())));
}
bool check_proof_of_work(const BlockHeader& h) {
    if (h.pow_bits>24) return false;
    const auto hash=hex_decode(block_hash(h));
    for (unsigned i=0;i<h.pow_bits;++i) if (hash[i/8] & (0x80U>>(i%8))) return false;
    return true;
}
void mine_block(BlockHeader& h) {
    if (h.pow_bits>24) throw std::invalid_argument("pow_bits above safe local limit (24)");
    h.nonce=0;
    do { if (check_proof_of_work(h)) return; ++h.nonce; } while (h.nonce != 0);
    throw std::runtime_error("nonce space exhausted");
}
bool validate_block_structure(const Block& b, std::string& e) {
    if (b.header.network_magic!=NETWORK_MAGIC) { e="wrong network magic"; return false; }
    if (b.header.version!=BLOCK_VERSION) { e="unsupported block version"; return false; }
    if (b.transactions.empty()) { e="block has no transactions"; return false; }
    if (b.header.pow_bits>24) { e="difficulty exceeds implementation limit"; return false; }
    std::vector<std::string> ids; ids.reserve(b.transactions.size());
    for (const auto& tx:b.transactions) ids.push_back(hash256_hex(tx));
    if (merkle_root(ids)!=b.header.merkle_root) { e="invalid Merkle root"; return false; }
    if (!check_proof_of_work(b.header)) { e="insufficient proof of work"; return false; }
    return true;
}
std::uint64_t unix_time_now() {
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
}
}
