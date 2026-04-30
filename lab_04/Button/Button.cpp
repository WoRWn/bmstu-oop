#include "Button.h"

Button::Button(const QString &text, int floor, QWidget *parent)
    : QPushButton(text, parent), floor_(floor), status_(ButtonStatus::UNPRESSED)
{
    QObject::connect(this, &QPushButton::clicked, this, &Button::pressedSlot);
    QObject::connect(this, &Button::pressedSignal, this, &Button::pressedSlot);
    QObject::connect(this, &Button::unpressedSignal, this, &Button::unpressedSlot);
}

void Button::setFloor(size_t floor)
{
    floor_ = static_cast<int>(floor);
}

bool Button::isActive() const
{
    return status_ == ButtonStatus::PRESSED;
}

int Button::getFloor() const
{
    return floor_;
}

void Button::pressedSlot()
{
    if (status_ == ButtonStatus::UNPRESSED)
    {
        status_ = ButtonStatus::PRESSED;
        emit activatedSignal(floor_);
    }
}

void Button::unpressedSlot()
{
    if (status_ == ButtonStatus::PRESSED)
    {
        status_ = ButtonStatus::UNPRESSED;
        emit deactivatedSignal(floor_);
    }
}