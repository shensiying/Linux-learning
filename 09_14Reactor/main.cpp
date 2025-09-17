#include "tcp_server.hpp"
#include "calculator.hpp"
#include <memory>

Calculator calculator; 

void OnMessage(std::shared_ptr<Connection> connection)
{
    // 处理信息 
    std::string response_str = calculator.Handler(connection->GetInbuffer());
    // std::cout << res << std::endl;
    
    // 把结果回应写入 输出缓冲区
    connection->AppendOutbuffer(response_str);
    // 发送
    connection->_cb_tcp_server->Sender(connection);
}

int main()
{
    std::unique_ptr<TcpServer> svr(new TcpServer(8080, OnMessage));
    svr->ServerInit();
    svr->Run();
        
    return 0;
}