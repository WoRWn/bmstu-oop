#pragma once

#include <string>

#include "BaseException.h"

using str = std::string;

class BaseDrawFactoryException : public BaseException
{
public:
    BaseDrawFactoryException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message)
        : BaseException(file_name, class_name, method_name, line, message) {}
};

class DrawFactoryNotSetException final : public BaseDrawFactoryException
{
public:
    DrawFactoryNotSetException(
        str file_name,
        str class_name,
        str method_name,
        int line)
        : BaseDrawFactoryException(
              file_name,
              class_name,
              method_name,
              line,
              "Draw factory is not set or not initialized.") {}
};
