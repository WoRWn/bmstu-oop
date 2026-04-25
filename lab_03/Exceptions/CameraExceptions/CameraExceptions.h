#pragma once

#include <string>
#include "../../Exceptions/BaseException.h"

using str = std::string;

class BaseDefaultCameraReaderException : public BaseException
{
public:
    BaseDefaultCameraReaderException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class DefaultCameraInvalidStructureException final : public BaseDefaultCameraReaderException
{
public:
    DefaultCameraInvalidStructureException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDefaultCameraReaderException(file_name, class_name, method_name, line, 
          "Invalid camera structure! Failed to read expected parameters!") {}
};

class DefaultCameraInvalidPositionException final : public BaseDefaultCameraReaderException
{
public:
    DefaultCameraInvalidPositionException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDefaultCameraReaderException(file_name, class_name, method_name, line, 
          "Invalid view position! Failed to read X, Y, Z coordinates!") {}
};

class DefaultCameraInvalidAxisException final : public BaseDefaultCameraReaderException
{
public:
    DefaultCameraInvalidAxisException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDefaultCameraReaderException(file_name, class_name, method_name, line, 
          "Invalid camera axis! Failed to read direction vector components!") {}
};

class DefaultCameraInvalidFOVException final : public BaseDefaultCameraReaderException
{
public:
    DefaultCameraInvalidFOVException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDefaultCameraReaderException(file_name, class_name, method_name, line, 
          "Invalid field of view! Value must be a valid number!") {}
};

class DefaultCameraInvalidPlaneException final : public BaseDefaultCameraReaderException
{
public:
    DefaultCameraInvalidPlaneException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseDefaultCameraReaderException(file_name, class_name, method_name, line, 
          "Invalid clipping plane! Near/Far values must be valid numbers!") {}
};