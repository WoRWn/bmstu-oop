#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QWidget>

#include "Settings/Settings.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , centralRoot(new QWidget(this))
    , controller(this)
    , currentFloorValue(nullptr)
{
    setCentralWidget(centralRoot);
    generateUi();

    QObject::connect(this, &MainWindow::requestFloorSignal, &controller, &Controller::getTargetSlot);
    QObject::connect(&controller, &Controller::moveCabinSignal, this, [this](int floor, Direction) {
        updateFloorIndicator(floor);
        if (callButtons.contains(floor))
            callButtons[floor]->unpressedSlot();
        if (cabinButtons.contains(floor))
            cabinButtons[floor]->unpressedSlot();
    });
    QObject::connect(&controller, &Controller::reachedTargetSignal, this, [this](int floor) {
        updateFloorIndicator(floor);
        if (callButtons.contains(floor))
            callButtons[floor]->unpressedSlot();
        if (cabinButtons.contains(floor))
            cabinButtons[floor]->unpressedSlot();
    });
    updateFloorIndicator(MIN_FLOOR);
}

void MainWindow::generateUi()
{
    setWindowTitle("Система управления лифтом");
    setMinimumSize(700, 550);
    setStyleSheet(
        "QMainWindow { background-color: #f8fafc; }"
        "QLabel { color: #0f172a; font-family: 'Segoe UI', sans-serif; }");

    auto rootLayout = new QHBoxLayout(centralRoot);
    rootLayout->setContentsMargins(32, 32, 32, 32);
    rootLayout->setSpacing(24);

    auto callColumn = new QVBoxLayout();
    auto callTitle = new QLabel("Вызов этажа");
    callTitle->setAlignment(Qt::AlignCenter);
    callTitle->setStyleSheet("font-size: 28px; font-weight: 700; margin-bottom: 12px;");
    callColumn->addWidget(callTitle);

    for (int floor = MAX_FLOOR; floor >= MIN_FLOOR; --floor) {
        auto row = new QHBoxLayout();
        row->setSpacing(16);

        auto floorLabel = new QLabel(QString::number(floor));
        floorLabel->setAlignment(Qt::AlignCenter);
        floorLabel->setFixedSize(60, 48);
        floorLabel->setStyleSheet(
            "background-color: #ffffff; color: #334155; border: 2px solid #e2e8f0; "
            "border-radius: 8px; font-weight: 600; font-size: 20px;");

        auto callButton = new Button("●", floor, this);
        callButton->setFixedSize(52, 52);
        callButtons.insert(floor, callButton);
        setCallButtonActive(floor, false);
        QObject::connect(callButton, &Button::activatedSignal, this, [this](int requestedFloor) {
            setCallButtonActive(requestedFloor, true);
            emit requestFloorSignal(requestedFloor);
        });
        QObject::connect(callButton, &Button::deactivatedSignal, this, [this](int requestedFloor) {
            setCallButtonActive(requestedFloor, false);
        });

        row->addWidget(floorLabel);
        row->addWidget(callButton);
        row->addStretch();
        callColumn->addLayout(row);
    }

    auto cabinColumn = new QVBoxLayout();
    auto cabinTitle = new QLabel("Кабина");
    cabinTitle->setAlignment(Qt::AlignCenter);
    cabinTitle->setStyleSheet("font-size: 28px; font-weight: 700; margin-bottom: 12px;");
    cabinColumn->addWidget(cabinTitle);

    currentFloorValue = new QLabel(QString::number(MIN_FLOOR), this);
    currentFloorValue->setAlignment(Qt::AlignCenter);
    currentFloorValue->setFixedSize(50, 40);
    currentFloorValue->setStyleSheet(
        "background-color: #16a34a; color: #ffffff; border-radius: 8px; font-weight: bold; font-size: 20px;");
    cabinColumn->addWidget(currentFloorValue, 0, Qt::AlignCenter);

    for (int floor = MAX_FLOOR; floor >= MIN_FLOOR; --floor) {
        auto cabinButton = new Button(QString::number(floor), floor, this);
        cabinButton->setFixedSize(80, 48);
        cabinButtons.insert(floor, cabinButton);
        setCabinButtonActive(floor, false);
        QObject::connect(cabinButton, &Button::activatedSignal, this, [this](int requestedFloor) {
            setCabinButtonActive(requestedFloor, true);
            emit requestFloorSignal(requestedFloor);
        });
        QObject::connect(cabinButton, &Button::deactivatedSignal, this, [this](int requestedFloor) {
            setCabinButtonActive(requestedFloor, false);
        });
        cabinColumn->addWidget(cabinButton, 0, Qt::AlignCenter);
    }

    rootLayout->addLayout(callColumn, 3);
    rootLayout->addLayout(cabinColumn, 1);
}

void MainWindow::setCallButtonActive(int floor, bool isActive) {
    if (!callButtons.contains(floor))
        return;
    if (isActive) {
        callButtons[floor]->setStyleSheet(
            "QPushButton { background-color: #3b82f6; color: #ffffff; border: none; border-radius: 26px; font-weight: 700; }"
            "QPushButton:hover { background-color: #2563eb; }");
    } else {
        callButtons[floor]->setStyleSheet(
            "QPushButton { background-color: #e2e8f0; color: #94a3b8; border: none; border-radius: 26px; }"
            "QPushButton:hover { background-color: #cbd5e1; }");
    }
}

void MainWindow::setCabinButtonActive(int floor, bool isActive) {
    if (!cabinButtons.contains(floor))
        return;

    if (isActive)
        cabinButtons[floor]->pressedSlot();
    else
        cabinButtons[floor]->unpressedSlot();

    int currentFloor = currentFloorValue ? currentFloorValue->text().toInt() : MIN_FLOOR;
    refreshCabinButtonStyle(floor, currentFloor);
}

void MainWindow::refreshCabinButtonStyle(int floor, int currentFloor) {
    if (!cabinButtons.contains(floor))
        return;

    const bool isActive = cabinButtons[floor]->isActive();
    const bool isCurrentFloor = (floor == currentFloor);

    if (isCurrentFloor) {
        cabinButtons[floor]->setStyleSheet(
            "QPushButton { background-color: #16a34a; color: #f0fdf4; border: 3px solid #15803d; border-radius: 10px; font-weight: 700; }"
            "QPushButton:hover { background-color: #22c55e; }");
    } else if (isActive) {
        cabinButtons[floor]->setStyleSheet(
            "QPushButton { background-color: #38bdf8; color: #082f49; border: 2px solid #0ea5e9; border-radius: 10px; font-weight: 700; }");
    } else {
        cabinButtons[floor]->setStyleSheet(
            "QPushButton { background-color: #1e293b; color: #e2e8f0; border: 2px solid #334155; border-radius: 10px; font-weight: 600; }"
            "QPushButton:hover { background-color: #334155; }");
    }
}

void MainWindow::updateFloorIndicator(int floor) {
    if (currentFloorValue)
        currentFloorValue->setText(QString::number(floor));

    for (int cabinFloor = MIN_FLOOR; cabinFloor <= MAX_FLOOR; ++cabinFloor)
        refreshCabinButtonStyle(cabinFloor, floor);
}

MainWindow::~MainWindow() = default;