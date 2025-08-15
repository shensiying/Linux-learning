#include <iostream>
#include <pthread.h>
#include "sock.hpp"

class ThreadData
{
public:
    ThreadData(int sockfd)
        : _sockfd(sockfd)
    {}

    int getsockfd()
    {
        return _sockfd;
    }

private:
    int _sockfd;
};

class HttpServer
{
public:
    HttpServer(uint16_t port)
        : _port(port)
    {}

    ~HttpServer()
    {}

    static void* handler(void* argc)
    {
        pthread_detach(pthread_self());
        ThreadData* td = static_cast<ThreadData*>(argc);

        char inbuffer[4096];
        int sockfd = td->getsockfd();
        while(1)
        {
            //浏览器断开后 recv就会返回0  然后应该离开循环 但是你下面还在send发送 导致出现了异常被操作系统杀掉
            int n = recv(sockfd, inbuffer, sizeof(inbuffer), 0); 
            if(n > 0)
            {
                inbuffer[n] = '\0';
                std::cout << inbuffer;
            }
            else
            {
                break;
            }

            // 响应
            // 状态行 Http_version 状态码 状态描述
            // 响应报头 \r\n
            // 空行 \r\n
            // content


            std::string content = "I want to accompany you to the ends of the earth";

            std::string response_line = "HTTP/1.0 200 OK\r\n";

            std::string response_hander = "Content-Length: ";
            response_hander += std::to_string(content.size());
            response_hander += "\r\n";

            response_hander += "\r\n";

            std::string response = response_line + response_hander + content;

            send(sockfd, response.c_str(), response.size(), 0);
        } 
        delete td;
    }

    bool start()
    {
        _listensock.Socket();
        _listensock.Bind(_port);
        _listensock.Listen();

        while(1)
        {
            std::string client_ip;
            uint16_t client_port;
            int sockfd = _listensock.Accept(client_ip, client_port);

            ThreadData* td = new ThreadData(sockfd);
            pthread_t pid;
            pthread_create(&pid, nullptr, handler, td);
        }

    }

private:
    Sock _listensock;
    uint16_t _port;
};