#include "cent/consensus/ledger.hpp"
#include "cent/consensus/economics.hpp"
#include "cent/cryptography/secp256k1.hpp"
#include "cent/cryptography/hash.hpp"
#include <limits>
#include <sstream>
namespace cent {
static std::vector<std::string> split(const std::string& s,char delim){
 std::vector<std::string> v; std::stringstream ss(s); std::string x;
 while(std::getline(ss,x,delim))v.push_back(x); return v;
}
std::string payment_signing_hash(const std::string& from,const std::string& to,Amount amount,std::uint64_t nonce,const std::string& pub){
 return hash256_hex("CENT-PAYMENT-v1|"+from+"|"+to+"|"+std::to_string(amount)+"|"+std::to_string(nonce)+"|"+pub);
}
std::string make_payment_payload(const std::string& from,const std::string& to,Amount amount,std::uint64_t nonce,const std::string& pub,const std::string& sig){
 return "CENTTX1|"+from+"|"+to+"|"+std::to_string(amount)+"|"+std::to_string(nonce)+"|"+pub+"|"+sig;
}
bool apply_block_to_ledger(const Block& block,Ledger& ledger,std::string& error){
 if(block.header.height==0){
  if(block.transactions.size()!=1||block.transactions[0]!="CENT-GENESIS-V1"){error="invalid genesis payload";return false;}
  return true;
 }
 if(block.transactions.empty()){error="missing coinbase";return false;}
 auto cb=split(block.transactions.front(),'|');
 if(cb.size()!=4||cb[0]!="CENTCB1"){error="invalid coinbase format";return false;}
 Amount reward=0; std::uint64_t height=0;
 try{reward=std::stoll(cb[2]);height=std::stoull(cb[3]);}catch(...){error="invalid coinbase number";return false;}
 if(height!=block.header.height||reward!=block_subsidy(height)||reward<=0||!valid_cent_address(cb[1])){error="coinbase reward or height invalid";return false;}
 Amount total_supply=0;
 for(const auto& entry:ledger){
  if(entry.second.balance<0||total_supply>MAX_MONEY-entry.second.balance){error="invalid ledger supply";return false;}
  total_supply+=entry.second.balance;
 }
 if(total_supply>MAX_MONEY-reward){error="maximum CENT supply exceeded";return false;}
 auto& miner=ledger[cb[1]];
 if(miner.balance>MAX_MONEY-reward){error="account balance overflow";return false;}
 miner.balance+=reward;
 for(std::size_t i=1;i<block.transactions.size();++i){
  auto f=split(block.transactions[i],'|');
  if(f.size()!=7||f[0]!="CENTTX1"){error="invalid payment transaction format";return false;}
  Amount amount=0;std::uint64_t nonce=0;
  try{amount=std::stoll(f[3]);nonce=std::stoull(f[4]);}catch(...){error="invalid payment number";return false;}
  if(amount<=0||amount>MAX_MONEY||!valid_cent_address(f[1])||!valid_cent_address(f[2])){error="invalid payment amount or address";return false;}
  if(address_from_public_key(f[5])!=f[1]){error="payment public key does not match sender";return false;}
  auto& sender=ledger[f[1]];
  if(nonce!=sender.nonce+1){error="incorrect account nonce";return false;}
  if(sender.balance<amount){error="insufficient CENT balance";return false;}
  auto digest=payment_signing_hash(f[1],f[2],amount,nonce,f[5]);
  if(!verify_digest(f[5],digest,f[6])){error="invalid payment signature";return false;}
  if(ledger[f[2]].balance>MAX_MONEY-amount){error="recipient balance overflow";return false;}
  sender.balance-=amount;
  ledger[f[2]].balance+=amount;
  sender.nonce=nonce;
 }
 return true;
}
bool rebuild_ledger(const std::vector<Block>& chain,Ledger& ledger,std::string& error){
 ledger.clear();
 for(std::size_t i=0;i<chain.size();++i){
  if(chain[i].header.height!=i){error="non-contiguous chain height";return false;}
  if(!apply_block_to_ledger(chain[i],ledger,error)){error="block "+std::to_string(i)+": "+error;return false;}
 }
 return true;
}
bool valid_cent_address(const std::string& address){
 if(address.size()!=44||address.compare(0,4,"CNT1")!=0)return false;
 for(std::size_t i=4;i<address.size();++i){char c=address[i];if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;}
 return true;
}
bool parse_cent_amount(const std::string& text,Amount& amount){
 if(text.empty()||text[0]=='-'||text[0]=='+')return false;
 auto p=text.find('.'); std::string whole=text.substr(0,p),frac=p==std::string::npos?"":text.substr(p+1);
 if(whole.empty()||frac.size()>8)return false;
 for(char c:whole)if(c<'0'||c>'9')return false;
 for(char c:frac)if(c<'0'||c>'9')return false;
 while(frac.size()<8)frac.push_back('0');
 try{
  auto w=std::stoll(whole);auto f=frac.empty()?0:std::stoll(frac);
  if(w>(MAX_MONEY-f)/COIN)return false;
  amount=w*COIN+f;return amount>0&&amount<=MAX_MONEY;
 }catch(...){return false;}
}
std::string format_cent_amount(Amount amount){
 bool neg=amount<0;if(neg)amount=-amount;
 auto whole=amount/COIN,frac=amount%COIN;
 std::string f=std::to_string(frac);f=std::string(8-f.size(),'0')+f;
 while(!f.empty()&&f.back()=='0')f.pop_back();
 return (neg?"-":"")+std::to_string(whole)+(f.empty()?"":"."+f);
}
}
