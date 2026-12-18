#include "cent/networking/p2p.hpp"
#include "cent/blockchain/block.hpp"
#include "cent/consensus/ledger.hpp"
#include "cent/cryptography/hash.hpp"
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <sstream>
#include <thread>
namespace cent {
static std::string pack(const Block& b){
 const auto& h=b.header;std::ostringstream o;
 o<<h.network_magic<<' '<<h.version<<' '<<h.height<<' '<<h.previous_hash<<' '<<h.merkle_root<<' '<<h.timestamp<<' '<<h.nonce<<' '<<unsigned(h.pow_bits)<<' '<<b.transactions.size();
 for(const auto& tx:b.transactions)o<<' '<<hex_encode(std::vector<std::uint8_t>(tx.begin(),tx.end()));
 return o.str();
}
static bool unpack(const std::string& s,Block& b){
 std::istringstream in(s);unsigned m,v,bits;std::size_t count;
 if(!(in>>m>>v>>b.header.height>>b.header.previous_hash>>b.header.merkle_root>>b.header.timestamp>>b.header.nonce>>bits>>count)||count==0||count>10000)return false;
 b.header.network_magic=m;b.header.version=v;b.header.pow_bits=(uint8_t)bits;
 for(std::size_t i=0;i<count;++i){std::string tx;if(!(in>>tx))return false;try{auto d=hex_decode(tx);b.transactions.emplace_back(d.begin(),d.end());}catch(...){return false;}}
 std::string extra;if(in>>extra)return false;std::string e;return validate_block_structure(b,e);
}
static void client(int fd,ChainStore store){
 char buf[80]{};int n=recv(fd,buf,sizeof(buf)-1,0);
 if(n<=0||std::string(buf,n).find("CENT/1 GETCHAIN")!=0){close(fd);return;}
 std::vector<Block> c;std::string e;
 if(store.load(c,e))for(auto& b:c){auto line=pack(b)+"\n";send(fd,line.data(),line.size(),MSG_NOSIGNAL);}
 send(fd,"END\n",4,MSG_NOSIGNAL);close(fd);
}
bool p2p_serve(ChainStore& st,unsigned short port,std::string& e){
 int s=socket(AF_INET,SOCK_STREAM,0);if(s<0){e="P2P socket failed";return false;}
 int one=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&one,sizeof one);
 sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=INADDR_ANY;a.sin_port=htons(port);
 if(bind(s,(sockaddr*)&a,sizeof a)<0||listen(s,20)<0){e="P2P bind/listen failed";close(s);return false;}
 for(;;){int fd=accept(s,nullptr,nullptr);if(fd>=0)std::thread(client,fd,st).detach();}
}
bool p2p_sync(ChainStore& st,const std::string& host,unsigned short port,std::string& e){
 addrinfo h{};h.ai_socktype=SOCK_STREAM;addrinfo* res=nullptr;auto ps=std::to_string(port);
 if(getaddrinfo(host.c_str(),ps.c_str(),&h,&res)){e="peer lookup failed";return false;}
 int fd=-1;for(auto p=res;p;p=p->ai_next){fd=socket(p->ai_family,p->ai_socktype,p->ai_protocol);if(fd>=0&&connect(fd,p->ai_addr,p->ai_addrlen)==0)break;if(fd>=0)close(fd);fd=-1;}
 freeaddrinfo(res);if(fd<0){e="peer connection failed";return false;}
 send(fd,"CENT/1 GETCHAIN\n",16,0);std::vector<Block> local;if(!st.load(local,e)){close(fd);return false;}
 Ledger ledger;if(!rebuild_ledger(local,ledger,e)){close(fd);return false;}
 std::string line;char c;
 while(recv(fd,&c,1,0)==1){
  if(c=='\n'){if(line=="END")break;if(!line.empty()){Block b;if(!unpack(line,b)){e="invalid peer block";close(fd);return false;}
   if(b.header.height>=local.size()){
    if(b.header.height!=local.size()||(!local.empty()&&b.header.previous_hash!=block_hash(local.back().header))||(local.empty()&&(b.header.height!=0||b.header.previous_hash!=std::string(64,'0')))){e="peer chain is not a contiguous extension";close(fd);return false;}
    Ledger candidate=ledger;
    if(!apply_block_to_ledger(b,candidate,e)){e="peer block failed CENT ledger validation: "+e;close(fd);return false;}
    if(!st.append(b,e)){close(fd);return false;}
    local.push_back(b);ledger=std::move(candidate);
   }
  }line.clear();}else if(line.size()<1000000)line+=c;else{e="oversized peer record";close(fd);return false;}
 }
 close(fd);return true;
}
}
