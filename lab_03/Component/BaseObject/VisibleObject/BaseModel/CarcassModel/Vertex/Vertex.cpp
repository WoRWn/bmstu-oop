#include "Vertex.h"
#include "Matrix.h"

#include <math.h>

#define EPS 1E-7

double Vertex::getX() const noexcept
{
    return x_;
}

double Vertex::getY() const noexcept
{
    return y_;
}

double Vertex::getZ() const noexcept
{
    return z_;
}

double Vertex::getW() const noexcept
{
    return w_;
}

void Vertex::setX(double x) noexcept
{
    x_ = x;
}

void Vertex::setY(double y) noexcept
{
    y_ = y;
}

void Vertex::setZ(double z) noexcept
{
    z_ = z;
}

void Vertex::setW(double w) noexcept
{
    w_ = w;
}

void Vertex::set(double x, double y, double z, double w) noexcept
{
    x_ = x;
    y_ = y;
    z_ = z;
    w_ = w;
}

bool Vertex::isEqual(const Vertex &other) const noexcept
{
    return std::fabs(x_ - other.x_) <= EPS && 
        std::fabs(y_ - other.y_) <= EPS && 
        std::fabs(z_ - other.z_) <= EPS && 
        std::fabs(w_ - other.w_) <= EPS;
}

bool Vertex::operator==(const Vertex &other) const noexcept
{
    return isEqual(other);
}

Vertex &Vertex::add(const Vertex &other) noexcept
{
    x_ += other.x_;
    y_ += other.y_;
    z_ += other.z_;
    w_ += other.w_;
    return *this;
}

Vertex &Vertex::operator+=(const Vertex &other) noexcept
{
    return add(other);
}

Vertex Vertex::sum(const Vertex &other) const noexcept
{
    return Vertex(x_ + other.x_, y_ + other.y_, z_ + other.z_, w_ + other.w_);
}

Vertex Vertex::operator+(const Vertex &other) const noexcept
{
    return sum(other);
}

Vertex &Vertex::subtract(const Vertex &other) noexcept
{
    x_ -= other.x_;
    y_ -= other.y_;
    z_ -= other.z_;
    w_ -= other.w_;
    return *this;
}

Vertex &Vertex::operator-=(const Vertex &other) noexcept
{
    return subtract(other);
}

Vertex Vertex::diff(const Vertex &other) const noexcept
{
    return Vertex(x_ - other.x_, y_ - other.y_, z_ - other.z_, w_ - other.w_);
}

Vertex Vertex::operator-(const Vertex &other) const noexcept
{
    return diff(other);
}

template<ConvertibleTo<double> T>
void Vertex::transform(const Matrix<T> &matrix) noexcept
{
    Matrix<double> curPos = { { x_ }, { y_ }, {z_ }, { 1 } };

    Matrix<double> newPos = curPos * matrix;

    x_ = newPos[0][0];
    y_ = newPos[1][0];
    z_ = newPos[2][0];
    w_ = newPos[3][0];
}

double Vertex::calcDistance(const Vertex &other) const noexcept
{
    double dx = other.x_ - x_;
    double dy = other.y_ - y_;
    double dz = other.z_ - z_;
    double dw = other.w_ - w_;
    return std::sqrt(dx * dx + dy * dy + dz * dz + dw * dw);
}