#ifndef BASE_SET_H
#define BASR_SET_H

class BaseSet
{
public:
    BaseSet() noexcept = default;
    explicit BaseSet(const BaseSet &other) noexcept = default;
    explicit BaseSet(BaseSet &&other) noexcept = default;

    virtual ~BaseSet() noexcept = default;

    virtual int Size() const noexcept = 0;
    virtual bool IsEmpty() const noexcept = 0;
    virtual void Clear() noexcept = 0;
protected:
    int size;
};

#endif
