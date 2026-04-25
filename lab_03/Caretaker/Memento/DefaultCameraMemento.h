#pragma once

#include "Memento.h"

class DefaultCameraMemento : public BaseMemento
{
    friend class DefaultCamera;
public:
    DefaultCameraMemento() = default;
    ~DefaultCameraMemento() = default;
};
