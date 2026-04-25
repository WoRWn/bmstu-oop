#include "BaseBuilder.h"

std::shared_ptr<Component> BaseBuilder::getComponent()
{
    if (!component_)
        component_ = buildComponent();
    return component_;
}
