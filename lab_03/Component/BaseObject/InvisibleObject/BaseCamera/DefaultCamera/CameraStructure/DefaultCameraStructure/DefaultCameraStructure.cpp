#include "DefaultCameraStructure.h"
#include "Matrix.h"

DefaultCameraStructure::DefaultCameraStructure(const DefaultCameraStructure &other)
    : BaseCameraStructure(other) {}

DefaultCameraStructure::DefaultCameraStructure(DefaultCameraStructure &&other)
    : BaseCameraStructure(std::move(other)) {}

DefaultCameraStructure &DefaultCameraStructure::operator=(const DefaultCameraStructure &other)
{
    if (this != &other)
    {
        BaseCameraStructure::operator=(other);
    }
    return *this;
}

DefaultCameraStructure &DefaultCameraStructure::operator=(DefaultCameraStructure &&other)
{
    if (this != &other)
    {
        BaseCameraStructure::operator=(std::move(other));
    }
    return *this;
}

void DefaultCameraStructure::transform(const TransformData &transformData)
{
    const Matrix<double> &matrix = transformData.getMatrix();
    viewPosition_ = matrix * viewPosition_;

    Vertex forwardH(forwardAxis_.getDx(), forwardAxis_.getDy(), forwardAxis_.getDz(), 0.0);
    Vertex upH(upAxis_.getDx(), upAxis_.getDy(), upAxis_.getDz(), 0.0);
    forwardH = matrix * forwardH;
    upH = matrix * upH;
    forwardAxis_.setDx(forwardH.getX());
    forwardAxis_.setDy(forwardH.getY());
    forwardAxis_.setDz(forwardH.getZ());
    upAxis_.setDx(upH.getX());
    upAxis_.setDy(upH.getY());
    upAxis_.setDz(upH.getZ());
}

const Matrix<double> DefaultCameraStructure::getLookMatrix() const noexcept
{
    double px = viewPosition_.getX();
    double py = viewPosition_.getY();
    double pz = viewPosition_.getZ();

    double fx = forwardAxis_.getDx(), fy = forwardAxis_.getDy(), fz = forwardAxis_.getDz();
    double ux = upAxis_.getDx(),      uy = upAxis_.getDy(),      uz = upAxis_.getDz();

    double fLen = std::sqrt(fx * fx + fy * fy + fz * fz);
    if (fLen > 1e-8) { fx /= fLen; fy /= fLen; fz /= fLen; }

    double rx = fy * uz - fz * uy;
    double ry = fz * ux - fx * uz;
    double rz = fx * uy - fy * ux;
    double rLen = std::sqrt(rx * rx + ry * ry + rz * rz);
    if (rLen > 1e-8) { rx /= rLen; ry /= rLen; rz /= rLen; }

    ux = ry * fz - rz * fy;
    uy = rz * fx - rx * fz;
    uz = rx * fy - ry * fx;

    Matrix<double> view(4, 4, 0.0);
    view[0][0] = rx;  view[0][1] = ry;  view[0][2] = rz;  view[0][3] = -(rx * px + ry * py + rz * pz);
    view[1][0] = ux;  view[1][1] = uy;  view[1][2] = uz;  view[1][3] = -(ux * px + uy * py + uz * pz);
    view[2][0] = -fx; view[2][1] = -fy; view[2][2] = -fz; view[2][3] =  (fx * px + fy * py + fz * pz);
    view[3][0] = 0.0; view[3][1] = 0.0; view[3][2] = 0.0; view[3][3] = 1.0;

    return view;
}

const Matrix<double> DefaultCameraStructure::getProjectionMatrix(double aspectRatio) const noexcept
{
    Matrix<double> proj(4, 4, 0.0);
    
    constexpr double PI = 3.14159265358979323846;
    const double fovRad = fieldOfView_ * PI / 180.0;
    const double f = 1.0 / std::tan(fovRad * 0.5);

    proj[0][0] = f / aspectRatio;
    proj[1][1] = f;
    proj[2][2] = (farPlane_ + nearPlane_) / (nearPlane_ - farPlane_);
    proj[2][3] = (2.0 * farPlane_ * nearPlane_) / (nearPlane_ - farPlane_);
    proj[3][2] = -1.0;

    return proj;
}

std::shared_ptr<BaseCameraStructure> DefaultCameraStructure::clone() const
{
    return std::make_shared<DefaultCameraStructure>(*this);
}
