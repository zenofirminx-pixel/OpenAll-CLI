#include "cent/blockchain/block.hpp"
#include "cent/blockchain/merkle.hpp"
#include "cent/consensus/economics.hpp"
#include "cent/consensus/ledger.hpp"
#include "cent/cryptography/hash.hpp"
#include "cent/storage/chain_store.hpp"
#include "cent/networking/p2p.hpp"
#include "cent/rpc/server.hpp"
#include "cent/wallet/keystore.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
using namespace cent;

static void help(){
 std::cout <<
 "CENT Network v0.2.0 - native CENT testnet\n"
 "Usage:\n"
 "  cent init\n"
 "  cent status | cent blockchain | cent block <height>\n"
 "  cent wallet create <wallet-file>\n"
 "  cent wallet address <wallet-file>\n"
 "  cent wallet balance <wallet-file>\n"
 "  cent balance <CNT1-address>\n"
 "  cent send <wallet-file> <CNT1-recipient> <amount-CENT>\n"
 "  cent mine start [count] <wallet-file>\n"
 "  cent node start [port] | cent sync <host> [port]\n"
 "  cent rpc start [port] | cent version | cent help\n\n"
 "Amounts accept up to 8 decimal places. Wallets are encrypted locally.\n"
 "This is experimental software: use only valueless testnet coins.\n";
}
static bool load_chain(ChainStore& store,std::vector<Block>& chain,std::string& err,Ledger& ledger){
 if(!store.load(chain,err))return false;
 if(chain.empty()){err="chain is empty; run cent init";return false;}
 return rebuild_ledger(chain,ledger,err);
}
static bool unlock(const std::string& path,KeyPair& kp,WalletInfo& wi,std::string& err){
 std::string pass;std::cerr<<"Wallet password: ";if(!std::getline(std::cin,pass)){err="password input unavailable";return false;}
 return unlock_wallet(path,pass,kp,wi,err);
}
static bool read_mempool(const std::filesystem::path& p,std::vector<std::string>& txs,std::string& err){
 std::ifstream f(p);if(!f)return true;std::string line;while(std::getline(f,line))if(!line.empty())txs.push_back(line);
 if(txs.size()>1000){err="mempool limit exceeded";return false;}return true;
}
static bool write_mempool(const std::filesystem::path& p,const std::vector<std::string>& txs,std::string& err){
 std::ofstream f(p,std::ios::trunc);if(!f){err="cannot write mempool";return false;}
 for(const auto& t:txs)f<<t<<'\n';return bool(f);
}
int main(int argc,char** argv){
 try{
  const std::filesystem::path data=std::getenv("CENT_DATA_DIR")?std::getenv("CENT_DATA_DIR"):".cent";
  ChainStore store(data);std::string err;const std::string cmd=argc>1?argv[1]:"help";
  if(cmd=="help"||cmd=="--help"){help();return 0;}
  if(cmd=="version"){std::cout<<"0.2.0\n";return 0;}
  if(cmd=="init"){
   if(!store.initialize(err)){std::cerr<<err<<'\n';return 1;}
   std::vector<Block> chain;if(!store.load(chain,err)){std::cerr<<err<<'\n';return 1;}
   if(chain.empty()){
    Block g;g.header.height=0;g.header.previous_hash=std::string(64,'0');g.header.timestamp=unix_time_now();g.header.pow_bits=8;
    g.transactions={"CENT-GENESIS-V1"};g.header.merkle_root=merkle_root({hash256_hex(g.transactions.front())});mine_block(g.header);
    if(!store.append(g,err)){std::cerr<<err<<'\n';return 1;}
    std::cout<<"CENT testnet initialized. Genesis: "<<block_hash(g.header)<<'\n';
   }else std::cout<<"Already initialized; height="<<chain.back().header.height<<'\n';
   return 0;
  }
  if(cmd=="wallet"&&argc>=4&&std::string(argv[2])=="create"){
   WalletInfo wi;std::string pass,confirm;std::cout<<"Choose wallet password (minimum 12 characters): ";
   if(!std::getline(std::cin,pass)){std::cerr<<"password input unavailable\n";return 1;}
   std::cout<<"Confirm password: ";if(!std::getline(std::cin,confirm)||pass!=confirm){std::cerr<<"passwords do not match\n";return 1;}
   if(!create_encrypted_wallet(argv[3],pass,wi,err)){std::cerr<<err<<'\n';return 1;}
   std::cout<<"Encrypted wallet created\nAddress: "<<wi.address<<"\nKeep the wallet file and password safe.\n";return 0;
  }
  if(cmd=="node"&&argc>=3&&std::string(argv[2])=="start"){
   auto port=(unsigned short)(argc>3?std::stoi(argv[3]):8333);
   if(!store.initialize(err)){std::cerr<<err<<'\n';return 1;}
   std::cout<<"CENT P2P listening on "<<port<<'\n';if(!p2p_serve(store,port,err)){std::cerr<<err<<'\n';return 1;}return 0;
  }
  if(cmd=="sync"&&argc>=3){
   auto port=(unsigned short)(argc>3?std::stoi(argv[3]):8333);
   if(!p2p_sync(store,argv[2],port,err)){std::cerr<<err<<'\n';return 1;}
   std::vector<Block> c;Ledger l;if(!load_chain(store,c,err,l)){std::cerr<<"Downloaded chain failed ledger validation: "<<err<<'\n';return 1;}
   std::cout<<"Synchronization complete; validated height="<<c.back().header.height<<'\n';return 0;
  }
  if(cmd=="rpc"&&argc>=3&&std::string(argv[2])=="start"){
   auto port=(unsigned short)(argc>3?std::stoi(argv[3]):8332);
   std::cout<<"CENT local RPC listening on "<<port<<'\n';if(!rpc_serve(store,port,err)){std::cerr<<err<<'\n';return 1;}return 0;
  }
  std::vector<Block> chain;Ledger ledger;
  if(!load_chain(store,chain,err,ledger)){std::cerr<<err<<'\n';return 1;}
  if(cmd=="status"){
   Amount supply=0;for(const auto& a:ledger){if(supply>MAX_MONEY-a.second.balance){std::cerr<<"supply overflow\n";return 1;}supply+=a.second.balance;}
   std::cout<<"network=CENT-testnet\nheight="<<chain.back().header.height<<"\nblocks="<<chain.size()<<"\nissued="<<format_cent_amount(supply)<<" CENT\nmax_money_limit="<<format_cent_amount(MAX_MONEY)<<" CENT\n";return 0;
  }
  if(cmd=="blockchain"){for(const auto& b:chain)std::cout<<b.header.height<<" "<<block_hash(b.header)<<'\n';return 0;}
  if(cmd=="block"&&argc>2){
   auto h=std::stoull(argv[2]);if(h>=chain.size()){std::cerr<<"block height not found\n";return 1;}
   const auto& b=chain[h];std::cout<<"height: "<<h<<"\nhash: "<<block_hash(b.header)<<"\nprevious: "<<b.header.previous_hash<<"\ntransactions: "<<b.transactions.size()<<"\n";for(const auto& tx:b.transactions)std::cout<<"  "<<tx<<'\n';return 0;
  }
  if(cmd=="wallet"&&argc>=4&&(std::string(argv[2])=="address"||std::string(argv[2])=="balance")){
   KeyPair kp;WalletInfo wi;if(!unlock(argv[3],kp,wi,err)){std::cerr<<err<<'\n';return 1;}
   if(std::string(argv[2])=="address"){std::cout<<wi.address<<'\n';return 0;}
   auto it=ledger.find(wi.address);std::cout<<format_cent_amount(it==ledger.end()?0:it->second.balance)<<" CENT\n";return 0;
  }
  if(cmd=="balance"&&argc>=3){
   std::string addr=argv[2];if(!valid_cent_address(addr)){std::cerr<<"invalid CENT address\n";return 1;}
   auto it=ledger.find(addr);std::cout<<format_cent_amount(it==ledger.end()?0:it->second.balance)<<" CENT\n";return 0;
  }
  if(cmd=="send"&&argc>=5){
   KeyPair kp;WalletInfo wi;if(!unlock(argv[2],kp,wi,err)){std::cerr<<err<<'\n';return 1;}
   std::string to=argv[3];Amount amount=0;if(!valid_cent_address(to)||!parse_cent_amount(argv[4],amount)){std::cerr<<"invalid recipient or amount\n";return 1;}
   auto it=ledger.find(wi.address);if(it==ledger.end()||it->second.balance<amount){std::cerr<<"insufficient CENT balance\n";return 1;}
   auto memfile=data/"mempool.dat";std::vector<std::string> pending;if(!read_mempool(memfile,pending,err)){std::cerr<<err<<'\n';return 1;}
   for(const auto& p:pending)if(p.rfind("CENTTX1|"+wi.address+"|",0)==0){std::cerr<<"this wallet already has a pending transaction; mine or clear the mempool first\n";return 1;}
   auto nonce=it->second.nonce+1;auto digest=payment_signing_hash(wi.address,to,amount,nonce,kp.public_key_hex);
   auto sig=sign_digest(kp.private_key_hex,digest);
   pending.push_back(make_payment_payload(wi.address,to,amount,nonce,kp.public_key_hex,sig));
   if(!write_mempool(memfile,pending,err)){std::cerr<<err<<'\n';return 1;}
   std::cout<<"Payment accepted into local mempool\namount="<<format_cent_amount(amount)<<" CENT\nfrom="<<wi.address<<"\nto="<<to<<"\n";return 0;
  }
  if(cmd=="mine"&&argc>=3){
   if(std::string(argv[2])!="start"||argc<4){std::cerr<<"usage: cent mine start [count] <wallet-file>\n";return 1;}
   unsigned count=1;std::string wallet;
   if(argc==4)wallet=argv[3];else{count=(unsigned)std::stoul(argv[3]);wallet=argv[4];}
   if(count==0||count>1000){std::cerr<<"count must be between 1 and 1000\n";return 1;}
   KeyPair kp;WalletInfo wi;if(!unlock(wallet,kp,wi,err)){std::cerr<<err<<'\n';return 1;}
   auto memfile=data/"mempool.dat";
   for(unsigned n=0;n<count;++n){
    std::vector<std::string> pending;if(n==0&&!read_mempool(memfile,pending,err)){std::cerr<<err<<'\n';return 1;}
    Block b;b.header.height=chain.back().header.height+1;b.header.previous_hash=block_hash(chain.back().header);b.header.timestamp=unix_time_now();b.header.pow_bits=8;
    Amount reward=block_subsidy(b.header.height);if(reward<=0){std::cerr<<"block subsidy is zero at this height\n";return 1;}
    b.transactions.push_back("CENTCB1|"+wi.address+"|"+std::to_string(reward)+"|"+std::to_string(b.header.height));
    b.transactions.insert(b.transactions.end(),pending.begin(),pending.end());
    b.header.merkle_root=merkle_root([&](){std::vector<std::string> ids;for(const auto& tx:b.transactions)ids.push_back(hash256_hex(tx));return ids;}());
    mine_block(b.header);
    Ledger candidate=ledger;if(!apply_block_to_ledger(b,candidate,err)){std::cerr<<"block rejected: "<<err<<'\n';return 1;}
    if(!store.append(b,err)){std::cerr<<err<<'\n';return 1;}
    chain.push_back(b);ledger=std::move(candidate);
    std::cout<<"mined height="<<b.header.height<<" hash="<<block_hash(b.header)<<" reward="<<format_cent_amount(reward)<<" CENT transactions="<<b.transactions.size()-1<<'\n';
    if(n==0&&!pending.empty()&&!write_mempool(memfile,{},err)){std::cerr<<err<<'\n';return 1;}
   }
   std::cout<<"Miner reward address: "<<wi.address<<'\n';return 0;
  }
  help();return 1;
 }catch(const std::exception& e){std::cerr<<"error: "<<e.what()<<'\n';return 1;}
}
