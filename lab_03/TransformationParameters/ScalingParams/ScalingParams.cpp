#include "ScalingParams.h"

ScalingParams::ScalingParams(double cx, double cy, double cz, double kx, double ky, double kz) noexcept :
    center_(cx, cy, cz),
    kx_(kx),
    ky_(ky),
    kz_(kz) {}

ScalingParams::ScalingParams(const Vertex &center, double kx, double ky, double kz) noexcept :
    center_(center),
    kx_(kx),
    ky_(ky),
    kz_(kz) {}

double ScalingParams::getKx() const noexcept
{
    return kx_;
}

double ScalingParams::getKy() const noexcept
{
    return ky_;
}

double ScalingParams::getKz() const noexcept
{
    return kz_;
}

double ScalingParams::getCenterX() const noexcept
{
    return center_.getX();
}

double ScalingParams::getCenterY() const noexcept
{
    return center_.getY();
}

double ScalingParams::getCenterZ() const noexcept
{
    return center_.getZ();
}