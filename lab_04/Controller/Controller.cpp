#include "Controller.h"
#include <QDebug>

Controller::Controller(QObject *parent) : status_(ControllerStatus::FREE), currentDirection_(Direction::UP), currentFloor_(MIN_FLOOR)
{
    QObject::connect(&cabin_, &Cabin::reachedFloorSignal, this, &Controller::busySlot);
    QObject::connect(&cabin_, &Cabin::cabinUnlockSignal, this, &Controller::busySlot);

    QObject::connect(this, &Controller::moveCabinSignal, &cabin_, &Cabin::movingSlot);
    QObject::connect(this, &Controller::lockCabinSignal, &cabin_, &Cabin::lockSlot);

    QObject::connect(this, &Controller::reachedTargetSignal, this, &Controller::reachedTargetSlot);
    QObject::connect(this, &Controller::nextTargetSignal, this, &Controller::busySlot);
    QObject::connect(this, &Controller::noTargetsSignal, this, &Controller::freeSlot);
}

void Controller::freeSlot()
{
    if (status_ == ControllerStatus::BUSY)
    {
        status_ = ControllerStatus::FREE;
        currentDirection_ = Direction::UP;
        qInfo("Лифт ожидает...");
    }
}

void Controller::getTargetSlot(int floor)
{
    qInfo("Лифт вызван на %d этаж.", floor);
        
    status_ = ControllerStatus::GET_TARGET;

    if (!floorQueue_.contains(floor))
        floorQueue_.pushFloor(floor);

    emit nextTargetSignal();
}

void Controller::busySlot()
{
    if (status_ == ControllerStatus::GET_TARGET || status_ == ControllerStatus::BUSY || status_ == ControllerStatus::REACHED_TARGET)
    {
        auto prevStatus = status_;
        status_ = ControllerStatus::BUSY;

        if (floorQueue_.isEmpty())
        {
            qInfo("Нет этажей в очереди.");
            emit noTargetsSignal();
            return;
        }

        if (prevStatus == ControllerStatus::BUSY)
            currentFloor_ += static_cast<int>(currentDirection_);

        int nextFloor = floorQueue_.nextFloor(currentFloor_, currentDirection_).value();

        if (currentFloor_ == nextFloor)
            emit reachedTargetSignal(currentFloor_);
        else
        {
            if (prevStatus != ControllerStatus::BUSY)
                currentDirection_ = (nextFloor > currentFloor_) ? Direction::UP : Direction::DOWN;
            
            emit moveCabinSignal(currentFloor_, currentDirection_);
        }
    }
}

void Controller::reachedTargetSlot(int floor)
{
    if (status_ == ControllerStatus::BUSY)
    {
        status_ = ControllerStatus::REACHED_TARGET;
        floorQueue_.popFloor(floor, currentDirection_);
        qInfo("Лифт достиг цели на %d этаже.", floor);
        emit lockCabinSignal();
    }
}