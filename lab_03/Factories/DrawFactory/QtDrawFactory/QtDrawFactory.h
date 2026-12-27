#pragma once

#include "BaseDrawFactory.h"

class QtDrawFactory final : public BaseDrawFactory
{
public:
    QtDrawFactory() = default;
    ~QtDrawFactory() noexcept override = default;

    std::shared_ptr<BaseGraphicsScene> createScene(size_t width, size_t height) override;
    std::shared_ptr<BasePainter> createPainter(std::shared_ptr<BaseGraphicsScene> scene) override;
};