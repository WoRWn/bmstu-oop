#pragma once

#include "Matrix.h"
#include "Vec3.h"
#include "MatrixExceptions.h"

#include "MovingParams.h"
#include "RotationParams.h"
#include "ScalingParams.h"

template <ConvertibleTo<double> T>
Matrix<T>::Matrix(size_type rows, size_type cols) : rows_(rows), cols_(cols), matrix_(rows, row_type(cols)) 
{
    if (rows == 0 || cols == 0)
        throw MatrixInvalidDimensionsException(__FILE__, typeid(*this).name(), __func__, __LINE__);
}

template <ConvertibleTo<double> T>
Matrix<T>::Matrix(size_type rows, size_type cols, const T &filler) : rows_(rows), cols_(cols), matrix_(rows, row_type(cols, filler)) 
{
    if (rows == 0 || cols == 0)
        throw MatrixInvalidDimensionsException(__FILE__, typeid(*this).name(), __func__, __LINE__);
}

template <ConvertibleTo<double> T>
Matrix<T>::Matrix(std::initializer_list<std::initializer_list<T>> list) 
{
    rows_ = list.size();
    if (rows_ == 0) { cols_ = 0; return; }
    
    cols_ = list.begin()->size();
    matrix_.resize(rows_);

    size_type i = 0;
    for (const auto& rowList : list) 
    {
        if (rowList.size() != cols_)
            throw MatrixDimensionMismatchException(__FILE__, typeid(*this).name(), __func__, __LINE__);
        matrix_[i] = row_type(rowList);
        ++i;
    }
}

template <ConvertibleTo<double> T>
Matrix<T>& Matrix<T>::operator=(std::initializer_list<std::initializer_list<T>> list) 
{
    *this = Matrix<T>(list);
    return *this;
}

template <ConvertibleTo<double> T>
typename Matrix<T>::row_type& Matrix<T>::operator[](size_type row) 
{
    if (row >= rows_)
        throw MatrixIndexOutOfRangeException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    return matrix_[row];
}

template <ConvertibleTo<double> T>
const typename Matrix<T>::row_type& Matrix<T>::operator[](size_type row) const 
{
    if (row >= rows_)
        throw MatrixIndexOutOfRangeException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    return matrix_[row];
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::operator+(const Matrix<T> &other) const 
{
    if (rows_ != other.rows_ || cols_ != other.cols_)
        throw MatrixDimensionMismatchException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    Matrix<T> result(rows_, cols_);
    for (size_type i = 0; i < rows_; ++i)
        for (size_type j = 0; j < cols_; ++j)
            result.matrix_[i][j] = matrix_[i][j] + other.matrix_[i][j];
    return result;
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::operator-(const Matrix<T> &other) const 
{
    if (rows_ != other.rows_ || cols_ != other.cols_)
        throw MatrixDimensionMismatchException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    Matrix<T> result(rows_, cols_);
    for (size_type i = 0; i < rows_; ++i)
        for (size_type j = 0; j < cols_; ++j)
            result.matrix_[i][j] = matrix_[i][j] - other.matrix_[i][j];
    return result;
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::operator*(const Matrix<T> &other) const 
{
    if (cols_ != other.rows_)
        throw MatrixIncompatibleMultiplicationException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    Matrix<T> result(rows_, other.cols_, T{});
    for (size_type i = 0; i < rows_; ++i) 
    {
        for (size_type j = 0; j < other.cols_; ++j) 
        {
            T sum = T{};
            for (size_type k = 0; k < cols_; ++k) 
                sum += matrix_[i][k] * other.matrix_[k][j];
            result.matrix_[i][j] = sum;
        }
    }
    return result;
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::operator*(T scalar) const 
{
    Matrix<T> result(rows_, cols_);
    for (size_type i = 0; i < rows_; ++i)
        for (size_type j = 0; j < cols_; ++j)
            result.matrix_[i][j] = matrix_[i][j] * scalar;
    return result;
}

template <ConvertibleTo<double> T>
Vec3<T> Matrix<T>::operator*(const Vec3<T> &vector) const 
{
    if (cols_ != 3 || rows_ != 3)
        throw MatrixVec3IncompatibleException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    
    T x = T{}, y = T{}, z = T{};
    x += matrix_[0][0] * vector.getDx() + matrix_[0][1] * vector.getDy() + matrix_[0][2] * vector.getDz();
    y += matrix_[1][0] * vector.getDx() + matrix_[1][1] * vector.getDy() + matrix_[1][2] * vector.getDz();
    z += matrix_[2][0] * vector.getDx() + matrix_[2][1] * vector.getDy() + matrix_[2][2] * vector.getDz();
    return Vec3<T>(x, y, z);
}

template <ConvertibleTo<double> T>
Matrix<T>& Matrix<T>::operator+=(const Matrix<T> &other) { *this = *this + other; return *this; }

template <ConvertibleTo<double> T>
Matrix<T>& Matrix<T>::operator-=(const Matrix<T> &other) { *this = *this - other; return *this; }

template <ConvertibleTo<double> T>
Matrix<T>& Matrix<T>::operator*=(const Matrix<T> &other) { *this = *this * other; return *this; }

template <ConvertibleTo<double> T>
Matrix<T>& Matrix<T>::operator*=(T scalar) 
{
    for (size_type i = 0; i < rows_; ++i)
        for (size_type j = 0; j < cols_; ++j)
            matrix_[i][j] *= scalar;
    return *this;
}

template <ConvertibleTo<double> T>
Vertex Matrix<T>::operator*(const Vertex &vertex) const 
{
    if (cols_ != 4 || rows_ != 4)
        throw MatrixVec3IncompatibleException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    
    T vx = static_cast<T>(vertex.getX());
    T vy = static_cast<T>(vertex.getY());
    T vz = static_cast<T>(vertex.getZ());
    T vw = static_cast<T>(vertex.getW());

    T x = matrix_[0][0] * vx + matrix_[0][1] * vy + matrix_[0][2] * vz + matrix_[0][3] * vw;
    T y = matrix_[1][0] * vx + matrix_[1][1] * vy + matrix_[1][2] * vz + matrix_[1][3] * vw;
    T z = matrix_[2][0] * vx + matrix_[2][1] * vy + matrix_[2][2] * vz + matrix_[2][3] * vw;
    T w = matrix_[3][0] * vx + matrix_[3][1] * vy + matrix_[3][2] * vz + matrix_[3][3] * vw;

    return Vertex(static_cast<double>(x), static_cast<double>(y), static_cast<double>(z), static_cast<double>(w));
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::identity(size_type size) 
{
    Matrix<T> mat(size, size, T{});
    for (size_type i = 0; i < size; ++i)
        mat.matrix_[i][i] = T{1};
    return mat;
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::zeros(size_type rows, size_type cols) 
{
    return Matrix<T>(rows, cols, T{});
}

template<ConvertibleTo<double> T>
Matrix<T> Matrix<T>::movingTransformation(const MovingParams &params) noexcept
{
    Matrix<T> mtx = Matrix<T>::identity(4);
    mtx.matrix_[0][3] = static_cast<T>(params.getDx());
    mtx.matrix_[1][3] = static_cast<T>(params.getDy());
    mtx.matrix_[2][3] = static_cast<T>(params.getDz());
    return mtx;
}

template<ConvertibleTo<double> T>
Matrix<T> Matrix<T>::scalingTransformation(const ScalingParams &params) noexcept
{
    Matrix<T> mtx = Matrix<T>::identity(4);
    T kx = static_cast<T>(params.getKx());
    T ky = static_cast<T>(params.getKy());
    T kz = static_cast<T>(params.getKz());
    
    mtx.matrix_[0][0] = kx;
    mtx.matrix_[1][1] = ky;
    mtx.matrix_[2][2] = kz;
    
    T cx = static_cast<T>(params.getCenterX());
    T cy = static_cast<T>(params.getCenterY());
    T cz = static_cast<T>(params.getCenterZ());
    
    mtx.matrix_[0][3] = cx * (T{1} - kx);
    mtx.matrix_[1][3] = cy * (T{1} - ky);
    mtx.matrix_[2][3] = cz * (T{1} - kz);
    
    return mtx;
}

template<ConvertibleTo<double> T>
Matrix<T> Matrix<T>::rotationTransformation(const RotationParams &params) noexcept
{
    T ax = static_cast<T>(params.getAlphaRad());
    T ay = static_cast<T>(params.getBetaRad());
    T az = static_cast<T>(params.getGammaRad());
    
    T cx = std::cos(ax), sx = std::sin(ax);
    T cy = std::cos(ay), sy = std::sin(ay);
    T cz = std::cos(az), sz = std::sin(az);

    Matrix<T> rx = Matrix<T>::identity(4);
    rx.matrix_[1][1] = cx; rx.matrix_[1][2] = -sx;
    rx.matrix_[2][1] = sx; rx.matrix_[2][2] = cx;

    Matrix<T> ry = Matrix<T>::identity(4);
    ry.matrix_[0][0] = cy; ry.matrix_[0][2] = sy;
    ry.matrix_[2][0] = -sy; ry.matrix_[2][2] = cy;

    Matrix<T> rz = Matrix<T>::identity(4);
    rz.matrix_[0][0] = cz; rz.matrix_[0][1] = -sz;
    rz.matrix_[1][0] = sz; rz.matrix_[1][1] = cz;

    T centerX = static_cast<T>(params.getCenterX());
    T centerY = static_cast<T>(params.getCenterY());
    T centerZ = static_cast<T>(params.getCenterZ());

    MovingParams toOriginParams(-centerX, -centerY, -centerZ);
    MovingParams backParams(centerX, centerY, centerZ);
    
    return movingTransformation(backParams) * rz * ry * rx * movingTransformation(toOriginParams);
}

template <ConvertibleTo<double> T>
Matrix<T> Matrix<T>::transpose() const 
{
    Matrix<T> result(cols_, rows_);
    for (size_type i = 0; i < rows_; ++i)
        for (size_type j = 0; j < cols_; ++j)
            result.matrix_[j][i] = matrix_[i][j];
    return result;
}

template<ConvertibleTo<double> T>
Matrix<T> operator*(T scalar, const Matrix<T>& matrix) 
{
    return matrix * scalar;
}