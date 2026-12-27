#pragma once

#include <string>
#include "BaseException.h"

using str = std::string;

class BaseCameraManagerException : public BaseException
{
public:
    BaseCameraManagerException(
        str file_name,
        str class_name,
        str method_name,
        int line,
        str message
    ) : BaseException(file_name, class_name, method_name, line, message) {}
};

class CameraManagerException final : public BaseCameraManagerException
{
public:
    CameraManagerException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseCameraManagerException(file_name, class_name, method_name, line, "Camera manager is not available!") {}
};

class CameraManagerInvalidIdException final : public BaseCameraManagerException
{
public:
    CameraManagerInvalidIdException(
        str file_name,
        str class_name,
        str method_name,
        int line
    ) : BaseCameraManagerException(file_name, class_name, method_name, line,"Invalid camera id!") {}
};