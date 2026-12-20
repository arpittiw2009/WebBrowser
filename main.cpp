#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdexcept>
#pragma comment(lib, "Ws2_32.lib")
using namespace std;


class WinsockSession {
public:
    WinsockSession() {
        WSADATA mywsa;
        if (WSAStartup(MAKEWORD(2, 2), &mywsa) != 0) {
            throw runtime_error("WSAStartup failed");
        }
    }                                 
    ~WinsockSession() { WSACleanup(); }
};                                   

class SocketGuard {
public:
    SOCKET s = INVALID_SOCKET;
    ~SocketGuard() {
        if (s != INVALID_SOCKET) closesocket(s);
    }
};     


SOCKET connectTo(const string &host, int port){

addrinfo hints = {}, *res = nullptr;
hints.ai_family = AF_UNSPEC;
hints.ai_socktype = SOCK_STREAM;
string portstr=to_string(port);
int err = getaddrinfo(host.c_str(),portstr.c_str(),&hints,&res);

if(err!=0) throw runtime_error("DNS lookup fialed"+ to_string(err));

SOCKET sock = INVALID_SOCKET;
for( addrinfo* p= res ; p!=nullptr; p=p->ai_next){
    sock= socket(p->ai_family , p->ai_socktype, p->ai_protocol);
    if(sock ==INVALID_SOCKET) {
        continue;
    }
    if(connect(sock, p->ai_addr, (int)p->ai_addrlen)==0){
        break;
    }
    closesocket(sock);
    sock=INVALID_SOCKET;
    
}

freeaddrinfo(res);

if(sock==INVALID_SOCKET){
    throw runtime_error("FAiled to connect");
}


return sock;}

string httpGet(const std::string& host, int port, const std::string& path) {
WinsockSession winsock;
SocketGuard conn;
conn.s = connectTo(host,port);

  string request = "GET " + path + " HTTP/1.0\r\n";
    request += "Host: " + host + "\r\n";
    request += "Connection: close\r\n";
    request += "\r\n";

size_t sent =0;
while(sent < request.size()){
    int n = send(conn.s, request.c_str() + sent, (int)(request.size() - sent), 0);
    if(n==SOCKET_ERROR){
    throw runtime_error("failed"+to_string(WSAGetLastError()));}
    sent+=n;

}
string response;
char buffer[4096];
int n;
while ((n = recv(conn.s, buffer, sizeof(buffer), 0)) > 0) {
    response.append(buffer, n);
}
return response;
}   


string getBody(const string & response){
    size_t pos = response.find("\r\n\r\n");
    if(pos==string::npos) return response;
    return response.substr(pos+4);

}

void showText(const string& body){
    bool inTag=false;
    for(char c: body){
        if(c=='<') inTag=true;
        else if(c=='>') inTag=false;
        else if(!inTag) cout<<c;
    
    }
}

int main(){
    try{
        string response = httpGet("neverssl.com", 80, "/");
cout << response.size() << "\n";

cout << response << "\n";

    }catch(const exception& e){
        cerr<<"Error:"<<e.what()<<'\n';
        return 1;
    }
    return 0;
}




