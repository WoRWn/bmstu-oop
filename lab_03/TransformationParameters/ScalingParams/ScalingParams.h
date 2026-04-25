#pragma once

#include "Vertex.h"

class ScalingParams final
{
private:
    Vertex center_;
    double kx_, ky_, kz_;
public:
    ScalingParams() noexcept = default;
    ScalingParams(double cx, double cy, double cz, double kx, double ky, double kz) noexcept;
    ScalingParams(const Vertex &center, double kx, double ky, double kz) noexcept;
    ~ScalingParams() noexcept = default;

    double getKx() const noexcept;
    double getKy() const noexcept;
    double getKz() const noexcept;
    double getCenterX() const noexcept;
    double getCenterY() const noexcept;
    double getCenterZ() const noexcept;
};