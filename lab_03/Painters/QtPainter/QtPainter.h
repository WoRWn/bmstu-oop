#pragma once

#include <QGraphicsScene>
#include <memory>

#include "BasePainter.h"

class QtPainter final : public BasePainter
{
private:
    std::shared_ptr<QGraphicsScene> scene_;
public:
    QtPainter() = delete;
    explicit QtPainter(std::shared_ptr<QGraphicsScene> scene);

    ~QtPainter() noexcept override = default;

    void drawLine(const Vertex &vertex1, const Vertex &vertex2) override;

    void clearScene() override;
};