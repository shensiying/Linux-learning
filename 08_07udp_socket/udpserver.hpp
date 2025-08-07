#include <iostream>
#include <string>
#include <cstring>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "log.hpp"
#include <functional>

typedef std::function<std::string(const std::string&)> func_t;

std::string defaultIp = "0.0.0.0";
std::uint16_t defaultPort = 8080;

enum
{
    SOCKERT_FAIL = 1,
    BIND_FAIL,
};

Log lg;


class UdpServer
{

public:
    UdpServer(uint16_t port = defaultPort, std::string ip = defaultIp)
        : _port(port)
        , _ip(ip)
    {
    }

    void init()
    {
        // 创建套接字
        _sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if(_sockfd == -1)
        {
            lg(Fatal, "sorket create fail, sockfd : %d", _sockfd);
            exit(SOCKERT_FAIL);
        }
        lg(Info, "sorket create success, sockfd : %d", _sockfd);

        // 绑定套接字
        struct sockaddr_in local;
        bzero(&local, sizeof(local));

        local.sin_family = AF_INET;        // 表明自己的类型
        local.sin_port = htons(_port);     // 大端
        // string -> uint36_t  // 网络序列
        local.sin_addr.s_addr = inet_addr(_ip.c_str());

        if(bind(_sockfd, (const struct sockaddr*)&local, sizeof(local)) < 0)
        {
            lg(Fatal, "bind error, errno : %d, err string: %s", errno, strerror(errno));
            exit(BIND_FAIL);
        }
        lg(Info, "bind success, errno : %d, err string: %s", errno, strerror(errno));

    }

    void run(func_t func)
    {
        _isrunning = true;
        char inbuffer[1024];
        
        while(_isrunning)
        {
            struct sockaddr_in client;
            socklen_t len = sizeof(client);
            ssize_t n = recvfrom(_sockfd, inbuffer, sizeof(inbuffer) - 1, 0, (struct sockaddr*)&client, &len);
            if(n < 0)
            {
                lg(Warning, "recvfrom error, errno : %d, err string: %s", errno, strerror(errno));
                continue;
            }
            //lg(Info, "recvfrom success, errno : %d, err string: %s", errno, strerror(errno));

            inbuffer[n] = '\0';

            std::string ret = func(inbuffer);

            std::cout << ret << std::endl;

            sendto(_sockfd, ret.c_str(), ret.size(), 0, (struct sockaddr*)&client, len);
        }
    }

    ~UdpServer()
    {

    }
    
private:
    std::string _ip;  // ip地址
    uint16_t _port;   // 端口号
    int _sockfd;       // 套接字文件描述符
    bool _isrunning;
};