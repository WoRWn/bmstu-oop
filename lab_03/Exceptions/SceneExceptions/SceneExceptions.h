#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseSceneException : public BaseException
{
public:
    BaseSceneException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class SceneIdOutOfRangeException final : public BaseSceneException
{
public:
    SceneIdOutOfRangeException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseSceneException(file_name, class_name, method_name, line, "Scene component index out of range!") {}
};

