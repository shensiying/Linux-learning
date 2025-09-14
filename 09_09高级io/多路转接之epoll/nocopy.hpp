#pragma once

class NoCopy
{
public:
    NoCopy(){};
    NoCopy(const NoCopy& x) = delete;
    NoCopy& operator=(const NoCopy& x) = delete;
};