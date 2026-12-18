#include "cent/rpc/server.hpp"
#include "cent/blockchain/block.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sstream>
namespace cent {
static std::string body(ChainStore& st,const std::string& p){std::vector<Block> c;std::string e;if(!st.load(c,e))return "{\"error\":\"chain unavailable\"}";std::ostringstream o;if(p=="/api/status")o<<"{\"network\":\"CENT\",\"height\":"<<(c.empty()?0:c.back().header.height)<<",\"blocks\":"<<c.size()<<"}";else if(p=="/api/blocks"){o<<"{\"blocks\":[";for(size_t i=0;i<c.size();++i){if(i)o<<",";o<<"{\"height\":"<<c[i].header.height<<",\"hash\":\""<<block_hash(c[i].header)<<"\"}";}o<<"]}";}else o<<"{\"error\":\"not found\"}";return o.str();}
bool rpc_serve(ChainStore& st,unsigned short port,std::string& e){int s=socket(AF_INET,SOCK_STREAM,0);int one=1;setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&one,sizeof one);sockaddr_in a{};a.sin_family=AF_INET;a.sin_addr.s_addr=htonl(INADDR_LOOPBACK);a.sin_port=htons(port);if(s<0||bind(s,(sockaddr*)&a,sizeof a)<0||listen(s,20)<0){e="RPC bind/listen failed";if(s>=0)close(s);return false;}for(;;){int fd=accept(s,nullptr,nullptr);if(fd<0)continue;char b[2048]{};int n=recv(fd,b,sizeof b-1,0);std::string q=n>0?b:"";auto x=q.find(' '),y=q.find(' ',x==std::string::npos?0:x+1);auto path=x==std::string::npos?"/":q.substr(x+1,y-x-1);auto data=body(st,path);std::string out="HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: "+std::to_string(data.size())+"\r\nConnection: close\r\n\r\n"+data;send(fd,out.data(),out.size(),0);close(fd);}}
}
