#pragma once

#include <memory>
#include "BaseCommand.h"
#include "ManagerFactory.h"
#include "BaseDrawFactory.h"
#include "Id.h"
#include <QGraphicsScene>
#include "BasePainter.h"
#include "BaseGraphicsScene.h"

struct DrawingEnvironment
{
    std::shared_ptr<BaseGraphicsScene> scene;
    std::shared_ptr<BasePainter> painter;
};

class AppFacade
{
private:
    std::shared_ptr<ManagerFactory> managerFactory_;
    std::shared_ptr<BaseDrawFactory> drawFactory_;

    AppFacade();
public:
    static std::shared_ptr<AppFacade> getInstance()
    {
        class Proxy: public AppFacade {};
        static std::shared_ptr<AppFacade> instance = std::make_shared<Proxy>();
        return instance;
    }

    AppFacade(const AppFacade &other) = delete;
    AppFacade &operator=(const AppFacade &other) = delete;

    ~AppFacade() = default;

    void setManagerFactory(std::shared_ptr<ManagerFactory> factory) { managerFactory_ = factory; }
    void setDrawFactory(std::shared_ptr<BaseDrawFactory> factory) { drawFactory_ = factory; }

    void execute(std::shared_ptr<BaseCommand> command);

    template<typename TManager>
    std::shared_ptr<TManager> getManager(ManagerId id)
    {
        return managerFactory_->getManager<TManager>(id);
    }

    std::shared_ptr<BaseManager> getManager(ManagerId id) const;

    DrawingEnvironment createDrawingEnvironment(size_t width, size_t height);
};
