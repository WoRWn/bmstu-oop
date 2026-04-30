#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QHash>
#include <QLabel>
#include "Controller/Controller.h"
#include "Button/Button.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void requestFloorSignal(int floor);

private:
    void generateUi();
    void refreshCabinButtonStyle(int floor, int currentFloor);
    void setCallButtonActive(int floor, bool isActive);
    void setCabinButtonActive(int floor, bool isActive);
    void updateFloorIndicator(int floor);

    QHash<int, Button*> callButtons;
    QHash<int, Button*> cabinButtons;
    QWidget *centralRoot;
    QLabel* currentFloorValue;
    Controller controller;
};

#endif // MAINWINDOW_H