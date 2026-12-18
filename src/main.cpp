#include "cent/blockchain/block.hpp"
#include "cent/blockchain/merkle.hpp"
#include "cent/consensus/economics.hpp"
#include "cent/cryptography/hash.hpp"
#include "cent/storage/chain_store.hpp"
#include "cent/networking/p2p.hpp"
#include "cent/rpc/server.hpp"
#include "cent/wallet/keystore.hpp"
#include <filesystem>
#include <iostream>
#include <vector>
using namespace cent;
static void help() {
 std::cout<<"CENT Network v0.1.0 (experimental local-chain milestone)\n"
 <<"Usage: cent <command>\n"
 <<"  init                 create data directory and deterministic genesis\n"
 <<"  status               show local chain height\n"
 <<"  blockchain           list locally stored block hashes\n"
 <<"  block <height>       inspect a block\n"
 <<"  mine start [count]   mine local blocks (default 1)\n"
 <<"  version | help\n";
}
int main(int argc,char** argv) {
 const std::filesystem::path data=std::getenv("CENT_DATA_DIR")?std::getenv("CENT_DATA_DIR"):".cent";
 const std::string cmd=argc>1?argv[1]:"help";
 ChainStore store(data); std::string err; std::vector<Block> chain;
 if(cmd=="help"||cmd=="--help"){help();return 0;}
 if(cmd=="version"){std::cout<<"0.1.0\n";return 0;}
 if(cmd=="init") {
   if(!store.initialize(err)){std::cerr<<err<<'\n';return 1;}
  
 if(cmd=="wallet"&&argc>=4&&std::string(argv[2])=="create"){std::string pass;std::cout<<"Wallet password (12+ characters): ";std::getline(std::cin,pass);WalletInfo wi;if(!create_encrypted_wallet(argv[3],pass,wi,err)){std::cerr<<err<<"\\n";return 1;}std::cout<<"Encrypted wallet created\\naddress="<<wi.address<<"\\n";return 0;}
 if(cmd=="node"&&argc>=3&&std::string(argv[2])=="start"){auto port=(unsigned short)(argc>3?std::stoi(argv[3]):8333);std::cout<<"CENT P2P listening on "<<port<<"\\n";if(!p2p_serve(store,port,err)){std::cerr<<err<<"\\n";return 1;}return 0;}
 if(cmd=="sync"&&argc>=3){auto port=(unsigned short)(argc>3?std::stoi(argv[3]):8333);if(!p2p_sync(store,argv[2],port,err)){std::cerr<<err<<"\\n";return 1;}std::cout<<"Synchronization complete\\n";return 0;}
 if(cmd=="rpc"&&argc>=3&&std::string(argv[2])=="start"){auto port=(unsigned short)(argc>3?std::stoi(argv[3]):8332);std::cout<<"CENT local RPC listening on "<<port<<"\\n";if(!rpc_serve(store,port,err)){std::cerr<<err<<"\\n";return 1;}return 0;}
 if(!store.load(chain,err)){std::cerr<<err<<'\n';return 1;}
   if(chain.empty()) {
     Block g; g.header.height=0; g.header.previous_hash=std::string(64,'0');
     g.header.timestamp=1765929600; g.header.pow_bits=8;
     g.transactions={"CENT genesis block - independent experimental chain"};
     g.header.merkle_root=merkle_root({hash256_hex(g.transactions.front())}); mine_block(g.header);
     if(!store.append(g,err)){std::cerr<<err<<'\n';return 1;}
     std::cout<<"Initialized CENT data at "<<data<<" genesis="<<block_hash(g.header)<<'\n';
   } else std::cout<<"CENT data already initialized; height="<<chain.back().header.height<<'\n';
   return 0;
 }
 if(!store.load(chain,err)){std::cerr<<err<<'\n';return 1;}
 if(cmd=="status"){std::cout<<"height="<<(chain.empty()?0:chain.back().header.height)<<" blocks="<<chain.size()<<" network=CNT1\n";return 0;}
 if(cmd=="blockchain"){for(const auto& b:chain)std::cout<<b.header.height<<" "<<block_hash(b.header)<<"\n";return 0;}
 if(cmd=="block"&&argc>2){auto h=std::stoull(argv[2]);if(h>=chain.size()){std::cerr<<"block height not found\n";return 1;}const auto& b=chain[h];std::cout<<"height: "<<h<<"\nhash: "<<block_hash(b.header)<<"\nprevious: "<<b.header.previous_hash<<"\nmerkle: "<<b.header.merkle_root<<"\nnonce: "<<b.header.nonce<<"\npow_bits: "<<unsigned(b.header.pow_bits)<<"\n";return 0;}
 if(cmd=="mine"&&argc>=3) {
   if(std::string(argv[2])!="start"){std::cerr<<"use: cent mine start [count]\\n";return 1;}
   const unsigned count=argc>3?static_cast<unsigned>(std::stoul(argv[3])):1;
   for(unsigned i=0;i<count;++i){
     Block b; b.header.height=chain.empty()?0:chain.back().header.height+1;
     b.header.previous_hash=chain.empty()?std::string(64,'0'):block_hash(chain.back().header);
     b.header.timestamp=unix_time_now(); b.header.pow_bits=8;
     const auto reward=block_subsidy(b.header.height);
     b.transactions={"CENT-COINBASE|"+std::to_string(b.header.height)+"|"+std::to_string(reward)};
     b.header.merkle_root=merkle_root({hash256_hex(b.transactions.front())}); mine_block(b.header);
     if(!store.append(b,err)){std::cerr<<err<<'\\n';return 1;}
     chain.push_back(b); std::cout<<"mined height="<<b.header.height<<" hash="<<block_hash(b.header)<<" subsidy_base_units="<<reward<<"\\n";
   } return 0;
 }
 help(); return 1;
}
