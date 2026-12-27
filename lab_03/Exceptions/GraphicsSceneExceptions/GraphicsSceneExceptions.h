#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseGraphicsSceneException : public BaseException
{
public:
    BaseGraphicsSceneException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class GraphicsSceneCastFailedException final : public BaseGraphicsSceneException
{
public:
    GraphicsSceneCastFailedException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseGraphicsSceneException(
            file_name, class_name, method_name, line,
            "Graphics scene casting failed!"
        ) {}
};

