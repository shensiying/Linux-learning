#include "tcp_server.hpp"
#include <memory>

int main()
{
    std::unique_ptr<TcpServer> svr(new TcpServer);
    svr->ServerInit();
    svr->Run();
        
    return 0;
}