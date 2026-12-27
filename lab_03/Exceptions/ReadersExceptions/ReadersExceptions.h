#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseReaderException : public BaseException
{
public:
    BaseReaderException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class ReaderInvalidFileFormatException final : public BaseReaderException
{
public:
    ReaderInvalidFileFormatException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseReaderException(file_name, class_name, method_name, line, "Invalid file format!") {}
};
