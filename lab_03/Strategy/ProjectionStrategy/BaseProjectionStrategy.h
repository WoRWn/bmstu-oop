#pragma once

#include "BaseModelStructure.h"
#include "BaseCameraStructure.h"

class BaseProjectionStrategy {
public:
    BaseProjectionStrategy() = default;
    virtual ~BaseProjectionStrategy() = default;

    virtual void prepare(std::vector<Vertex>& projectedVertexes,
        std::shared_ptr<BaseModelStructure>,
        std::shared_ptr<BaseCameraStructure>,
        double aspectRatio) = 0;
};
