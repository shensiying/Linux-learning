#include "poll_server.hpp"
#include <memory>

using namespace std;


int main()
{
    std::unique_ptr<PolltServer> svr(new PolltServer());
    svr->PollInit();
    svr->Run();
    
    return 0;
}