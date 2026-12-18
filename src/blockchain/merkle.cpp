#include "cent/blockchain/merkle.hpp"
#include "cent/cryptography/hash.hpp"
#include <stdexcept>
namespace cent {
std::string merkle_root(const std::vector<std::string>& ids) {
    if (ids.empty()) return hash256_hex("");
    std::vector<std::string> level = ids;
    for (const auto& id : level) if (id.size()!=64) throw std::invalid_argument("txid must be 32-byte hex");
    while (level.size()>1) {
        std::vector<std::string> next;
        for (std::size_t i=0;i<level.size();i+=2) {
            const auto& right = (i+1<level.size()) ? level[i+1] : level[i];
            next.push_back(hash256_hex(level[i]+right));
        }
        level = std::move(next);
    }
    return level.front();
}
}
