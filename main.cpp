#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;


class WinsockSession{
    WinsockSession(){
        WSADATA mywsa;
        if(WSAStartup(WINSOCK,&mywsa))!=0){
            throw runtime_error("WSAStarup failed");
        };
        ~WindockSession(){WSACleanup();}
    }};

Socket connectTo(const string &host, int port){

addrinfo hints = {}, *res = nullptr;
hints.ai_family = AF_UNSPEC;
hints.ai_socktype = SOCK_STREAM;
string portstr=to_string(port);
int err = getaddrinfo(host.c_str(),port.c_str(),&hints,&res);

if(err!=0) throw runtime_error("DNS lookup fialed"+ to_string(err));

Socket sock = INVALID_SOCKET;
for( addrinfo* p= res ; p!=nullptr; p=p->ai_next){
    sock= socket(res->ai_family , res->ai_socktype, res->ai_protocol);
    if(sock ==INVALID_SOCKET) {
        continue;
    }
    if(connect(sock, res->ai_addr, (int)res->ai_addrlen==0){
        break;
    }
    closesocket(sock);
    sock=INVALID_SOCKET;
    
}

freeaddrinfo(res);

if(sock= INVALID_SOCKET){
    throw runtime_error
}


return sock;

string httpGet(const std::string& host, int port, const std::string& path) {
    


}