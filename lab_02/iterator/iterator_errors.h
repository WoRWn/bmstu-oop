#ifndef ITERATOR_ERRORS_H
#define ITERATOR_ERRORS_H

#include "base_error.h"
#include <string>

using str = std::string; 

class ExpiredDataError : public BaseError
{
public:
    ExpiredDataError(
        str file_name, 
        str class_name, 
        str method_name, 
        int line
    ) : BaseError(file_name, class_name, method_name, line, "Pointer to expired memory!")
    {}
};

class IncompatibleIteratorsError : public BaseError
{
public:
    IncompatibleIteratorsError(
        str file_name, 
        str class_name, 
        str method_name, 
        int line
    ) : BaseError(file_name, class_name, method_name, line, "Incompatible iterators!")
    {}
};

#endif
