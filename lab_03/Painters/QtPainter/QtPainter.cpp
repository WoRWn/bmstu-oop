#include "QtPainter.h"

#include <QColor>
#include <QPen>
#include <QRectF>

#include <algorithm>
#include <cmath>

QtPainter::QtPainter(std::shared_ptr<QGraphicsScene> scene) : scene_(std::move(scene))
{
    if (scene_)
    {
        const QRectF r = scene_->sceneRect();
        sceneWidth = static_cast<size_t>(std::llround(std::max(1.0, r.width())));
        sceneHeight = static_cast<size_t>(std::llround(std::max(1.0, r.height())));
    }
    else
    {
        sceneWidth = 0;
        sceneHeight = 0;
    }
}

void QtPainter::drawLine(const Vertex &vertex1, const Vertex &vertex2)
{
    QPen pen(QColor(220, 220, 220));
    pen.setWidthF(0);
    pen.setCosmetic(true);
    pen.setCapStyle(Qt::FlatCap);
    scene_->addLine(
        vertex1.getX(), vertex1.getY(), vertex2.getX(), vertex2.getY(), pen);
}

void QtPainter::clearScene()
{
    scene_->clear();
}