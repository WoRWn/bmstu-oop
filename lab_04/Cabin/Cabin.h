#pragma once

#include <cstddef>
#include <QObject>
#include <QTimer>

#include "Doors/Doors.h"
#include "Settings/Settings.h"

#define MOVING_TIME 1000

enum class CabinStatus : size_t
{
    STAYING_UNLOCKED,
    STAYING_LOCKED,
    MOVING,
    REACHED
};

class Cabin : public QObject
{
    Q_OBJECT
private:
    CabinStatus status_;
    Doors doors_;
    QTimer movingTimer_;
    Direction lastDirection_;
    int lastFloor_;

public:
    Cabin(QObject *parent = nullptr);
    ~Cabin() = default;

signals:
    void reachedFloorSignal(int floor, Direction direction);
    void cabinOpenDoorsSignal();
    void cabinUnlockSignal();

public slots:
    void unlockSlot();
    void lockSlot();
    void movingSlot(int floor, Direction direction);
    void reachedSlot();
};