#pragma once

class BaseSet
{
public:
    BaseSet() noexcept = default;
    explicit BaseSet(const BaseSet &other) noexcept = default;
    BaseSet(BaseSet &&other) noexcept = default;

    virtual ~BaseSet() noexcept = default;

    virtual int size() const noexcept = 0;
    virtual bool IsEmpty() const noexcept = 0;
    virtual void Clear() noexcept = 0;
protected:
    int set_size;
};
