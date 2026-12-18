#include "cent/transactions/transaction.hpp"
#include "cent/cryptography/hash.hpp"
#include "cent/cryptography/secp256k1.hpp"
#include <limits>
#include <set>
#include <sstream>
namespace cent {
static void put_u32(std::string& s,std::uint32_t v){for(int i=0;i<4;++i)s.push_back(char(v>>(8*i)));}
static void put_u64(std::string& s,std::uint64_t v){for(int i=0;i<8;++i)s.push_back(char(v>>(8*i)));}
static void put_str(std::string& s,const std::string& v){if(v.size()>65535)throw std::invalid_argument("field too long");put_u32(s,static_cast<std::uint32_t>(v.size()));s+=v;}
std::string transaction_signing_hash(const Transaction& tx){
 std::string s="CENT-TX-SIGN-v1";put_u32(s,tx.version);put_u32(s,static_cast<std::uint32_t>(tx.inputs.size()));
 for(const auto& i:tx.inputs){put_str(s,i.previous.txid);put_u32(s,i.previous.index);put_str(s,i.public_key_hex);}
 put_u32(s,static_cast<std::uint32_t>(tx.outputs.size()));
 for(const auto& o:tx.outputs){put_u64(s,static_cast<std::uint64_t>(o.amount));put_str(s,o.address);}
 return hash256_hex(s);
}
std::string transaction_id(const Transaction& tx){
 std::string s=transaction_signing_hash(tx);
 for(const auto& i:tx.inputs)put_str(s,i.signature_hex);
 return hash256_hex(s);
}
bool sign_transaction_input(Transaction& tx,std::size_t index,const std::string& priv){
 if(index>=tx.inputs.size()) return false;
 tx.inputs[index].public_key_hex=public_key_from_private(priv);
 tx.inputs[index].signature_hex=sign_digest(priv,transaction_signing_hash(tx));
 return true;
}
bool validate_transaction(const Transaction& tx,const UtxoSet& set,Amount& fee,std::string& error){
 fee=0;if(tx.inputs.empty()||tx.outputs.empty()){error="transaction needs inputs and outputs";return false;}
 std::set<OutPoint> seen; Amount in=0,out=0; const auto digest=transaction_signing_hash(tx);
 for(const auto& i:tx.inputs){
  if(!seen.insert(i.previous).second){error="duplicate transaction input";return false;}
  auto it=set.find(i.previous);if(it==set.end()){error="input UTXO missing or already spent";return false;}
  if(address_from_public_key(i.public_key_hex)!=it->second.address){error="input public key does not own UTXO";return false;}
  if(!verify_digest(i.public_key_hex,digest,i.signature_hex)){error="invalid ECDSA signature";return false;}
  if(it->second.amount<0||in>MAX_MONEY-it->second.amount){error="input amount overflow";return false;} in+=it->second.amount;
 }
 for(const auto& o:tx.outputs){
  if(o.amount<=0||o.amount>MAX_MONEY||o.address.rfind("CNT1",0)!=0){error="invalid output amount or CENT address";return false;}
  if(out>MAX_MONEY-o.amount){error="output amount overflow";return false;}out+=o.amount;
 }
 if(out>in){error="outputs exceed inputs";return false;}
 fee=in-out;return true;
}
bool apply_transaction(const Transaction& tx,UtxoSet& set,std::string& error){
 Amount fee=0;if(!validate_transaction(tx,set,fee,error))return false;
 for(const auto& i:tx.inputs)set.erase(i.previous);
 const auto id=transaction_id(tx);
 for(std::size_t i=0;i<tx.outputs.size();++i)set.emplace(OutPoint{id,static_cast<std::uint32_t>(i)},Coin{tx.outputs[i].amount,tx.outputs[i].address});
 return true;
}
}
