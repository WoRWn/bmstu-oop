#include "TxtDefaultCameraReaderImplementor.h"
#include "CameraExceptions.h"

TxtDefaultCameraReaderImplementor::TxtDefaultCameraReaderImplementor(const std::string &filename)
    : DefaultCameraReaderImplementor(filename) {}

Vertex TxtDefaultCameraReaderImplementor::readViewPosition()
{
    file_.clear();
    file_.seekg(0);
    double x = 0.0, y = 0.0, z = 0.0;

    if (!(file_ >> x >> y >> z))
        throw DefaultCameraInvalidPositionException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return Vertex(x, y, z);
}

Vec3<double> TxtDefaultCameraReaderImplementor::readForwardAxis()
{
    file_.clear();
    file_.seekg(0);
    double x = 0.0, y = 0.0, z = 0.0;

    if (!(file_ >> x >> y >> z))
        throw DefaultCameraInvalidAxisException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return Vec3<double>(x, y, z);
}

Vec3<double> TxtDefaultCameraReaderImplementor::readUpAxis()
{
    file_.clear();
    file_.seekg(0);
    double x = 0.0, y = 0.0, z = 0.0;

    if (!(file_ >> x >> y >> z))
        throw DefaultCameraInvalidAxisException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return Vec3<double>(x, y, z);
}

double TxtDefaultCameraReaderImplementor::readFieldOfView()
{
    file_.clear();
    file_.seekg(0);
    double fov = 0.0;

    if (!(file_ >> fov))
        throw DefaultCameraInvalidFOVException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return fov;
}

double TxtDefaultCameraReaderImplementor::readNearPlane()
{
    file_.clear();
    file_.seekg(0);
    double nearZ = 0.0;

    if (!(file_ >> nearZ))
        throw DefaultCameraInvalidPlaneException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return nearZ;
}

double TxtDefaultCameraReaderImplementor::readFarPlane()
{
    file_.clear();
    file_.seekg(0);
    double farZ = 0.0;

    if (!(file_ >> farZ))
        throw DefaultCameraInvalidPlaneException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return farZ;
}