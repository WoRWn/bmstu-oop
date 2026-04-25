#include "AppFacade.h"
#include "DrawManager.h"
#include "QtPainter.h"
#include "QtDrawFactory.h"
#include "DrawFactoryExceptions.h"

AppFacade::AppFacade()
    : managerFactory_(std::make_shared<ManagerFactory>()),
      drawFactory_(std::make_shared<QtDrawFactory>()) {}

void AppFacade::execute(std::shared_ptr<BaseCommand> command)
{
    if (command)
        command->execute();
}

std::shared_ptr<BaseManager> AppFacade::getManager(ManagerId id) const
{
    return managerFactory_->getManager(id);
}

DrawingEnvironment AppFacade::createDrawingEnvironment(size_t width, size_t height)
{
    DrawingEnvironment env;
    if (!drawFactory_)
        throw DrawFactoryNotSetException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    env.scene = drawFactory_->createScene(width, height);
    env.painter = drawFactory_->createPainter(env.scene);
    return env;
}