#pragma once

#include <cmath>

#include "Vertex.h"

class RotationParams final
{
private:
    Vertex center_;
    double alpha_, beta_, gamma_;

    static constexpr double DEG_TO_RAD = M_PI / 180.0;
public:
    RotationParams() noexcept = default;
    RotationParams(double cx, double cy, double cz, double alpha, double beta, double gamma) noexcept;
    RotationParams(const Vertex &center, double alpha, double beta, double gamma) noexcept;

    ~RotationParams() noexcept = default;

    double getAlpha() const noexcept;
    double getBeta() const noexcept;
    double getGamma() const noexcept;
    double getAlphaRad() const noexcept;
    double getBetaRad() const noexcept;
    double getGammaRad() const noexcept;
    double getCenterX() const noexcept;
    double getCenterY() const noexcept;
    double getCenterZ() const noexcept;
};