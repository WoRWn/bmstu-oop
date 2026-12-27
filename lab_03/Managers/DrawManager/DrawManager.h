#pragma once

#include <memory>

#include <BaseManager.h>
#include "BasePainter.h"

class DrawManager : public BaseManager
{
private:
    std::shared_ptr<BasePainter> painter_;
    bool removeHiddenLines_ = true;

    DrawManager() = default;
public:
    static std::shared_ptr<DrawManager> getInstance();

    DrawManager(const DrawManager &other) = delete;
    DrawManager &operator=(const DrawManager &other) = delete;

    ~DrawManager() = default;

    void setPainter(std::shared_ptr<BasePainter> painter);

    void setRemoveHiddenLines(bool on) noexcept { removeHiddenLines_ = on; }
    bool getRemoveHiddenLines() const noexcept { return removeHiddenLines_; }

    void draw();
};