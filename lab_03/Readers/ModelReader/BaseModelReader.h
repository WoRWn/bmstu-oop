#pragma once

#include "BaseReader.h"

class BaseModelReader : public BaseReader
{
public:
    BaseModelReader() = default;

    virtual ~BaseModelReader() = 0;
};