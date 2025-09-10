#include "select_server.hpp"
#include <memory>

using namespace std;


int main()
{
    std::unique_ptr<SelectServer> svr(new SelectServer());
    svr->ServerInit();
    svr->Run();
    
    return 0;
}