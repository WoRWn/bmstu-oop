#pragma once

#include "Concepts.h"

template<ConvertibleTo<double> T>
class Matrix;

class Vertex final
{
private:
    double x_, y_, z_, w_;
public:
    Vertex() noexcept = default;
    Vertex(double x, double y, double z, double w) noexcept : x_(x), y_(y), z_(z), w_(w) {}
    Vertex(double x, double y, double z) noexcept : x_(x), y_(y), z_(z), w_(1.0) {}
    Vertex(const Vertex &vertex) = default;
    Vertex(Vertex &&vertex) noexcept = default;

    ~Vertex() noexcept = default;

    Vertex &operator=(const Vertex &other) noexcept = default;
    Vertex &operator=(Vertex &&other) noexcept = default;

    double getX() const noexcept;
    double getY() const noexcept;
    double getZ() const noexcept;
    double getW() const noexcept;

    void setX(double x) noexcept;
    void setY(double y) noexcept;
    void setZ(double z) noexcept;
    void setW(double w) noexcept;
    void set(double x, double y, double z, double w) noexcept;

    bool operator==(const Vertex &other) const noexcept;
    bool isEqual(const Vertex &other) const noexcept;

    Vertex &operator+=(const Vertex &other) noexcept;
    Vertex &add(const Vertex &other) noexcept;

    Vertex operator+(const Vertex &other) const noexcept;
    Vertex sum(const Vertex &other) const noexcept;

    Vertex &operator-=(const Vertex &other) noexcept;
    Vertex &subtract(const Vertex &oteher) noexcept;

    Vertex operator-(const Vertex &other) const noexcept;
    Vertex diff(const Vertex &other) const noexcept;

    template<ConvertibleTo<double> T>
    void transform(const Matrix<T> &matrix) noexcept;

    double calcDistance(const Vertex &other) const noexcept;
};
