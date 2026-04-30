#pragma once

#include <QObject>
#include <QTimer>
#include <cstddef>

#define OPENING_TIME 400
#define CLOSING_TIME 400
#define OPENED_TIME 600

enum class DoorsStatus : size_t
{
    OPENING,
    OPENED,
    CLOSING,
    CLOSED
};

class Doors : public QObject
{
    Q_OBJECT
private:
    DoorsStatus status_;

    QTimer openingTimer_;
    QTimer closingTimer_;
    QTimer openedTimer_;

public:
    Doors(QObject *parent = nullptr);
    ~Doors() = default;

signals:
    void doorsClosedSignal();

private slots:
    void openedSlot();
    void closedSlot();

public slots:
    void openingSlot();
    void closingSlot();
};