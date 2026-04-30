#include "Doors.h"

#include <QDebug>

Doors::Doors(QObject *parent) : QObject(parent), status_(DoorsStatus::CLOSED)
{
    openingTimer_.setSingleShot(true);
    closingTimer_.setSingleShot(true);
    openedTimer_.setSingleShot(true);

    QObject::connect(&openingTimer_, &QTimer::timeout, this, &Doors::openedSlot);
    QObject::connect(&openedTimer_, &QTimer::timeout, this, &Doors::closingSlot);
    QObject::connect(&closingTimer_, &QTimer::timeout, this, &Doors::closedSlot);
}

void Doors::openingSlot()
{
    if (status_ == DoorsStatus::CLOSED || status_ == DoorsStatus::CLOSING)
    {
        DoorsStatus prevStatus = status_;
        status_ = DoorsStatus::OPENING;

        if (prevStatus == DoorsStatus::CLOSED)
        {
            qInfo("Двери открываются.");
            openingTimer_.start(OPENING_TIME);
        }
        else if (prevStatus == DoorsStatus::CLOSING)
        {   
            qInfo("Закрытие дверей прервано.");
            qInfo("Двери открываются.");

            auto remainingTime = closingTimer_.remainingTime();
            closingTimer_.stop();
            openingTimer_.start(qMax(0, OPENING_TIME - remainingTime));
        }
    }
}

void Doors::openedSlot()
{
    if (status_ == DoorsStatus::OPENING)
    {
        status_ = DoorsStatus::OPENED;
        qInfo("Двери открылись.");
        openedTimer_.start(OPENED_TIME);
    }
}

void Doors::closingSlot()
{
    if (status_ == DoorsStatus::OPENED)
    {
        status_ = DoorsStatus::CLOSING;
        qInfo("Двери закрываются.");
        closingTimer_.start(CLOSING_TIME);
    }
}

void Doors::closedSlot()
{
    if (status_ == DoorsStatus::CLOSING)
    {
        status_ = DoorsStatus::CLOSED;
        qInfo("Двери закрылись.");
        emit doorsClosedSignal();
    }
}
