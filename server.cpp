#include "pocket.h"

struct Pocket{
    uint32_t seq;
};

int main()
{

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
    {
        std::cerr << "socket failed: " << strerror(errno) << "\n";
        return 1;

    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if(bind(sock, (sockaddr *)&addr, sizeof(addr)) < 0){
        std::cerr << "bind failed: " << strerror(errno) << "\n";
        return 1;
    }

    sockaddr_in cl_addr{};
    socklen_t cl_len = sizeof(cl_addr);

    Pocket pocket;

    uint32_t receiv = 0;
    uint32_t exept = 1;
    uint32_t lost = 0;

    while (true)
    {
        if(recvfrom(sock, &pocket, sizeof(pocket), 0, (sockaddr *)&cl_addr, &cl_len) < 0){
            std::cerr << "recvfrom error: " << strerror(errno) << "\n";
            return 1;
        }
        receiv++;

        if(pocket.seq != exept){
            lost += (pocket.seq - exept);
            exept = pocket.seq + 1;
        }else{
            exept++;
        }
        std::cout << "Received: " << pocket.seq << " | total=" << receiv << " | lost=" << lost << std::endl; 
    }

    close(sock);

    return 0;
}