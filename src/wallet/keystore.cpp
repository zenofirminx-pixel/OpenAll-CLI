#include "cent/wallet/keystore.hpp"
#include "cent/cryptography/secp256k1.hpp"
#include "cent/cryptography/hash.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include <fstream>
namespace cent {
bool create_encrypted_wallet(const std::filesystem::path& path,const std::string& pass,WalletInfo& info,std::string& err){
 if(pass.size()<12){err="password must contain at least 12 characters";return false;}
 try{
  auto kp=generate_keypair(); unsigned char salt[16],iv[12],key[32];
  if(RAND_bytes(salt,sizeof salt)!=1||RAND_bytes(iv,sizeof iv)!=1){err="secure random generation failed";return false;}
  if(PKCS5_PBKDF2_HMAC(pass.c_str(),(int)pass.size(),salt,sizeof salt,250000,EVP_sha256(),sizeof key,key)!=1){err="key derivation failed";return false;}
  EVP_CIPHER_CTX* c=EVP_CIPHER_CTX_new(); if(!c){OPENSSL_cleanse(key,sizeof key);err="cipher initialization failed";return false;}
  std::vector<unsigned char> out(kp.private_key_hex.size()+16); int n=0,total=0; unsigned char tag[16];
  bool ok=EVP_EncryptInit_ex(c,EVP_aes_256_gcm(),nullptr,key,iv)==1 &&
   EVP_EncryptUpdate(c,out.data(),&n,(const unsigned char*)kp.private_key_hex.data(),(int)kp.private_key_hex.size())==1;
  total=n; ok=ok&&EVP_EncryptFinal_ex(c,out.data()+total,&n)==1;total+=n;
  ok=ok&&EVP_CIPHER_CTX_ctrl(c,EVP_CTRL_GCM_GET_TAG,16,tag)==1;
  EVP_CIPHER_CTX_free(c);OPENSSL_cleanse(key,sizeof key);
  if(!ok){err="wallet encryption failed";return false;}out.resize(total);
  std::ofstream f(path,std::ios::binary|std::ios::trunc);if(!f){err="cannot create wallet file";return false;}
  f<<"CENTWALLET1\n"<<hex_encode(std::vector<unsigned char>(salt,salt+sizeof salt))<<"\n"<<hex_encode(std::vector<unsigned char>(iv,iv+sizeof iv))<<"\n"<<hex_encode(out)<<"\n"<<hex_encode(std::vector<unsigned char>(tag,tag+sizeof tag))<<"\n";f.close();
  std::filesystem::permissions(path,std::filesystem::perms::owner_read|std::filesystem::perms::owner_write,std::filesystem::perm_options::replace);
  info={address_from_public_key(kp.public_key_hex),kp.public_key_hex};return true;
 }catch(const std::exception& e){err=e.what();return false;}
}
}
