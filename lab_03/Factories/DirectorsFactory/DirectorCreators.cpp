#include "DirectorCreators.h"

#include "CarcassModelDirector.h"
#include "DefaultCameraDirector.h"

std::unique_ptr<BaseDirector> CarcassDirectorCreator::create(
    const std::shared_ptr<BaseReader>& reader,
    StructureType componentType) const
{
    return std::make_unique<CarcassModelDirector>(reader, componentType);
}

std::unique_ptr<BaseDirector> CameraDirectorCreator::create(
    const std::shared_ptr<BaseReader>& reader,
    StructureType componentType) const
{
    return std::make_unique<DefaultCameraDirector>(reader, componentType);
}