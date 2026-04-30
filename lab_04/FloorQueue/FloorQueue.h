#pragma once

#include <vector>
#include <optional>
#include <cstddef>

#include "Settings/Settings.h"

using Floor = int;
using Floors = std::vector<Floor>;

class FloorQueue final
{
    using value_type = Floor;
    using iterator = Floors::iterator;
    using size_type = size_t;

private:
    Floors floors_;

    bool isInDirection(Floor floor, Floor curFloor, Direction direction) const noexcept;
    bool isMorePriority(Floor floorA, Floor floorB, Floor curFloor, Direction direction) const noexcept;

public:
    FloorQueue() noexcept = default;
    FloorQueue(std::initializer_list<Floor> list);
    FloorQueue(const FloorQueue &other) = default;
    FloorQueue(FloorQueue &&other) = default;

    ~FloorQueue() noexcept = default;

    FloorQueue &operator=(const FloorQueue &other) = default;
    FloorQueue &operator=(FloorQueue &&other) = default;

    iterator begin();
    iterator end();

    size_type size() const noexcept;
    bool isEmpty() const noexcept;

    void clear() noexcept;
    bool contains(Floor floor) const noexcept;

    std::optional<Floor> nextFloor(Floor curFloor, Direction direction) const noexcept;

    bool pushFloor(Floor floor);
    bool popFloor(Floor curFloor, Direction direction) noexcept;
};