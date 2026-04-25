#pragma once

#include "BaseReader.h"

class BaseCameraReader : public BaseReader
{
public:
    BaseCameraReader() = default;

    virtual ~BaseCameraReader() = 0;
};