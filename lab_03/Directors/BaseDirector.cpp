#include "BaseDirector.h"
#include "BuilderCreators.h"

namespace
{
std::shared_ptr<BuilderSolution> createDefaultBuilderSolution()
{
    auto solution = std::make_shared<BuilderSolution>();
    solution->registrateCreator(ComponentType::MODEL, StructureType::LIST, BuilderCreatorMaker::createCreator<ListModelBuilderCreator>);
    solution->registrateCreator(ComponentType::MODEL, StructureType::MATRIX, BuilderCreatorMaker::createCreator<MatrixModelBuilderCreator>);
    solution->registrateCreator(ComponentType::CAMERA, StructureType::CAMERA, BuilderCreatorMaker::createCreator<DefaultCameraBuilderCreator>);
    return solution;
}
}

BaseDirector::BaseDirector(std::shared_ptr<BuilderSolution> builderSolution)
    : builderSolution_(std::move(builderSolution))
{
    if (!builderSolution_)
        builderSolution_ = createDefaultBuilderSolution();
}

std::shared_ptr<BaseBuilder> BaseDirector::createBuilder(const std::shared_ptr<BaseReader>& reader, ComponentType componentType, StructureType structureType) const
{
    if (!builderSolution_)
        return nullptr;

    auto creator = builderSolution_->createCreator(componentType, structureType);

    if (!creator)
        return nullptr;

    return creator->create(reader);
}

