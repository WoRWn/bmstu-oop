#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseSceneManagerException : public BaseException
{
public:
    BaseSceneManagerException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class SceneManagerNotAvailableException final : public BaseSceneManagerException
{
public:
    SceneManagerNotAvailableException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseSceneManagerException(
            file_name, class_name, method_name, line,
            "SceneManager is not available!"
        ) {}
};

class ComponentAdditionFailedException final : public BaseSceneManagerException
{
public:
    ComponentAdditionFailedException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseSceneManagerException(
            file_name, class_name, method_name, line,
            "Failed to add component to the scene!"
        ) {}
};