#ifndef SET_ERRORS_H
#define SET_ERRORS_H

#include <string>
#include "base_error.h"

using str = std::string;

class MemoryError : public BaseError
{
public:
    MemoryError(
        str file_name, 
        str class_name, 
        str method_name, 
        int line
    ) : BaseError(file_name, class_name, method_name, line, "Pointer to expired memory!")
    {}
};

class InvalidArrayPointerError : public BaseError
{
public:
    InvalidArrayPointerError(
        str file_name, 
        str class_name, 
        str method_name, 
        int line
    ) : BaseError(file_name, class_name, method_name, line, "Invalid array pointer!")
    {}
};

class InvalidSizeError : public BaseError
{
public:
    InvalidSizeError(
        str file_name, 
        str class_name, 
        str method_name, 
        int line
    ) : BaseError(file_name, class_name, method_name, line, "Invalid array size!")
    {}
};

#endif
