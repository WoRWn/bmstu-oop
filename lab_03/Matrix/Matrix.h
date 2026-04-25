#pragma once

#include <initializer_list>
#include <cstddef>
#include <vector>
#include "Concepts.h"
#include "Vertex.h"

class MovingParams;
class RotationParams;
class ScalingParams;

template <ConvertibleTo<double> T>
class Vec3;

template <ConvertibleTo<double> T>
class Matrix
{
public:
    using value_type = T;
    using size_type = size_t;
    using reference = T&;
    using const_reference = const T&;
    using row_type = std::vector<T>;
    using matrix_type = std::vector<row_type>;

private:
    size_type rows_;
    size_type cols_;
    matrix_type matrix_;

public:
    Matrix() = default;
    Matrix(size_type rows, size_type cols);
    Matrix(size_type rows, size_type cols, const T &filler);
    Matrix(std::initializer_list<std::initializer_list<T>> list);

    Matrix(const Matrix<T> &other) = default;
    Matrix(Matrix<T> &&other) noexcept = default;
    Matrix<T>& operator=(const Matrix<T> &other) = default;
    Matrix<T>& operator=(Matrix<T> &&other) noexcept = default;

    ~Matrix() noexcept = default;

    size_type getRowsCount() const noexcept { return rows_; }
    size_type getColsCount() const noexcept { return cols_; }
    bool isSquare() const noexcept { return rows_ == cols_; }

    Matrix<T>& operator=(std::initializer_list<std::initializer_list<T>> ilist);

    Matrix<T> operator+(const Matrix<T> &other) const;
    Matrix<T> operator-(const Matrix<T> &other) const;
    Matrix<T> operator*(const Matrix<T> &other) const;
    Matrix<T> operator*(T scalar) const;

    Vec3<T> operator*(const Vec3<T> &vector) const;

    Matrix<T>& operator+=(const Matrix<T> &other);
    Matrix<T>& operator-=(const Matrix<T> &other);
    Matrix<T>& operator*=(const Matrix<T> &other);
    Matrix<T>& operator*=(T scalar);

    Vertex operator*(const Vertex &vertex) const;

    row_type& operator[](size_type row);
    const row_type& operator[](size_type row) const;

    static Matrix<T> identity(size_type size);
    static Matrix<T> zeros(size_type rows, size_type cols);

    static Matrix<T> movingTransformation(const MovingParams &params) noexcept;
    static Matrix<T> rotationTransformation(const RotationParams &params) noexcept;
    static Matrix<T> scalingTransformation(const ScalingParams &params) noexcept;

    Matrix<T> transpose() const;
};

template<ConvertibleTo<double> T>
Matrix<T> operator*(T scalar, const Matrix<T>& matrix);

#include "Matrix.hpp"