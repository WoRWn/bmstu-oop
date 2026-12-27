#pragma once

#include <string>

#include "Id.h"

struct LoadRequest
{
    std::string filename;
    ComponentType componentType;
    StructureType structureType;
};