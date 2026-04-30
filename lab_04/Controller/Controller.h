#pragma once

#include <QObject>
#include <cstddef>
#include <QTimer>

#include "Cabin/Cabin.h"
#include "FloorQueue/FloorQueue.h"
#include "Settings/Settings.h"

enum class ControllerStatus : size_t
{
    FREE,
    GET_TARGET,
    BUSY,
    REACHED_TARGET
};

class Controller : public QObject
{
    Q_OBJECT
private:
    ControllerStatus status_;
    Cabin cabin_;
    Direction currentDirection_;
    int currentFloor_;
    FloorQueue floorQueue_;

public:
    Controller(QObject *parent = nullptr);
    ~Controller() = default;

signals:
    void lockCabinSignal();
    void nextTargetSignal();
    void noTargetsSignal();
    void reachedTargetSignal(int floor);
    void moveCabinSignal(int floor, Direction direcion);

public slots:
    void freeSlot();
    void getTargetSlot(int floor);
    void busySlot();
    void reachedTargetSlot(int floor);
};
