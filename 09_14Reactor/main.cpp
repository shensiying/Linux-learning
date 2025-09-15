#include "epoll_server.hpp"
#include <memory>

int main()
{
    std::unique_ptr<EpollServer> svr(new EpollServer);
    svr->ServerInit();
    svr->run();
        
    return 0;
}