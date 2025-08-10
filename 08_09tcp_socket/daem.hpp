#pragma once

#include <iostream>
#include <string>
#include <signal.h>
#include <unistd.h>
#include <cstdlib>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>


const std::string nullfile = "/dev/null";

void Daemon(const std::string& cwd = "")
{
    // 1, 忽悠信号
    signal(SIGCLD, SIG_IGN);
    signal(SIGPIPE, SIG_IGN);
    signal(SIGSTOP, SIG_IGN);

    // 2,  将自己变成独立进程
    if(fork() > 0)
    {
        // parent
        exit(0);
    }
    setsid();

    // 3,更改当前的调用目录
    if(!cwd.empty())
    {
        chdir(cwd.c_str());
    }

    // 4, 将标准输入输出错误重定向到 /dev/null
    int fd = open(nullfile.c_str(), O_RDWR);
    if(fd > 0)
    {
        dup2(fd, 0);
        dup2(fd, 1);
        dup2(fd, 2);
        close(fd);
    }


}