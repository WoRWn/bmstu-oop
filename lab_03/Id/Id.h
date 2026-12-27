#pragma once

#include <cstddef>

enum class ComponentType : size_t
{
    MODEL,
    CAMERA
};

enum class FileFormatType : size_t
{
    TXT,
    CSV,
    OBJ
};

enum class ManagerId : size_t
{
    LOAD,
    CAMERA,
    DRAW,
    TRANSFORM,
    SCENE,
    HISTORY
};

enum class StructureType : size_t
{
    MATRIX,
    LIST,
    CAMERA
};

enum class CarcassModelBuildPartType : size_t
{
    VERTICES,
    EDGES,
    CENTER
};

enum class DefaultCameraBuildPartType : size_t
{
    VIEW_POSITION,
    FORWARD_AXIS,
    UP_AXIS,
    NEAR_PLANE,
    FAR_PLANE,
    FIELD_OF_VIEW,
    ASPECT
};
