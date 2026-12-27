#pragma once

#include "Memento.h"

class CompositeMemento : public BaseMemento
{
    friend class Composite;
public:
    CompositeMemento() = default;
    ~CompositeMemento() = default;
};
