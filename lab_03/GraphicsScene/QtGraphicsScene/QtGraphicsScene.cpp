#include "QtGraphicsScene.h"

QtGraphicsScene::QtGraphicsScene(size_t width, size_t height)
    : nativeScene_(std::make_shared<QGraphicsScene>()),
      sceneWidth_(width),
      sceneHeight_(height)
{
    nativeScene_->setSceneRect(0, 0, static_cast<qreal>(width), static_cast<qreal>(height));
}

void QtGraphicsScene::clear()
{
    nativeScene_->clear();
}

size_t QtGraphicsScene::width() const noexcept { return sceneWidth_; }
size_t QtGraphicsScene::height() const noexcept { return sceneHeight_; }