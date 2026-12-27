#pragma once

#include <memory>

#include "BaseBuilder.h"
#include "CarcassModelReader.h"

class BaseModelBuilder : public BaseBuilder
{
protected:
    std::shared_ptr<CarcassModelReader> reader_;
public:
    BaseModelBuilder() = delete;
    explicit BaseModelBuilder(const std::shared_ptr<CarcassModelReader> &reader);
    virtual ~BaseModelBuilder() = default;

    virtual bool buildVertices() = 0;
    virtual bool buildEdges() = 0;
    virtual bool buildCenter() = 0;
};