#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseMatrixException : public BaseException
{
public:
    BaseMatrixException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class MatrixDimensionMismatchException final : public BaseMatrixException
{
public:
    MatrixDimensionMismatchException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseMatrixException(file_name, class_name, method_name, line, "Matrix dimensions do not match for operation!") {}
};

class MatrixInvalidDimensionsException final : public BaseMatrixException
{
public:
    MatrixInvalidDimensionsException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseMatrixException(file_name, class_name, method_name, line, "Matrix dimensions must be positive!") {}
};

class MatrixIncompatibleMultiplicationException final : public BaseMatrixException
{
public:
    MatrixIncompatibleMultiplicationException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseMatrixException(file_name, class_name, method_name, line, "Matrix columns count must equal other rows count for multiplication!") {}
};

class MatrixIndexOutOfRangeException final : public BaseMatrixException
{
public:
    MatrixIndexOutOfRangeException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseMatrixException(file_name, class_name, method_name, line, "Matrix index out of range!") {}
};

class MatrixVec3IncompatibleException final : public BaseMatrixException
{
public:
    MatrixVec3IncompatibleException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseMatrixException(file_name, class_name, method_name, line, "Matrix must be 3x3 to multiply with Vec3!") {}
};