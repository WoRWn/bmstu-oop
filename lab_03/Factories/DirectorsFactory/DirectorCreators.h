#pragma once

#include <memory>

#include "BaseDirector.h"
#include "BaseReader.h"

class BaseDirectorCreator 
{
public:
    virtual ~BaseDirectorCreator() = default;
    virtual std::unique_ptr<BaseDirector> create(
        const std::shared_ptr<BaseReader>& reader,
        StructureType structureType) const = 0;
};

class CarcassDirectorCreator: public BaseDirectorCreator 
{
public:
    std::unique_ptr<BaseDirector> create(
        const std::shared_ptr<BaseReader>& reader,
        StructureType structureType) const override;
};

class CameraDirectorCreator: public BaseDirectorCreator 
{
public:
    std::unique_ptr<BaseDirector> create(
        const std::shared_ptr<BaseReader>& reader,
        StructureType structureType) const override;
};

class DirectorCreatorMaker 
{
public:
    template <typename TCreator>
    static std::unique_ptr<BaseDirectorCreator> createCreator()
    {
        return std::make_unique<TCreator>();
    }
};