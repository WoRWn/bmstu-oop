#pragma once

#include <cmath>
#include "VectorExceptions.h"

#include "Vec3.h"

template<ConvertibleTo<double> T>
Vec3<T>::Vec3(value_type dx, value_type dy, value_type dz) noexcept
    : dx_(dx), dy_(dy), dz_(dz) {}

template<ConvertibleTo<double> T>
Vec3<T>::Vec3(const Vertex &vertex) noexcept
    : dx_(static_cast<value_type>(vertex.getX())),
      dy_(static_cast<value_type>(vertex.getY())),
      dz_(static_cast<value_type>(vertex.getZ())) {}

template<ConvertibleTo<double> T>
Vec3<T>::Vec3(value_type value) noexcept
    : dx_(value), dy_(value), dz_(value) {}

template<ConvertibleTo<double> T>
Vec3<T>::Vec3(const Vec3<T> &other) noexcept
    : dx_(other.dx_), dy_(other.dy_), dz_(other.dz_) {}

template<ConvertibleTo<double> T>
Vec3<T>::Vec3(Vec3<T> &&other) noexcept
    : dx_(other.dx_), dy_(other.dy_), dz_(other.dz_) {}
    
template<ConvertibleTo<double> T>
Vec3<T> &Vec3<T>::operator=(const Vec3<T> &other) noexcept
{
    if (this != &other)
    {
        dx_ = other.dx_;
        dy_ = other.dy_;
        dz_ = other.dz_;
    }
    return *this;
}

template<ConvertibleTo<double> T>
Vec3<T> &Vec3<T>::operator=(Vec3<T> &&other) noexcept
{
    if (this != &other)
    {
        dx_ = other.dx_;
        dy_ = other.dy_;
        dz_ = other.dz_;
    }
    return *this;
}

template<ConvertibleTo<double> T>
Vec3<T>::value_type Vec3<T>::getDx() const noexcept
{
    return dx_;
}

template<ConvertibleTo<double> T>
Vec3<T>::value_type Vec3<T>::getDy() const noexcept
{
    return dy_;
}

template<ConvertibleTo<double> T>
Vec3<T>::value_type Vec3<T>::getDz() const noexcept
{
    return dz_;
}

template<ConvertibleTo<double> T>
void Vec3<T>::setDx(value_type dx) noexcept
{
    dx_ = dx;
}

template<ConvertibleTo<double> T>
void Vec3<T>::setDy(value_type dy) noexcept
{
    dy_ = dy;
}

template<ConvertibleTo<double> T>
void Vec3<T>::setDz(value_type dz) noexcept
{
    dz_ = dz;
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::sum(const Vec3<T> &other) const noexcept
{
    return Vec3<T>(dx_ + other.dx_, dy_ + other.dy_, dz_ + other.dz_);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::operator+(const Vec3<T> &other) const noexcept
{
    return sum(other);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::diff(const Vec3<T> &other) const noexcept
{
    return Vec3<T>(dx_ - other.dx_, dy_ - other.dy_, dz_ - other.dz_);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::operator-(const Vec3<T> &other) const noexcept
{
    return diff(other);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::mul(value_type scalar) const noexcept
{
    return Vec3<T>(dx_ * scalar, dy_ * scalar, dz_ * scalar);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::operator*(value_type scalar) const noexcept
{
    return mul(scalar);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::div(value_type scalar) const
{
    if (scalar == static_cast<value_type>(0))
        throw VectorZeroDivisionException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    return Vec3<T>(dx_ / scalar, dy_ / scalar, dz_ / scalar);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::operator/(value_type scalar) const
{
    return div(scalar);
}

template<ConvertibleTo<double> T>
Vec3<T>::value_type Vec3<T>::scalarProduct(const Vec3<T> &other) const noexcept
{   
    return dx_ * other.dx_ + dy_ * other.dy_ + dz_ * other.dz_;
}

template<ConvertibleTo<double> T>
Vec3<T>::value_type Vec3<T>::operator*(const Vec3<T> &other) const noexcept
{
    return scalarProduct(other);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::crossProduct(const Vec3<T> &other) const noexcept
{
    return Vec3<T>(
        dy_ * other.dz_ - dz_ * other.dy_,
        dz_ * other.dx_ - dx_ * other.dz_,
        dx_ * other.dy_ - dy_ * other.dx_
    );
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::operator^(const Vec3<T> &other) const noexcept
{
    return crossProduct(other);
}

template<ConvertibleTo<double> T>
typename Vec3<T>::value_type Vec3<T>::length() const noexcept
{
    return std::sqrt(dx_ * dx_ + dy_ * dy_ + dz_ * dz_);
}

template<ConvertibleTo<double> T>
Vec3<T> Vec3<T>::normalize() const 
{
    value_type len = length();
    if (len == static_cast<value_type>(0))
        throw ZeroVectorNormalizationException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    return *this / len;
}

template<ConvertibleTo<double> T>
Vec3<T> operator*(T scalar, const Vec3<T> &vector) noexcept
{
    return vector * scalar;
}