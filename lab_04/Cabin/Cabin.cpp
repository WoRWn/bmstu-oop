#include "Cabin.h"

#include <QDebug>

Cabin::Cabin(QObject *parent)
    : QObject(parent),
      status_(CabinStatus::STAYING_UNLOCKED),
      doors_(this),
      lastDirection_(Direction::UP),
      lastFloor_(MIN_FLOOR)
{
    movingTimer_.setSingleShot(true);

    QObject::connect(&movingTimer_, &QTimer::timeout, this, &Cabin::reachedSlot);
    QObject::connect(&doors_, &Doors::doorsClosedSignal, this, &Cabin::unlockSlot);
    QObject::connect(this, &Cabin::cabinOpenDoorsSignal, &doors_, &Doors::openingSlot);
}

void Cabin::unlockSlot()
{
    if (status_ == CabinStatus::STAYING_LOCKED)
    {
        status_ = CabinStatus::STAYING_UNLOCKED;
        qInfo("Кабина разблокирована.");
        emit cabinUnlockSignal();
    }
}

void Cabin::lockSlot()
{
    if (status_ == CabinStatus::STAYING_LOCKED || status_ == CabinStatus::STAYING_UNLOCKED || status_ == CabinStatus::REACHED)
    {
        status_ = CabinStatus::STAYING_LOCKED;
        qInfo("Кабина заблокирована.");
        emit cabinOpenDoorsSignal();
    }
}

void Cabin::movingSlot(int floor, Direction direction)
{
    if (status_ == CabinStatus::MOVING || status_ == CabinStatus::STAYING_UNLOCKED || status_ == CabinStatus::REACHED)
    {
        status_ = CabinStatus::MOVING;

        lastFloor_ = floor;
        lastDirection_ = direction;

        qInfo("Лифт едет с %d на %d этаж.",
              lastFloor_,
              lastFloor_ + static_cast<int>(lastDirection_));
        movingTimer_.start(MOVING_TIME);
    }
}

void Cabin::reachedSlot()
{
    if (status_ == CabinStatus::MOVING)
    {
        status_ = CabinStatus::REACHED;

        lastFloor_ += static_cast<int>(lastDirection_);

        qInfo("Лифт доехал до %d этажа.", lastFloor_);
        emit reachedFloorSignal(lastFloor_, lastDirection_);
    }
}