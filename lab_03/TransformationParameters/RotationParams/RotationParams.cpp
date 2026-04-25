#include "RotationParams.h"

RotationParams::RotationParams(double cx, double cy, double cz, double alpha, double beta, double gamma) noexcept : 
    center_(cx, cy, cz),
    alpha_(alpha),
    beta_(beta),
    gamma_(gamma) {}

RotationParams::RotationParams(const Vertex &center, double alpha, double beta, double gamma) noexcept :
    center_(center),
    alpha_(alpha),
    beta_(beta),
    gamma_(gamma) {}


double RotationParams::getAlpha() const noexcept
{
    return alpha_;
}

double RotationParams::getBeta() const noexcept
{
    return beta_;
}

double RotationParams::getGamma() const noexcept
{
    return gamma_;
}

double RotationParams::getAlphaRad() const noexcept
{
    return alpha_ * DEG_TO_RAD;
}

double RotationParams::getBetaRad() const noexcept
{
    return beta_ * DEG_TO_RAD;
}

double RotationParams::getGammaRad() const noexcept
{
    return gamma_ * DEG_TO_RAD;
}

double RotationParams::getCenterX() const noexcept
{
    return center_.getX();
}

double RotationParams::getCenterY() const noexcept
{
    return center_.getY();
}

double RotationParams::getCenterZ() const noexcept
{
    return center_.getZ();
}