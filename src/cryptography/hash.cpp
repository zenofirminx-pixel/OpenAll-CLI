#include "cent/cryptography/hash.hpp"
#include <openssl/evp.h>
#include <stdexcept>
namespace cent {
static std::vector<std::uint8_t> digest(const std::vector<std::uint8_t>& in) {
    std::vector<std::uint8_t> out(32);
    unsigned int n = 0;
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    if (!ctx) throw std::runtime_error("EVP_MD_CTX_new failed");
    bool ok = EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr) == 1 &&
              EVP_DigestUpdate(ctx, in.data(), in.size()) == 1 &&
              EVP_DigestFinal_ex(ctx, out.data(), &n) == 1;
    EVP_MD_CTX_free(ctx);
    if (!ok || n != 32) throw std::runtime_error("SHA-256 failed");
    return out;
}
std::vector<std::uint8_t> sha256(const std::vector<std::uint8_t>& d) { return digest(d); }
std::vector<std::uint8_t> double_sha256(const std::vector<std::uint8_t>& d) { return digest(digest(d)); }
std::string hex_encode(const std::vector<std::uint8_t>& d) {
    static constexpr char h[] = "0123456789abcdef";
    std::string s; s.reserve(d.size()*2);
    for (auto b : d) { s.push_back(h[b >> 4]); s.push_back(h[b & 15]); }
    return s;
}
std::vector<std::uint8_t> hex_decode(const std::string& s) {
    if (s.size()%2) throw std::invalid_argument("odd-length hex");
    auto val=[](char c)->int { if(c>='0'&&c<='9') return c-'0'; if(c>='a'&&c<='f') return c-'a'+10; if(c>='A'&&c<='F') return c-'A'+10; return -1; };
    std::vector<std::uint8_t> out; out.reserve(s.size()/2);
    for (std::size_t i=0;i<s.size();i+=2) { int a=val(s[i]), b=val(s[i+1]); if(a<0||b<0) throw std::invalid_argument("invalid hex"); out.push_back(static_cast<std::uint8_t>((a<<4)|b)); }
    return out;
}
std::string hash256_hex(const std::string& s) {
    return hex_encode(double_sha256(std::vector<std::uint8_t>(s.begin(),s.end())));
}
}
