#include "cent/cryptography/secp256k1.hpp"
#include "cent/cryptography/hash.hpp"
#include <openssl/ec.h>
#include <openssl/obj_mac.h>
#include <openssl/rand.h>
#include <openssl/ecdsa.h>
#include <openssl/evp.h>
#include <openssl/bn.h>
#include <memory>
#include <stdexcept>
namespace cent {
using EC=std::unique_ptr<EC_KEY,decltype(&EC_KEY_free)>;
static EC new_key(){ EC k(EC_KEY_new_by_curve_name(NID_secp256k1),EC_KEY_free); if(!k) throw std::runtime_error("secp256k1 initialization failed"); return k; }
static std::string pub_hex(const EC_KEY* k){
 const EC_GROUP* g=EC_KEY_get0_group(k); const EC_POINT* p=EC_KEY_get0_public_key(k);
 size_t n=EC_POINT_point2oct(g,p,POINT_CONVERSION_COMPRESSED,nullptr,0,nullptr);
 std::vector<unsigned char> b(n); if(!EC_POINT_point2oct(g,p,POINT_CONVERSION_COMPRESSED,b.data(),b.size(),nullptr)) throw std::runtime_error("public key serialization failed");
 return hex_encode(b);
}
static EC from_private(const std::string& h){
 auto b=hex_decode(h); if(b.size()!=32) throw std::invalid_argument("private key must be 32-byte hex");
 EC k=new_key(); BIGNUM* d=BN_bin2bn(b.data(),static_cast<int>(b.size()),nullptr);
 if(!d || EC_KEY_set_private_key(k.get(),d)!=1){BN_free(d);throw std::runtime_error("invalid private key");}
 const EC_GROUP* g=EC_KEY_get0_group(k.get()); EC_POINT* p=EC_POINT_new(g);
 bool ok=p && EC_POINT_mul(g,p,d,nullptr,nullptr,nullptr)==1 && EC_KEY_set_public_key(k.get(),p)==1;
 BN_free(d); EC_POINT_free(p); if(!ok) throw std::runtime_error("public key derivation failed");
 return k;
}
KeyPair generate_keypair(){
 EC k=new_key(); if(EC_KEY_generate_key(k.get())!=1) throw std::runtime_error("secure key generation failed");
 const BIGNUM* d=EC_KEY_get0_private_key(k.get()); std::vector<unsigned char> b(32);
 if(BN_bn2binpad(d,b.data(),32)!=32) throw std::runtime_error("private key serialization failed");
 return {hex_encode(b),pub_hex(k.get())};
}
std::string public_key_from_private(const std::string& h){auto k=from_private(h);return pub_hex(k.get());}
std::string sign_digest(const std::string& priv,const std::string& digest){
 auto k=from_private(priv); auto d=hex_decode(digest); if(d.size()!=32) throw std::invalid_argument("digest must be 32 bytes");
 unsigned int n=ECDSA_size(k.get()); std::vector<unsigned char> sig(n);
 if(ECDSA_sign(0,d.data(),static_cast<int>(d.size()),sig.data(),&n,k.get())!=1) throw std::runtime_error("ECDSA signing failed");
 sig.resize(n); return hex_encode(sig);
}
bool verify_digest(const std::string& pub,const std::string& digest,const std::string& signature){
 try{
  auto p=hex_decode(pub),d=hex_decode(digest),s=hex_decode(signature); if(d.size()!=32) return false;
  EC k=new_key(); const EC_GROUP* g=EC_KEY_get0_group(k.get()); EC_POINT* point=EC_POINT_new(g);
  bool parsed=point && EC_POINT_oct2point(g,point,p.data(),p.size(),nullptr)==1 && EC_KEY_set_public_key(k.get(),point)==1;
  EC_POINT_free(point); if(!parsed) return false;
  return ECDSA_verify(0,d.data(),static_cast<int>(d.size()),s.data(),static_cast<int>(s.size()),k.get())==1;
 }catch(...){return false;}
}
std::string address_from_public_key(const std::string& pub){
 auto bytes=hex_decode(pub); auto digest=sha256(bytes); digest.resize(20);
 return "CNT1"+hex_encode(digest);
}
}
