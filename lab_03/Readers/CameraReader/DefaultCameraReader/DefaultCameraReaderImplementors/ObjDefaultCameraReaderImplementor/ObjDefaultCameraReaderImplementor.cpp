#include "ObjDefaultCameraReaderImplementor.h"
#include "CameraExceptions.h"


ObjDefaultCameraReaderImplementor::ObjDefaultCameraReaderImplementor(const std::string &filename)
    : DefaultCameraReaderImplementor(filename) {}

static void skipObjComment(std::ifstream &file)
{
    char c;
    file.get(c);
    while (c != '\n' && !file.eof())
        file.get(c);
}

template<typename T>
static bool readObjToken(std::ifstream &file, T &value)
{
    file >> std::ws;
    if (file.peek() == '#')
    {
        skipObjComment(file);
        file >> std::ws;
    }
    return static_cast<bool>(file >> value);
}

Vertex ObjDefaultCameraReaderImplementor::readViewPosition()
{
    file_.clear();
    file_.seekg(0);
    double x = 0.0, y = 0.0, z = 0.0;

    if (!readObjToken(file_, x) || !readObjToken(file_, y) || !readObjToken(file_, z))
        throw DefaultCameraInvalidPositionException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return Vertex(x, y, z);
}

Vec3<double> ObjDefaultCameraReaderImplementor::readForwardAxis()
{
    file_.clear();
    file_.seekg(0);
    double x = 0.0, y = 0.0, z = 0.0;

    if (!readObjToken(file_, x) || !readObjToken(file_, y) || !readObjToken(file_, z))
        throw DefaultCameraInvalidAxisException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return Vec3<double>(x, y, z);
}

Vec3<double> ObjDefaultCameraReaderImplementor::readUpAxis()
{
    file_.clear();
    file_.seekg(0);
    double x = 0.0, y = 0.0, z = 0.0;

    if (!readObjToken(file_, x) || !readObjToken(file_, y) || !readObjToken(file_, z))
        throw DefaultCameraInvalidAxisException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return Vec3<double>(x, y, z);
}

double ObjDefaultCameraReaderImplementor::readFieldOfView()
{
    file_.clear();
    file_.seekg(0);
    double fov = 0.0;

    if (!readObjToken(file_, fov))
        throw DefaultCameraInvalidFOVException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return fov;
}

double ObjDefaultCameraReaderImplementor::readNearPlane()
{
    file_.clear();
    file_.seekg(0);
    double nearZ = 0.0;

    if (!readObjToken(file_, nearZ))
        throw DefaultCameraInvalidPlaneException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return nearZ;
}

double ObjDefaultCameraReaderImplementor::readFarPlane()
{
    file_.clear();
    file_.seekg(0);
    double farZ = 0.0;

    if (!readObjToken(file_, farZ))
        throw DefaultCameraInvalidPlaneException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    return farZ;
}