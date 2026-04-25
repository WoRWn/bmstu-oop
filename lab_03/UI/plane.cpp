#include "plane.h"

#include "CameraCommands.h"
#include "SceneCommands.h"
#include "AppFacade.h"

#include <QMouseEvent>
#include <algorithm>

Plane::Plane(QWidget *parent):
    QGraphicsView(parent)
{
    setMouseTracking(true);
    drawTimer.start();
}

void Plane::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::RightButton)
    {
        lookMode = true;
        pressStarted = event->pos();
        return;
    }
    QGraphicsView::mousePressEvent(event);
    pressStarted = event->pos();
}

void Plane::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::RightButton)
    {
        lookMode = false;
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void Plane::mouseMoveEvent(QMouseEvent *event)
{
    if (!lookMode)
    {
        QGraphicsView::mouseMoveEvent(event);
        pressStarted = event->pos();
        return;
    }

    auto offset = event->pos() - pressStarted;
    if (offset.manhattanLength() == 0)
        return;
    if (drawTimer.elapsed() < 16)
    {
        pressStarted = event->pos();
        return;
    }
    const int dx = std::clamp(offset.x(), -25, 25);
    const int dy = std::clamp(offset.y(), -25, 25);
    constexpr double sensitivity = 0.0050;
    RotationParams params(-static_cast<double>(dy) * sensitivity, -static_cast<double>(dx) * sensitivity, 0.0, 0.0, 0.0, 0.0);

    size_t activeCameraId = 0;
    AppFacade::getInstance()->execute(std::make_shared<GetActiveCameraIdCommand>(activeCameraId));
    auto command = std::make_shared<RotateCameraCommand>(activeCameraId, params);
    AppFacade::getInstance()->execute(command);
    AppFacade::getInstance()->execute(std::make_shared<DrawSceneCommand>());
    drawTimer.restart();

    pressStarted = event->pos();
}
