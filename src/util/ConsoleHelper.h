#pragma once

#include <iostream>
#include <limits>

inline void waitForEnter()
{
    if (std::cin.rdbuf()->in_avail() > 0)
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.get();
}
