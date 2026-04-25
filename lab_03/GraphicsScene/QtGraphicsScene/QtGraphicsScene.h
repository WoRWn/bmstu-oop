#pragma once

#include <QGraphicsScene>
#include <memory>

#include "BaseGraphicsScene.h"

class QtGraphicsScene final : public BaseGraphicsScene
{
private:
    std::shared_ptr<QGraphicsScene> nativeScene_;
    size_t sceneWidth_;
    size_t sceneHeight_;

public:
    explicit QtGraphicsScene(size_t width, size_t height);
    ~QtGraphicsScene() noexcept override = default;

    void clear() override;
    size_t width() const noexcept override;
    size_t height() const noexcept override;

    std::shared_ptr<QGraphicsScene> getNativeScene() const noexcept { return nativeScene_; }
};