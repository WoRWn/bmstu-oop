#include "QtDrawFactory.h"
#include "QtGraphicsScene.h"
#include "QtPainter.h"
#include "GraphicsSceneExceptions.h"

std::shared_ptr<BaseGraphicsScene> QtDrawFactory::createScene(size_t width, size_t height)
{
    return std::make_shared<QtGraphicsScene>(width, height);
}

std::shared_ptr<BasePainter> QtDrawFactory::createPainter(std::shared_ptr<BaseGraphicsScene> scene)
{
    auto qtScene = std::static_pointer_cast<QtGraphicsScene>(scene);
    if (!qtScene)
        throw GraphicsSceneCastFailedException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    return std::make_shared<QtPainter>(qtScene->getNativeScene());
}