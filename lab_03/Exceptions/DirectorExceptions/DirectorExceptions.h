#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseDirectorException : public BaseException
{
public:
    BaseDirectorException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class DirectorCreationFailedException final : public BaseDirectorException
{
public:
    DirectorCreationFailedException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDirectorException(
            file_name, class_name, method_name, line,
            "Director failed to build the component!"
        ) {}
};

class InvalidStructureTypeException final : public BaseDirectorException
{
public:
    InvalidStructureTypeException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDirectorException(
            file_name, class_name, method_name, line,
            "Invalid structure type requested!"
        ) {}
};