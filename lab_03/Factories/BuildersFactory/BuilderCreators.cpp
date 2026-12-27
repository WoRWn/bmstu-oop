#include "BuilderCreators.h"

#include "CarcassModelBuilder.h"
#include "DefaultCameraBuilder.h"
#include "ListModelStructure.h"
#include "MatrixModelStructure.h"

std::shared_ptr<BaseBuilder> ListModelBuilderCreator::create(const std::shared_ptr<BaseReader>& reader) const
{
    auto modelReader = std::static_pointer_cast<CarcassModelReader>(reader);

    if (!modelReader)
        return nullptr;

    return std::make_shared<CarcassModelBuilder>(modelReader, std::make_shared<ListModelStructure>());
}

std::shared_ptr<BaseBuilder> MatrixModelBuilderCreator::create(const std::shared_ptr<BaseReader>& reader) const
{
    auto modelReader = std::static_pointer_cast<CarcassModelReader>(reader);

    if (!modelReader)
        return nullptr;

    return std::make_shared<CarcassModelBuilder>(modelReader, std::make_shared<MatrixModelStructure>());
}

std::shared_ptr<BaseBuilder> DefaultCameraBuilderCreator::create(const std::shared_ptr<BaseReader>& reader) const
{
    auto cameraReader = std::static_pointer_cast<DefaultCameraReader>(reader);

    if (!cameraReader)
        return nullptr;

    return std::make_shared<DefaultCameraBuilder>(cameraReader, std::make_shared<DefaultCameraStructure>());
}