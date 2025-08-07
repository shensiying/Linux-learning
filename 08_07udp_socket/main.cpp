#include <iostream>
#include <memory>
#include "udpserver.hpp"

std::string handler(const std::string& str)
{
    std::string ret = "Server get a message  ##  " + str;

    return ret;
}

void usage(std::string proc)
{
    std::cout << "\n\rUsage : " << proc << "port[1023+]\n" << std::endl; 
}

int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        usage(argv[0]);
        exit(0);
    }

    uint16_t port = std::stoi(argv[1]);
    std::unique_ptr<UdpServer> svr(new UdpServer(port));

    svr->init();

    svr->run(handler);

    return 0;
}