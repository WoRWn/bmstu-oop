#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseManagerCreatorException : public BaseException
{
public:
    BaseManagerCreatorException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class ManagerCreatorNotFoundException final : public BaseManagerCreatorException
{
public:
    ManagerCreatorNotFoundException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseManagerCreatorException(
            file_name, class_name, method_name, line,
            "No manager creator found for type!"
        ) {}
};

class ReaderCreatorNotFoundException final : public BaseManagerCreatorException
{
public:
    ReaderCreatorNotFoundException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseManagerCreatorException(
            file_name, class_name, method_name, line,
            "No reader creator found for source/type!"
        ) {}
};

class DirectorCreatorNotFoundException final : public BaseManagerCreatorException
{
public:
    DirectorCreatorNotFoundException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseManagerCreatorException(
            file_name, class_name, method_name, line,
            "No director creator found for component type!"
        ) {}
};