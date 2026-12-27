#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseManagerContainerException : public BaseException
{
public:
    BaseManagerContainerException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class ManagerNotFoundException final : public BaseManagerContainerException
{
public:
    explicit ManagerNotFoundException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseManagerContainerException(file_name, class_name, method_name, line,"Manager not found!") {}
};


class ManagerCastFailedException final : public BaseManagerContainerException
{
public:
    ManagerCastFailedException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseManagerContainerException(file_name, class_name, method_name, line, "Failed to cast manager!") {}
};

class InvalidManagerException final : public BaseManagerContainerException
{
public:
    InvalidManagerException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseManagerContainerException(file_name, class_name, method_name, line,"Cannot register nullptr as a manager!") {}
};