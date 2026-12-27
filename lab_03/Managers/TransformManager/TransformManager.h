#pragma once

#include <cstddef>
#include <memory>

#include "BaseManager.h"
#include "RotationParams.h"
#include "MovingParams.h"
#include "ScalingParams.h"

class TransformManager : public BaseManager
{
private:
    TransformManager() = default;
public:
    static std::shared_ptr<TransformManager> getInstance();
    
    TransformManager(const TransformManager &other) = delete;
    TransformManager &operator=(const TransformManager &other) = delete;

    ~TransformManager() = default;

    void moveComponent(size_t id, const MovingParams &params);
    void rotateComponent(size_t id, const RotationParams &params);
    void scaleComponent(size_t id, const ScalingParams &params);
};