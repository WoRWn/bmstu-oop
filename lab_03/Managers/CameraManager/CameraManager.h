#pragma once

#include <memory>

#include "BaseManager.h"
#include "BaseCamera.h"

class CameraManager : public BaseManager
{
private:
    std::shared_ptr<BaseCamera> activeCamera_;
    size_t activeCameraId_ = 0;

    CameraManager() = default;
public:
    static std::shared_ptr<CameraManager> getInstance();

    CameraManager(const CameraManager &other) = delete;
    CameraManager &operator=(const CameraManager &other) = delete;

    ~CameraManager() = default;

    std::shared_ptr<BaseCamera> getActiveCamera() const;
    size_t getActiveCameraId() const noexcept;
    void setActiveCamera(size_t id);
};