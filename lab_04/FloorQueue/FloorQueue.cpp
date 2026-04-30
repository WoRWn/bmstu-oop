#include "FloorQueue.h"

#include <cmath>
#include <algorithm>

FloorQueue::FloorQueue(std::initializer_list<Floor> list)
{
    for (const auto &floor : list)
        if (std::find(floors_.begin(), floors_.end(), floor) == floors_.end())
            floors_.push_back(floor);
}

FloorQueue::iterator FloorQueue::begin()
{
    return floors_.begin();
}

FloorQueue::iterator FloorQueue::end()
{
    return floors_.end();
}

FloorQueue::size_type FloorQueue::size() const noexcept
{
    return floors_.size();
}

bool FloorQueue::isEmpty() const noexcept
{
    return floors_.size() == 0;
}

void FloorQueue::clear() noexcept
{
    floors_.clear();
}

bool FloorQueue::contains(Floor floor) const noexcept
{
    return std::find(floors_.begin(), floors_.end(), floor) != floors_.end();
}

bool FloorQueue::pushFloor(Floor floor)
{
    if (floor < MIN_FLOOR || floor > MAX_FLOOR)
        return false;

    if (std::find(floors_.begin(), floors_.end(), floor) == floors_.end())
    {
        floors_.push_back(floor);
        return true;
    }

    return false;
}

bool FloorQueue::isInDirection(Floor floor, Floor curFloor, Direction direction) const noexcept
{
    if (direction == Direction::UP)
        return floor >= curFloor;
    else if (direction == Direction::DOWN)
        return floor <= curFloor;
    else
        return true;
}

bool FloorQueue::isMorePriority(Floor floorA, Floor floorB, Floor curFloor, Direction direction) const noexcept
{
    if (floorA == floorB)
        return false;

    bool isAInDirection = isInDirection(floorA, curFloor, direction);
    bool isBInDirection = isInDirection(floorB, curFloor, direction);

    if (isAInDirection != isBInDirection)
        return isAInDirection;

    return std::abs(floorA - curFloor) < std::abs(floorB - curFloor);
}

std::optional<Floor> FloorQueue::nextFloor(Floor curFloor, Direction direction) const noexcept
{
    if (floors_.empty())
        return std::nullopt;

    Floor bestNext = floors_.front();
    for (size_t i = 1; i < floors_.size(); i++)
        if (isMorePriority(floors_[i], bestNext, curFloor, direction))
            bestNext = floors_[i];
    return bestNext;
}

bool FloorQueue::popFloor(Floor targetFloor, Direction direction) noexcept
{
    auto it = std::find(floors_.begin(), floors_.end(), targetFloor);
    if (it != floors_.end())
    {
        floors_.erase(it);
        return true;
    }
    return false;
}