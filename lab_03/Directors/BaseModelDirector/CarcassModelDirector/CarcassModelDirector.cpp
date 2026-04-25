#include "CarcassModelDirector.h"

#include "BaseModelBuilder.h"

CarcassModelDirector::CarcassModelDirector(const std::shared_ptr<BaseReader> &reader, StructureType structureType)
    : BaseModelDirector()
{
    builder_ = createBuilder(reader, ComponentType::MODEL, structureType);
}

std::shared_ptr<Component> CarcassModelDirector::create() const
{
    auto modelBuilder = std::static_pointer_cast<BaseModelBuilder>(builder_);

    if (!modelBuilder)
        return nullptr;

    modelBuilder->buildVertices();
    modelBuilder->buildEdges();
    modelBuilder->buildCenter();

    return modelBuilder->getComponent();
}