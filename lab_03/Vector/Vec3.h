#pragma once

#include "Vertex.h"
#include "Concepts.h"
#include <cstddef>

template<ConvertibleTo<double> T>
class Vec3 final
{
    using value_type = T;
    using size_type = size_t;

private:
    value_type dx_, dy_, dz_;
public:
    Vec3() noexcept = default;
    Vec3(value_type dx, value_type dy, value_type dz) noexcept;
    explicit Vec3(const Vertex &vertex) noexcept;
    explicit Vec3(value_type value) noexcept;
    Vec3(const Vec3<T> &other) noexcept;
    Vec3(Vec3<T> &&other) noexcept;

    ~Vec3() noexcept = default;

    Vec3<T> &operator=(const Vec3<T> &other) noexcept;
    Vec3<T> &operator=(Vec3<T> &&other) noexcept;

    value_type getDx() const noexcept;
    value_type getDy() const noexcept;
    value_type getDz() const noexcept;

    void setDx(value_type dx) noexcept;
    void setDy(value_type dy) noexcept;
    void setDz(value_type dz) noexcept;

    Vec3<T> sum(const Vec3<T> &other) const noexcept;
    Vec3<T> operator+(const Vec3<T> &other) const noexcept;

    Vec3<T> diff(const Vec3<T> &other) const noexcept;
    Vec3<T> operator-(const Vec3<T> &other) const noexcept;

    Vec3<T> mul(value_type scalar) const noexcept;
    Vec3<T> operator*(value_type scalar) const noexcept;

    Vec3<T> div(value_type scalar) const;
    Vec3<T> operator/(value_type scalar) const;

    value_type scalarProduct(const Vec3<T> &other) const noexcept;
    value_type operator*(const Vec3<T> &other) const noexcept;
    
    Vec3<T> crossProduct(const Vec3<T> &other) const noexcept;
    Vec3<T> operator^(const Vec3<T> &other) const noexcept;

    value_type length() const noexcept;

    Vec3<T> normalize() const;
};

template<ConvertibleTo<double> T>
Vec3<T> operator*(T scalar, const Vec3<T> &vector) noexcept;

#include "Vec3.hpp"