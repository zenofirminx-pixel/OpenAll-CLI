#include "cent/storage/chain_store.hpp"
#include "cent/blockchain/block.hpp"
#include "cent/blockchain/merkle.hpp"
#include "cent/cryptography/hash.hpp"
#include <fstream>
#include <sstream>
namespace cent {
ChainStore::ChainStore(std::filesystem::path d):directory_(std::move(d)),file_(directory_/"blocks.dat"){}
bool ChainStore::initialize(std::string& e) {
    try { std::filesystem::create_directories(directory_); if(!std::filesystem::exists(file_)){std::ofstream f(file_,std::ios::binary); if(!f) throw std::runtime_error("cannot create chain file");} return true; }
    catch(const std::exception& x){e=x.what();return false;}
}
bool ChainStore::load(std::vector<Block>& chain,std::string& e) const {
    std::ifstream f(file_); if(!f){e="chain database not found; run cent init";return false;}
    std::string line;
    while(std::getline(f,line)) {
        if(line.empty()) continue;
        std::istringstream is(line);
        Block b; unsigned magic,ver,bits; std::string prev,root,txhex;
        if(!(is>>magic>>ver>>b.header.height>>prev>>root>>b.header.timestamp>>b.header.nonce>>bits>>txhex)){e="corrupt block record";return false;}
        b.header.network_magic=magic; b.header.version=ver; b.header.previous_hash=prev; b.header.merkle_root=root; b.header.pow_bits=static_cast<std::uint8_t>(bits);
        try { auto raw=hex_decode(txhex); b.transactions.emplace_back(raw.begin(),raw.end()); } catch(...){e="invalid transaction encoding";return false;}
        std::string why;
        if(!validate_block_structure(b,why)){e="stored block invalid: "+why;return false;}
        if(!chain.empty() && (b.header.height!=chain.back().header.height+1 || b.header.previous_hash!=block_hash(chain.back().header))){e="broken chain linkage";return false;}
        if(chain.empty() && b.header.height!=0){e="genesis height must be zero";return false;}
        chain.push_back(std::move(b));
    }
    return true;
}
bool ChainStore::append(const Block& b,std::string& e) const {
    try {
        std::ofstream f(file_,std::ios::app);
        if(!f) throw std::runtime_error("cannot open chain database");
        const auto& h=b.header;
        f<<h.network_magic<<' '<<h.version<<' '<<h.height<<' '<<h.previous_hash<<' '<<h.merkle_root<<' '
         <<h.timestamp<<' '<<h.nonce<<' '<<unsigned(h.pow_bits)<<' '
         <<hex_encode(std::vector<std::uint8_t>(b.transactions.front().begin(),b.transactions.front().end()))<<'\n';
        f.flush(); if(!f) throw std::runtime_error("failed to flush chain record"); return true;
    } catch(const std::exception& x){e=x.what();return false;}
}
}
