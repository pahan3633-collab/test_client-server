#include "pocket.h"

struct Pocket{
    uint32_t seq;
};

int main(){
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
    {
        std::cerr << "socket failed: " << strerror(errno) << "\n";
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);

    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    Pocket pocket;

    for(uint32_t i = 1; i <= 10; i++){
        pocket.seq = i;
        if(sendto(sock, &pocket, sizeof(pocket), 0, (sockaddr*)&addr, sizeof(addr)) < 0){
            std::cerr << "sendto error: " << strerror(errno) << "\n";
            return 1;
        }
        std::cout << "Sent: " << i << std::endl;
    }
    

    close(sock);
    return 0;
}