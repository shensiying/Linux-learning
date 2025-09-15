#pragma once 


#include <iostream>
#include <string>
#include <functional>
#include <memory>
#include <unordered_map>
#include "sock.hpp"
#include "comm.hpp"
#include "epoller.hpp"

class Connection;
class TcpServer;

const

const int Max_Num = 1024;
const int Max_Num_Wait_Num = 64;

const int EPOLL_IN = EPOLLIN | EPOLLET;
const int EPOLL_OUT = EPOLLOUT | EPOLLET;

typedef std::function<void(std::shared_ptr<Connection>)> func_t;

class Connection
{
public:
    Connection(int sockfd, func_t read_cb, func_t write_cb, func_t except_cb, std::shared_ptr<class TcpServer> cb_tcp_server)
        : _sockfd(sockfd)
        , _read_cb(read_cb)
        , _write_cb(write_cb)
        , _except_cb(except_cb)
        , _cb_tcp_server(cb_tcp_server)
    {

    }
private:
    int _sockfd;

    // 缓冲区
    std::string inbuffer;
    std::string outbuffer;

public:
    func_t _read_cb;
    func_t _write_cb;
    func_t _except_cb;

    // 回调指针
    std::shared_ptr<class TcpServer> _cb_tcp_server;
};


class TcpServer
{
public:
    TcpServer(uint16_t port = 8080)
        : _port(port)
        , _listen_ptr(new Sock)
        , _epoll_ptr(new Epoller)
    {}

    ~TcpServer()
    {

    }

    void ServerInit()
    {
        _listen_ptr->Socket();
        SetNonBlock(_listen_ptr->GetSockfd());
        _listen_ptr->Bind(_port);
        _listen_ptr->Listen();
        
        AddConnection(_listen_ptr->GetSockfd(), nullptr, nullptr, nullptr);
    }
    
    void AddConnection(int fd, func_t read_cb, func_t write_cb, func_t except_cb)
    {
        // 建立新的Connection 节点
        std::shared_ptr<Connection> newnode(new Connection(fd, read_cb, write_cb, except_cb, (std::shared_ptr<class TcpServer>)this));

        // 加入epoll中
        _epoll_ptr->EpollUpdate(EPOLL_CTL_ADD, fd, EPOLL_IN);

        //插入 _connections
        _connections[fd] = newnode;
    }

    void handler(struct epoll_event* events, int num)
    {

    }

    void Dispatcher(int timeout)
    {
        struct epoll_event recv[Max_Num];
        int n = _epoll_ptr->EpollWait(recv, Max_Num_Wait_Num, timeout);
        if(n > 0)
        {
            for(int i = 0; i < n; i++)
            {
                int fd = recv[i].data.fd;
                uint32_t events = recv[i].events;


                // 统一把异常转化为读写异常
                if(events & EPOLLERR)
                    events |= (EPOLLIN | EPOLLOUT);
                if(events & EPOLLHUP)
                     events |= (EPOLLIN | EPOLLOUT);

                if(events & EPOLLIN)
                {}
                if(events & EPOLLOUT)
                {}

                if(fd == _listen_ptr->GetSockfd())
                {
                    AddConnection(fd, nullptr, nullptr, nullptr);
                }
                else
                {

                }
            }
        }
    }

    void Run()
    {
        while(1)
        {
            Dispatcher(1000);
        }
    }

private:
    std::shared_ptr<Sock> _listen_ptr;
    std::shared_ptr<Epoller> _epoll_ptr;
    uint16_t _port;
    std::unordered_map<int, std::shared_ptr<Connection>> _connections;
};