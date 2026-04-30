#pragma once 

#include <cstddef>


#define MIN_FLOOR 1
#define MAX_FLOOR 10

enum class Direction : int
{
    DOWN = -1,
    STAYING = 0,
    UP = 1
};