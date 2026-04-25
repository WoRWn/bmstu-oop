#pragma once

#include "Memento.h"

class CarcassModelMemento : public BaseMemento
{
    friend class CarcassModel;
public:
    CarcassModelMemento() = default;
    ~CarcassModelMemento() = default;
};
