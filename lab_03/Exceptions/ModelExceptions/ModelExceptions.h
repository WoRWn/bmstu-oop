#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseCarcassModelReaderException : public BaseException
{
public:
    BaseCarcassModelReaderException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class CarcassModelInvalidStructureException final : public BaseCarcassModelReaderException
{
public:
    CarcassModelInvalidStructureException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseCarcassModelReaderException(file_name, class_name, method_name, line, "Invalid file structure! Vertices or edges count is missing!") {}
};

class CarcassModelInvalidVerticesCountException final : public BaseCarcassModelReaderException
{
public:
    CarcassModelInvalidVerticesCountException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseCarcassModelReaderException(file_name, class_name, method_name, line, "Invalid vertices count! It must be greater than zero!") {}
};

class CarcassModelInvalidVertexException final : public BaseCarcassModelReaderException
{
public:
    CarcassModelInvalidVertexException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseCarcassModelReaderException(file_name, class_name, method_name, line, "Invalid vertex data! Failed to read X, Y, Z coordinates!") {}
};

class CarcassModelInvalidEdgeException final : public BaseCarcassModelReaderException
{
public:
    CarcassModelInvalidEdgeException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseCarcassModelReaderException(file_name, class_name, method_name, line, "Invalid edge data! Failed to read vertex indices!") {}
};