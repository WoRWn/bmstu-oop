#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseVectorException : public BaseException
{
public:
    BaseVectorException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class ZeroVectorNormalizationException final : public BaseVectorException
{
public:
    ZeroVectorNormalizationException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseVectorException(file_name, class_name, method_name, line, "Zero vector cannot be normalized!") {}
};

class VectorZeroDivisionException final : public BaseVectorException
{
public:
    VectorZeroDivisionException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseVectorException(file_name, class_name, method_name, line, "Vector cannot be divided by zero!") {}
};