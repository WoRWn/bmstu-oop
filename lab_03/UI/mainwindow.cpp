#include "mainwindow.h"
#include "plane.h"

#include <QGraphicsScene>
#include <QComboBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTabWidget>
#include <QCheckBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QDateTime>
#include <algorithm>
#include <cmath>
#include <set>
#include <stdexcept>

#include "ModelCommands.h"
#include "CameraCommands.h"
#include "SceneCommands.h"
#include "AppFacade.h"
#include "Id.h"
#include "DefaultCamera.h"
#include "DefaultCameraStructure.h"
#include "QtGraphicsScene.h" 
#include "HistoryManager.h" 
#include "SceneManager.h"
#include "DrawManager.h"

QLineEdit *MainWindow::makeEdit(QWidget *parent, const QString &placeholder) const
{
    auto *edit = new QLineEdit(parent);
    edit->setAlignment(Qt::AlignCenter);
    edit->setPlaceholderText(placeholder);
    return edit;
}

std::set<size_t> MainWindow::collectSceneIds() const
{
    std::set<size_t> ids;
    auto sceneManager = AppFacade::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    if (!sceneManager)
        return ids;

    auto scene = sceneManager->getScene();
    if (!scene)
        return ids;

    for (auto it = scene->begin(); it != scene->end(); ++it)
        ids.insert(it->first);

    return ids;
}

std::vector<size_t> MainWindow::collectAddedIds(const std::set<size_t> &beforeIds) const
{
    std::vector<size_t> ids;
    auto sceneManager = AppFacade::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    if (!sceneManager)
        return ids;

    auto scene = sceneManager->getScene();
    if (!scene)
        return ids;

    for (auto it = scene->begin(); it != scene->end(); ++it)
        if (!beforeIds.contains(it->first))
            ids.push_back(it->first);

    return ids;
}

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent)
{
    createUi();
    createScene();
    createBaseCamera();

    connect(applyShiftBtn, &QPushButton::clicked, this, &MainWindow::onShiftBtnClicked);
    connect(applyScaleBtn, &QPushButton::clicked, this, &MainWindow::onScaleBtnClicked);
    connect(applyRotateBtn, &QPushButton::clicked, this, &MainWindow::onRotateBtnClicked);
    connect(loadModelBtn, &QPushButton::clicked, this, &MainWindow::onLoadModelBtnClicked);
    connect(createCameraBtn, &QPushButton::clicked, this, &MainWindow::addCameraBtnClicked);
    connect(undoBtn, &QPushButton::clicked, this, &MainWindow::onUndoBtnClicked);
    connect(setActiveBtn, &QPushButton::clicked, this, &MainWindow::onSetActiveBtnClicked);
    connect(composeBtn, &QPushButton::clicked, this, &MainWindow::onComposeBtnClicked);
    connect(decomposeBtn, &QPushButton::clicked, this, &MainWindow::onDecomposeBtnClicked);
    connect(tableWidget, &QTableWidget::customContextMenuRequested, this, &MainWindow::contextMenuRequested);
    if (hiddenLineCullCheck)
        connect(hiddenLineCullCheck, &QCheckBox::toggled, this, &MainWindow::onHiddenLineCullToggled);
}

void MainWindow::createUi()
{
    setWindowTitle("ЛР3 ООП");
    resize(1830, 850);
    auto *central = new QWidget(this);
    setCentralWidget(central);

    operationsList = new QListWidget(central);
    operationsList->setGeometry(10, 10, 320, 830);
    operationsList->setWordWrap(true);
    operationsList->setTextElideMode(Qt::ElideNone);
    operationsList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    planeWidget = new Plane(central);
    planeWidget->setGeometry(340, 10, 1060, 830);

    auto *tabsFrame = new QFrame(central);
    tabsFrame->setGeometry(1410, 10, 410, 151);
    tabWidget = new QTabWidget(tabsFrame);
    tabWidget->setGeometry(10, 10, 390, 130);

    auto *modelTab = new QWidget(tabWidget);
    modelReprList = new QComboBox(modelTab);
    modelReprList->setGeometry(10, 50, 270, 40);
    modelReprList->addItem("Список точек и ребер");
    modelReprList->addItem("Матрица смежности");
    loadModelBtn = new QPushButton("Загрузить", modelTab);
    loadModelBtn->setGeometry(290, 10, 90, 80);
    tabWidget->addTab(modelTab, "Модель");

    auto *cameraTab = new QWidget(tabWidget);
    cameraTypeList = new QComboBox(cameraTab);
    cameraTypeList->setGeometry(10, 50, 270, 40);
    cameraTypeList->addItem("Стандартная");
    cameraTypeList->addItem("Из файла");
    createCameraBtn = new QPushButton("Создать", cameraTab);
    createCameraBtn->setGeometry(290, 10, 90, 80);
    tabWidget->addTab(cameraTab, "Камера");

    hiddenLineCullCheck = new QCheckBox("Z-buffer: скрывать невидимые рёбра", central);
    hiddenLineCullCheck->setGeometry(1410, 545, 410, 22);
    hiddenLineCullCheck->setChecked(true);

    auto *transformFrame = new QFrame(central);
    transformFrame->setGeometry(1410, 575, 410, 265);

    auto *shiftGroup = new QGroupBox("Смещение", transformFrame);
    shiftGroup->setGeometry(0, 0, 410, 85);
    dxOffsetInput = makeEdit(shiftGroup, "dX");
    dyOffsetInput = makeEdit(shiftGroup, "dY");
    dzOffsetInput = makeEdit(shiftGroup, "dZ");
    dxOffsetInput->setGeometry(10, 35, 90, 30);
    dyOffsetInput->setGeometry(105, 35, 90, 30);
    dzOffsetInput->setGeometry(200, 35, 90, 30);
    applyShiftBtn = new QPushButton("Применить", shiftGroup);
    applyShiftBtn->setGeometry(300, 35, 100, 30);

    undoBtn = new QPushButton("Отмена", transformFrame);
    undoBtn->setGeometry(300, 88, 100, 26);

    auto *rotateGroup = new QGroupBox("Поворот", transformFrame);
    rotateGroup->setGeometry(0, 120, 200, 145);
    angleXRotate = makeEdit(rotateGroup, "angX");
    angleYRotate = makeEdit(rotateGroup, "angY");
    angleZRotate = makeEdit(rotateGroup, "angZ");
    angleXRotate->setGeometry(10, 20, 180, 28);
    angleYRotate->setGeometry(10, 50, 180, 28);
    angleZRotate->setGeometry(10, 80, 180, 28);
    applyRotateBtn = new QPushButton("Применить", rotateGroup);
    applyRotateBtn->setGeometry(10, 110, 180, 28);

    auto *scaleGroup = new QGroupBox("Масштаб (только модели)", transformFrame);
    scaleGroup->setGeometry(210, 120, 200, 145);
    kScale = makeEdit(scaleGroup, "k");
    kScale->setGeometry(10, 45, 180, 30);
    applyScaleBtn = new QPushButton("Применить", scaleGroup);
    applyScaleBtn->setGeometry(10, 95, 180, 30);

    setActiveBtn = new QPushButton("Сделать активной", central);
    setActiveBtn->setGeometry(1410, 170, 200, 30);
    composeBtn = new QPushButton("Сделать композит", central);
    composeBtn->setGeometry(1620, 170, 200, 30);
    decomposeBtn = new QPushButton("Разобрать композит", central);
    decomposeBtn->setGeometry(1410, 205, 410, 30);

    tableWidget = new QTableWidget(central);
    tableWidget->setGeometry(1410, 240, 410, 300);
    tableWidget->setColumnCount(3);
    tableWidget->setHorizontalHeaderLabels({"ID", "Имя", "Тип"});
    tableWidget->horizontalHeader()->setStretchLastSection(true);
    tableWidget->verticalHeader()->setVisible(false);
    tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);
}

void MainWindow::createScene()
{
    try {
        int planeW = planeWidget->width();
        int planeH = planeWidget->height();
        if (planeW <= 0)
            planeW = std::max(1, planeWidget->geometry().width());
        if (planeH <= 0)
            planeH = std::max(1, planeWidget->geometry().height());
        if (planeW <= 0)
            planeW = 1060;
        if (planeH <= 0)
            planeH = 830;
        DrawingEnvironment env = AppFacade::getInstance()->createDrawingEnvironment(
            static_cast<size_t>(planeW),
            static_cast<size_t>(planeH));

        auto qtScene = std::static_pointer_cast<QtGraphicsScene>(env.scene);
        qtScene->getNativeScene()->setBackgroundBrush(QColor::fromRgb(40, 40, 40));
        planeWidget->setScene(qtScene->getNativeScene().get());

        auto drawManager = AppFacade::getInstance()->getManager<DrawManager>(ManagerId::DRAW);
        if (drawManager) {
            drawManager->setPainter(env.painter);
            if (hiddenLineCullCheck)
                drawManager->setRemoveHiddenLines(hiddenLineCullCheck->isChecked());
        }
    }
    catch (const std::exception &ex) {
        QMessageBox::critical(this, "Ошибка инициализации сцены", ex.what());
    }
}

void MainWindow::createBaseCamera()
{
    try
    {
        auto structure = std::make_shared<DefaultCameraStructure>();
        auto camera = std::make_shared<DefaultCamera>(structure);

        auto sceneManager = AppFacade::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
        if (!sceneManager)
            throw std::runtime_error("SceneManager недоступен.");

        const auto idsBefore = collectSceneIds();
        sceneManager->addComponent(camera);
        const auto addedIds = collectAddedIds(idsBefore);
        if (addedIds.empty())
            throw std::runtime_error("Не удалось получить ID созданной камеры.");
        const auto id = addedIds.front();

        AppFacade::getInstance()->execute(std::make_shared<SetActiveCameraCommand>(id));

        activeCamId = id;
        insertRow(id, "Базовая камера", "Камера");
        refreshActiveCameraLabel();
        AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
        logOperation("Создана базовая активная камера");
    }
    catch (const std::exception &ex)
    {
        QMessageBox::critical(this, "Ошибка создания базовой камеры", ex.what());
    }
}

void MainWindow::insertRow(size_t id, const QString &name, const QString &type)
{
    const int row = tableWidget->rowCount();
    tableWidget->insertRow(row);
    tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(id)));
    tableWidget->setItem(row, 1, new QTableWidgetItem(name));
    tableWidget->setItem(row, 2, new QTableWidgetItem(type));
}

void MainWindow::refreshActiveCameraLabel()
{
    for (int row = 0; row < tableWidget->rowCount(); ++row)
    {
        auto *idItem = tableWidget->item(row, 0);
        auto *nameItem = tableWidget->item(row, 1);
        auto *typeItem = tableWidget->item(row, 2);
        if (!idItem || !nameItem || !typeItem || typeItem->text() != "Камера")
            continue;

        QString baseName = nameItem->text();
        const QString activeSuffix = " (активная)";
        if (baseName.endsWith(activeSuffix))
            baseName.chop(activeSuffix.size());

        const size_t id = static_cast<size_t>(idItem->text().toULongLong());
        if (id == activeCamId)
            nameItem->setText(baseName + activeSuffix);
        else
            nameItem->setText(baseName);
    }
}

std::vector<int> MainWindow::selectedRows() const
{
    std::vector<int> rows;
    for (const auto &item : tableWidget->selectedItems())
    {
        if (item->column() == 0)
            rows.push_back(item->row());
    }
    std::sort(rows.begin(), rows.end());
    rows.erase(std::unique(rows.begin(), rows.end()), rows.end());
    return rows;
}

void MainWindow::onLoadModelBtnClicked()
{
    try
    {
        const QString path = QFileDialog::getOpenFileName(this, "Открыть файл", "",
            "Текстовые файлы (*.txt *.csv);;OBJ файлы (*.obj)");
        if (path.isEmpty())
            return;

        const StructureType structureKind = modelReprList->currentIndex() == 0
            ? StructureType::LIST
            : StructureType::MATRIX;
        const auto idsBefore = collectSceneIds();
        LoadRequest req{path.toStdString(), ComponentType::MODEL, structureKind};
        AppFacade::getInstance()->execute(std::make_shared<LoadModelCommand>(0, req));
        const auto addedIds = collectAddedIds(idsBefore);
        if (addedIds.empty())
            throw std::runtime_error("Не удалось получить ID загруженной модели.");

        AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
        insertRow(addedIds.front(), QFileInfo(path).fileName(), "Каркас");
        logOperation("Загрузка модели: " + QFileInfo(path).fileName());
    }
    catch (const std::exception &ex)
    {
        QMessageBox::critical(this, "Ошибка загрузки", ex.what());
    }
}

void MainWindow::onShiftBtnClicked()
{
    bool okX = false, okY = false, okZ = false;
    const double dx = dxOffsetInput->text().toDouble(&okX);
    const double dy = dyOffsetInput->text().toDouble(&okY);
    const double dz = dzOffsetInput->text().toDouble(&okZ);
    if (!okX || !okY || !okZ)
    {
        QMessageBox::critical(this, "Ошибка", "Некорректные параметры переноса.");
        return;
    }
    MovingParams params(dx, dy, dz);
    const auto rows = selectedRows();
    for (const int row : rows)
    {
        const auto id = tableWidget->item(row, 0)->text().toULongLong();
        const auto type = tableWidget->item(row, 2)->text();
        if (type == "Камера")
            AppFacade::getInstance()->execute(std::make_shared<MoveCameraCommand>(id, params));
        else
            AppFacade::getInstance()->execute(std::make_shared<MoveModelCommand>(id, params));
    }
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Перенос выбранных объектов");
}

void MainWindow::onScaleBtnClicked()
{
    bool okK = false;
    const double k = kScale->text().toDouble(&okK);
    if (!okK || !std::isfinite(k) || std::abs(k) < 1e-9 || std::abs(k) > 10.0)
    {
        QMessageBox::critical(this, "Ошибка",
            "Некорректный коэффициент k. Допустимый диапазон: -10..-0.000000001 и 0.000000001..10.");
        return;
    }
    size_t scaledCount = 0;
    const auto rows = selectedRows();
    for (const int row : rows)
    {
        const auto type = tableWidget->item(row, 2)->text();
        if (type == "Камера")
            continue;
        const auto id = static_cast<size_t>(tableWidget->item(row, 0)->text().toULongLong());
        ScalingParams params(0, 0, 0, k, k, k);
        AppFacade::getInstance()->execute(std::make_shared<ScaleModelCommand>(id, params));
        ++scaledCount;
    }
    if (scaledCount == 0)
    {
        logOperation("Масштабирование пропущено: выберите хотя бы одну модель");
        return;
    }
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Масштабирование выбранных объектов");
}

void MainWindow::onRotateBtnClicked()
{
    bool okX = false, okY = false, okZ = false;
    const double ax = angleXRotate->text().toDouble(&okX);
    const double ay = angleYRotate->text().toDouble(&okY);
    const double az = angleZRotate->text().toDouble(&okZ);
    if (!okX || !okY || !okZ)
    {
        QMessageBox::critical(this, "Ошибка", "Некорректные параметры поворота.");
        return;
    }
    const auto rows = selectedRows();
    for (const int row : rows)
    {
        const auto id = static_cast<size_t>(tableWidget->item(row, 0)->text().toULongLong());
        const auto type = tableWidget->item(row, 2)->text();
        RotationParams params(0.0, 0.0, 0.0, ax, ay, az);
        if (type == "Камера")
            AppFacade::getInstance()->execute(std::make_shared<RotateCameraCommand>(id, params));
        else
            AppFacade::getInstance()->execute(std::make_shared<RotateModelCommand>(id, params));
    }
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Поворот выбранных объектов");
}

void MainWindow::addCameraBtnClicked()
{
    try
    {
        if (!cameraTypeList || cameraTypeList->currentIndex() == 0)
        {
            auto structure = std::make_shared<DefaultCameraStructure>();
            auto camera = std::make_shared<DefaultCamera>(structure);

            auto sceneManager = AppFacade::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
            if (sceneManager)
            {
                const auto idsBefore = collectSceneIds();
                sceneManager->addComponent(camera);
                const auto addedIds = collectAddedIds(idsBefore);
                if (addedIds.empty())
                    throw std::runtime_error("Не удалось получить ID созданной камеры.");

                insertRow(addedIds.front(), "Камера", "Камера");
            }
            else
            {
                QMessageBox::critical(this, "Ошибка", "SceneManager недоступен.");
                return;
            }

            logOperation("Создана новая камера");
        }
        else
        {
            createCameraFromFile();
        }
    }
    catch (const std::exception &ex)
    {
        QMessageBox::critical(this, "Ошибка создания камеры", ex.what());
    }
}

void MainWindow::createCameraFromFile()
{
    const QString path = QFileDialog::getOpenFileName(this, "Открыть файл камеры", "",
        "Текстовые файлы (*.txt);;OBJ файлы (*.obj)");
    if (path.isEmpty())
        return;

    const auto idsBefore = collectSceneIds();
    LoadRequest req{path.toStdString(), ComponentType::CAMERA, StructureType::CAMERA};
    AppFacade::getInstance()->execute(std::make_shared<LoadCameraCommand>(0, req));
    const auto addedIds = collectAddedIds(idsBefore);
    if (addedIds.empty())
        throw std::runtime_error("Не удалось получить ID загруженной камеры.");

    insertRow(addedIds.front(), QFileInfo(path).fileName(), "Камера");
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Загрузка камеры: " + QFileInfo(path).fileName());
}

void MainWindow::onUndoBtnClicked()
{
    const auto rows = selectedRows();
    if (rows.empty())
        return;

    auto historyManager = AppFacade::getInstance()->getManager<HistoryManager>(ManagerId::HISTORY);
    size_t restored = 0;
    for (const int row : rows)
    {
        const auto id = static_cast<size_t>(tableWidget->item(row, 0)->text().toULongLong());
        if (!historyManager || !historyManager->hasState(id))
            continue;
        AppFacade::getInstance()->execute(std::make_shared<RestoreStateModelCommand>(id));
        ++restored;
    }

    if (restored == 0)
    {
        logOperation("Undo: нет сохраненных изменений для выбранных объектов");
        return;
    }

    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Undo выбранных объектов");
}

void MainWindow::onSetActiveBtnClicked()
{
    setActiveCamRequested();
}

void MainWindow::onComposeBtnClicked()
{
    composeRequested();
}

void MainWindow::onDecomposeBtnClicked()
{
    decomposeRequested();
}

void MainWindow::contextMenuRequested(const QPoint &pos)
{
    const auto rows = selectedRows();
    if (rows.empty())
        return;

    QMenu menu(this);
    auto *deleteAction = menu.addAction("Удалить");
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deleteObjectRequested);
    if (rows.size() > 1)
    {
        auto *composeAction = menu.addAction("Создать композит");
        connect(composeAction, &QAction::triggered, this, &MainWindow::composeRequested);

        bool hasComposite = false;
        for (const int row : rows)
        {
            if (tableWidget->item(row, 2)->text() == "Композит")
            {
                hasComposite = true;
                break;
            }
        }
        if (hasComposite)
        {
            auto *decomposeAction = menu.addAction("Разобрать композиты");
            connect(decomposeAction, &QAction::triggered, this, &MainWindow::decomposeRequested);
        }
    }
    else if (rows.size() == 1)
    {
        const auto type = tableWidget->item(rows.front(), 2)->text();
        if (type == "Камера")
        {
            auto *setActiveAction = menu.addAction("Установить активной");
            connect(setActiveAction, &QAction::triggered, this, &MainWindow::setActiveCamRequested);
        }
        else if (type == "Композит")
        {
            auto *decomposeAction = menu.addAction("Разобрать композит");
            connect(decomposeAction, &QAction::triggered, this, &MainWindow::decomposeRequested);
        }
    }
    menu.exec(tableWidget->viewport()->mapToGlobal(pos));
}

void MainWindow::deleteObjectRequested()
{
    auto rows = selectedRows();
    std::sort(rows.rbegin(), rows.rend());
    for (int row : rows)
    {
        const auto id = tableWidget->item(row, 0)->text().toULongLong();
        const auto type = tableWidget->item(row, 2)->text();
        if (type == "Камера" && id == activeCamId)
            continue;
        if (type == "Камера")
            AppFacade::getInstance()->execute(std::make_shared<RemoveCameraCommand>(id));
        else
            AppFacade::getInstance()->execute(std::make_shared<RemoveModelCommand>(id));
        tableWidget->removeRow(row);
    }
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Удаление выбранных объектов");
}

void MainWindow::setActiveCamRequested()
{
    const auto rows = selectedRows();
    if (rows.size() != 1)
    {
        QMessageBox::information(this, "Камера", "Выберите ровно одну камеру.");
        return;
    }
    const auto type = tableWidget->item(rows.front(), 2)->text();
    if (type != "Камера")
    {
        QMessageBox::information(this, "Камера", "Активной можно сделать только камеру.");
        return;
    }
    try
    {
        const auto id = tableWidget->item(rows.front(), 0)->text().toULongLong();
        AppFacade::getInstance()->execute(std::make_shared<SetActiveCameraCommand>(id));
        activeCamId = id;
        refreshActiveCameraLabel();
        AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
        logOperation("Активная камера: ID " + QString::number(id));
    }
    catch (const std::exception &ex)
    {
        QMessageBox::critical(this, "Камера", ex.what());
    }
}

void MainWindow::composeRequested()
{
    const auto rows = selectedRows();
    if (rows.size() < 2)
    {
        QMessageBox::information(this, "Композит", "Выберите минимум два объекта.");
        return;
    }

    std::vector<size_t> ids;
    for (const int row : rows)
    {
        const auto type = tableWidget->item(row, 2)->text();
        if (type == "Камера")
            continue;
        ids.push_back(static_cast<size_t>(tableWidget->item(row, 0)->text().toULongLong()));
    }

    if (ids.size() < 2)
    {
        QMessageBox::information(this, "Композит",
            "Для композита нужно минимум два некамерных объекта.");
        return;
    }

    const auto idsBefore = collectSceneIds();
    AppFacade::getInstance()->execute(std::make_shared<ComposeModelCommand>(ids));
    const auto addedIds = collectAddedIds(idsBefore);

    auto rowsToRemove = rows;
    std::sort(rowsToRemove.rbegin(), rowsToRemove.rend());
    for (const int row : rowsToRemove)
    {
        const auto type = tableWidget->item(row, 2)->text();
        if (type != "Камера")
            tableWidget->removeRow(row);
    }

    if (addedIds.empty())
    {
        logOperation("Создание композита: не удалось получить ID нового композита");
        return;
    }

    insertRow(addedIds.front(), "Композит", "Композит");
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Создан композит из выбранных объектов");
}

void MainWindow::decomposeRequested()
{
    const auto rows = selectedRows();
    if (rows.empty())
    {
        logOperation("Разбор композита пропущен: ничего не выбрано");
        return;
    }

    std::vector<int> compositeRows;
    for (const int row : rows)
    {
        if (tableWidget->item(row, 2)->text() == "Композит")
            compositeRows.push_back(row);
    }

    if (compositeRows.empty())
    {
        logOperation("Разбор композита пропущен: выберите хотя бы один композит");
        return;
    }

    auto sceneManager = AppFacade::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    if (!sceneManager)
    {
        QMessageBox::critical(this, "Композит", "SceneManager недоступен.");
        return;
    }

    std::sort(compositeRows.rbegin(), compositeRows.rend());
    size_t decomposedCount = 0;
    for (const int row : compositeRows)
    {
        const auto id = static_cast<size_t>(tableWidget->item(row, 0)->text().toULongLong());
        std::vector<size_t> newIds;
        AppFacade::getInstance()->execute(std::make_shared<DecomposeModelCommand>(id, newIds));
        if (newIds.empty())
            continue;

        tableWidget->removeRow(row);
        for (const auto newId : newIds)
        {
            const auto component = sceneManager->getComponent(newId);
            if (!component)
                continue;

            QString type = "Каркас";
            QString name = "Из композита";
            if (component->isComposite())
            {
                type = "Композит";
                name = "Вложенный композит";
            }
            insertRow(newId, name, type);
        }
        ++decomposedCount;
    }

    if (decomposedCount == 0)
    {
        logOperation("Разбор композита: нечего разбирать");
        return;
    }

    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    logOperation("Композит разобран на отдельные объекты");
}

void MainWindow::onHiddenLineCullToggled(bool checked)
{
    (void)checked;
    try
    {
        auto drawManager = AppFacade::getInstance()->getManager<DrawManager>(ManagerId::DRAW);
        if (drawManager && hiddenLineCullCheck)
        {
            drawManager->setRemoveHiddenLines(hiddenLineCullCheck->isChecked());
            AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
        }
    }
    catch (const std::exception &ex)
    {
        QMessageBox::critical(this, "Отрисовка", ex.what());
    }
}

void MainWindow::logOperation(const QString &text)
{
    if (!operationsList)
        return;

    size_t limit = 100;

    auto historyManager = AppFacade::getInstance()->getManager<HistoryManager>(ManagerId::HISTORY);
    if (historyManager)
        limit = historyManager->getHistoryLimit();

    const QString stamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    operationsList->insertItem(0, "[" + stamp + "] " + text);

    while (operationsList->count() > static_cast<int>(limit)) {
        delete operationsList->takeItem(operationsList->count() - 1);
    }
}