#pragma once

#include <QPushButton>

#include <cstddef>

enum class ButtonStatus : size_t
{
    PRESSED,
    UNPRESSED
};

class Button : public QPushButton
{
    Q_OBJECT
private:
    int floor_;
    ButtonStatus status_;
public:
    Button(const QString &text, int floor, QWidget *parent = nullptr);
    ~Button() = default;

    void setFloor(size_t floor);
    bool isActive() const;
    int getFloor() const;

signals:
    void pressedSignal();    
    void unpressedSignal();    
    void activatedSignal(int floor);
    void deactivatedSignal(int floor);

public slots:
    void pressedSlot();
    void unpressedSlot();
};
