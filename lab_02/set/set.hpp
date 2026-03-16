#include "set_errors.h"
#include <algorithm>

#define INIT_SET_CAPACITY 1
#define SET_CAPACITY_GROWTH_FACTOR 2

template<ContainerElemType T>
Set<T>::Set() noexcept : data(nullptr), capacity(0)
{
    size = 0;
}

template<ContainerElemType T>
Set<T>::Set(typename Set<T>::size_type arr_size, const T* array)
{
    if (!array)
        throw InvalidArrayPointerError(__FILE__, typeid(*this).name(), __func__, __LINE__);

    size = 0;
    data = alloc_array(arr_size);

    std::ranges::for_each(array, array + arr_size, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
Set<T>::Set(const Set<T> &other) : capacity(other.capacity)
{
    data = alloc_array(other.capacity);

    size = other.size;
    std::ranges::copy(other.begin(), other.end(), data.get());
}   

template<ContainerElemType T>
Set<T>::Set(Set<T> &&other) noexcept : data(std::move(other.data)), capacity(other.capacity)
{
    size = other.size;
    other.size = 0;
    other.capacity = 0;
}

template<ContainerElemType T>
Set<T>::Set(std::initializer_list<T> list) : capacity(list.size())
{
    size = 0;
    data = alloc_array(list.size());

    std::ranges::for_each(list, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T>::Set(typename Set<T>::size_type arr_size, const U* array)
{
    if (!array)
        throw InvalidArrayPointerError(__FILE__, typeid(*this).name(), __func__, __LINE__);

    size = 0;
    data = alloc_array(arr_size);

    std::ranges::for_each(array, array + arr_size, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T>::Set(const Set<U> &other) : capacity(other.capacity)
{
    data = alloc_array(other.capacity);

    size = other.size;
    std::ranges::copy(other.begin(), other.end(), data.get());
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T>::Set(Set<U> &&other) noexcept : data(std::move(other.data)), capacity(other.capacity)
{
    size = other.size;
    other.size = 0;
    other.capacity = 0;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T>::Set(std::initializer_list<U> list) : capacity(list.size())
{
    size = 0;
    data = alloc_array(list.size());

    std::ranges::for_each(list, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<ConvertibleRange<T> R>
Set<T>::Set(const R &range)
{
    size = 0;
    capacity = std::distance(range);
    data = alloc_array(capacity);

    std::ranges::for_each(range, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<ConvertibleRange<T> R>
Set<T>::Set(R &&range)
{
    size = 0;
    capacity = std::distance(range.begin(), range.end());
    data = alloc_array(capacity);

    std::ranges::for_each(range, [this](auto &&val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<ConvertibleContainer<T> C>
Set<T>::Set(const C &container)
{
    size = 0;
    capacity = container.size();
    data = alloc_array(capacity);

    std::ranges::for_each(container, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<ConvertibleContainer<T> C>
Set<T>::Set(C &&container)
{
    size = 0;
    capacity = container.size();
    data = alloc_array(capacity);

    std::ranges::for_each(container, [this](auto &&val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
template<ConvertibleIterator<T> It, Sentinel<It> S>
Set<T>::Set(const It &begin, const S &end)
{
    size = 0;
    capacity = std::distance(begin, end);
    data = alloc_array(capacity);

    std::ranges::for_each(begin, end, [this](const auto &val)
    {
        Add(val);
    });
}

template<ContainerElemType T>
Set<T> &Set<T>::operator=(const Set &other)
{
    if (this != &other)
    {
        auto new_data = alloc_array(other.capacity);
        
        std::ranges::copy(other.begin(), other.end(), new_data.get());

        data = new_data;
        size = other.size;
        capacity = other.capacity;
    }
    return *this;
}

template<ContainerElemType T>
Set<T> &Set<T>::operator=(Set &&other) noexcept
{
    if (this != &other)
    {
        data = std::move(other.data);
        size = other.size;
        capacity = other.capacity;

        other.size = 0;
        other.capacity = 0;
    }
    return *this;
}

template<ContainerElemType T>
Set<T> &Set<T>::operator=(std::initializer_list<T> list)
{
    size = 0;
    std::ranges::for_each(list, [this](const auto &val)
    {
        Add(val);
    });
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator=(const Set<U> &other)
{
    auto new_data = alloc_array(other.capacity);

    std::ranges::copy(other.begin(), other.end(), new_data.get());

    data = new_data;
    size = other.size;
    capacity = other.capacity;
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator=(Set<U> &&other) noexcept
{
    if (!std::is_same_v<T, U>)
    {
        Set<T> tmp;
        tmp = other;
        *this = std::move(tmp);
    }
    else
        *this = std::move(static_cast<Set<T>>(other));

    other.Clear();
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator=(std::initializer_list<U> list)
{
    size = 0;
    std::ranges::for_each(list, [this](const auto &val)
    {
        Add(val);
    });
    return *this;
}

template<ContainerElemType T>
template<ConvertibleRange<T> R>
Set<T> &Set<T>::operator=(const R &range)
{
    size = 0;
    std::ranges::for_each(range, [this](const auto &val)
    {
        Add(val);
    });

    return *this;
}

template<ContainerElemType T>
template<ConvertibleRange<T> R>
Set<T> &Set<T>::operator=(R &&range)
{
    size = 0;
    std::ranges::for_each(range, [this](auto &&val)
    {
        Add(val);
    });

    return *this;
}

template<ContainerElemType T>
template<ConvertibleContainer<T> C>
Set<T> &Set<T>::operator=(const C &container)
{
    size = 0;
    std::ranges::for_each(container, [this](const auto &val)
    {
        Add(val);
    });
    
    return *this;
}

template<ContainerElemType T>
template<ConvertibleContainer<T> C>
Set<T> &Set<T>::operator=(C &&container)
{
    size = 0;
    std::ranges::for_each(container, [this](auto &&val)
    {
        Add(val);
    });
    return *this;
}

template<ContainerElemType T>
typename Set<T>::size_type Set<T>::Size() const noexcept
{
    return size;
}

template<ContainerElemType T>
bool Set<T>::IsEmpty() const noexcept
{
    return size == 0;
}

template<ContainerElemType T>
void Set<T>::Clear() noexcept
{
    size = 0;
}

template<ContainerElemType T>
void Set<T>::operator!() noexcept
{
    size = 0;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::Contains(const U &value) const noexcept
{
    int pos = lower_bound(value);

    return pos < size && data[pos] == value;
}

template<ContainerElemType T>
template<Convertible<T> U>
void Set<T>::Add(const U &value) noexcept
{
    T val = static_cast<T>(value);

    int pos = lower_bound(val);
    if (pos < size && data[pos] == val)
        return;

    if (size == capacity)
        resize(capacity == 0 ? INIT_SET_CAPACITY : capacity * SET_CAPACITY_GROWTH_FACTOR);
    
    std::ranges::move_backward(data.get() + pos, data.get() + size, data.get() + size + 1);
    data[pos] = val;
    ++size;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> Set<T>::operator+=(const U &value) noexcept
{
    Add(value);
    return *this;
}

template<ContainerElemType T>
template<Convertible <T> U>
void Set<T>::operator+(const U &value) noexcept
{
    Add(value);
}

template<ContainerElemType T>
template<Convertible<T> U>
void Set<T>::Erase(const U& value) noexcept
{
    int pos = lower_bound(value);

    if (pos >= size || data[pos] != value)
        return;

    std::ranges::move(data.get() + pos + 1, data.get() + size, data.get() + pos);

    size--;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> Set<T>::operator-=(const U &value) noexcept
{
    Erase(value);
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
void Set<T>::operator-(const U &value) noexcept
{
    Erase(value);
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> Set<T>::Union(const Set<U> &other) 
{
    if (other.IsEmpty())
        return *this;
    
    if (IsEmpty())
        return Set<T>(other);

    auto max_size = size + other.Size();
    auto new_data = alloc_array(max_size);

    auto result = std::ranges::set_union(begin(), end(), other.begin(), other.end(), new_data.get());

    auto real_size = std::ranges::distance(new_data.get(), result.out);

    Set<T> res;
    res.data = std::move(new_data);
    res.size = real_size;
    res.capacity = max_size;

    return res;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator|=(const Set<U> &other) noexcept
{
    *this = Union(other);
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator+=(const Set<U> &other) noexcept
{
    *this = Union(other);
    return *this;
}

template<ContainerElemType T>
template<HasCommon<T> U>
Set<std::common_type_t<T, U>> Set<T>::operator|(const Set<U> &other) noexcept
{
    return Union(other);
}

template<ContainerElemType T>
template<HasCommon<T> U>
Set<std::common_type_t<T, U>> Set<T>::operator+(const Set<U> &other) noexcept
{
    return Union(other);
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> Set<T>::Intersection(const Set<U> &other)
{
    if (IsEmpty() || other.IsEmpty())
        return Set<T>();

    auto max_size = std::min(size, other.Size());
    auto new_data = alloc_array(max_size);

    auto result = std::ranges::set_intersection(begin(), end(), other.begin(), other.end(), new_data.get());

    auto real_size = std::ranges::distance(new_data.get(), result.out);

    Set<T> res;
    res.data = std::move(new_data);
    res.size = real_size;
    res.capacity = max_size;

    return res;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator&=(const Set<U> &other) noexcept
{
    *this = Intersection(other);
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator*=(const Set<U> &other) noexcept
{
    *this = Intersection(other);
    return *this;
}

template<ContainerElemType T>
template<HasCommon<T> U>
Set<std::common_type_t<T, U>> Set<T>::operator&(const Set<U> &other) noexcept
{
    return Intersection(other);
}

template<ContainerElemType T>
template<HasCommon<T> U>
Set<std::common_type_t<T, U>> Set<T>::operator*(const Set<U> &other) noexcept
{
    return Intersection(other);
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> Set<T>::Difference(const Set<U> &other) 
{
    if (other.IsEmpty())
        return *this;
    
    if (IsEmpty())
        return Set<T>();

    auto max_size = size;
    auto new_data = alloc_array(max_size);

    auto result = std::ranges::set_difference(begin(), end(), other.begin(), other.end(), new_data.get());

    auto real_size = std::ranges::distance(new_data.get(), result.out);

    Set<T> res;
    res.data = std::move(new_data);
    res.size = real_size;
    res.capacity = max_size;

    return res;
}

template<ContainerElemType T>
template<HasCommon<T> U>
Set<std::common_type_t<T, U>> Set<T>::operator-(const Set<U> &other) noexcept
{
    return Difference(other);
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator-=(const Set<U> &other) noexcept
{
    *this = Difference(other);
    return *this;
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T>Set<T>::SymmetricDifference(const Set<U> &other) 
{
    if (other.IsEmpty())
        return *this;
    
    if (IsEmpty())
        return Set<T>(other);

    auto max_size = size + other.Size();
    auto new_data = alloc_array(max_size);

    auto result = std::ranges::set_symmetric_difference(begin(), end(), other.begin(), other.end(), new_data.get());

    auto real_size = std::ranges::distance(new_data.get(), result.out);

    Set<T> res;
    res.data = std::move(new_data);
    res.size = real_size;
    res.capacity = max_size;

    return res;
}

template<ContainerElemType T>
template<HasCommon<T> U>
Set<std::common_type_t<T, U>> Set<T>::operator^(const Set<U> &other) noexcept
{
    return SymmetricDifference(other);
}

template<ContainerElemType T>
template<Convertible<T> U>
Set<T> &Set<T>::operator^=(const Set<U> &other) noexcept
{
    *this = SymmetricDifference(other);
    return *this;
} 

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::operator==(const Set<U> &other) const noexcept
{
    if (size != other.size)
        return false;

    return std::ranges::equal(*this, other);
}

template<ContainerElemType T>
template<Convertible<T> U>
std::strong_ordering Set<T>::operator<=>(const Set<U> &other) const noexcept
{
    return std::lexicographical_compare_three_way(begin(), end(), other.begin(), other.end());
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsEqual(const Set<U> &other) const noexcept
{
    return *this == other;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsNotEqual(const Set<U> &other) const noexcept
{
    return *this != other;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsLess(const Set<U> &other) const noexcept
{
    return *this < other;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsGreater(const Set<U> &other) const noexcept
{
    return *this > other;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsLessOrEqual(const Set<U> &other) const noexcept
{
    return *this <= other;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsGreaterOrEqual(const Set<U> &other) const noexcept
{
    return *this >= other;
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsSubSetOf(const Set<U> &other) const noexcept
{
    return std::ranges::includes(other, *this);
}

template<ContainerElemType T>
template<Convertible<T> U>
bool Set<T>::IsSuperSetOf(const Set<U> &other) const noexcept
{
    return std::ranges::includes(*this, other);
}

template<ContainerElemType T>
typename Set<T>::const_iterator Set<T>::begin() const noexcept
{
    return typename Set<T>::const_iterator(data, 0, size);
}

template<ContainerElemType T>
typename Set<T>::const_iterator Set<T>::end() const noexcept
{
    return begin() + size;
}


template<ContainerElemType T>
typename Set<T>::const_iterator Set<T>::cbegin() const noexcept
{
    return begin();
}

template<ContainerElemType T>
typename Set<T>::const_iterator Set<T>::cend() const noexcept
{
    return end();
}

template<ContainerElemType T>
std::reverse_iterator<typename Set<T>::const_iterator> Set<T>::rbegin() const noexcept
{
    return std::reverse_iterator(end());
}

template<ContainerElemType T>
std::reverse_iterator<typename Set<T>::const_iterator> Set<T>::rend() const noexcept
{
    return std::reverse_iterator(begin());
}

template<ContainerElemType T>
std::reverse_iterator<typename Set<T>::const_iterator> Set<T>::crbegin() const noexcept
{
    return rbegin();
}

template<ContainerElemType T>
std::reverse_iterator<typename Set<T>::const_iterator> Set<T>::crend() const noexcept
{
    return rend();
}

template<ContainerElemType T>
void Set<T>::resize(typename Set<T>::size_type new_capacity) noexcept
{
    if (new_capacity <= capacity)
        return;

    std::shared_ptr<T[]> new_data = alloc_array(new_capacity);

    std::ranges::copy(begin(), end(), new_data.get());

    data = new_data;
    capacity = new_capacity;
}

template<ContainerElemType T>
std::shared_ptr<T[]> Set<T>::alloc_array(typename Set<T>::size_type capacity)
{
    if (capacity <= 0)
        throw InvalidSizeError(__FILE__, typeid(*this).name(), __func__, __LINE__);

    try
    {
        auto data_ptr = std::make_shared<T[]>((capacity <= 0) ? INIT_SET_CAPACITY : capacity);
        return data_ptr;
    }
    catch(const std::bad_alloc&)
    {
        throw MemoryError(__FILE__, typeid(*this).name(), __func__, __LINE__);
    }
    
}

template<ContainerElemType T>
template<Convertible<T> U>
void Set<T>::push_back(const U &value) noexcept
{
    if (size == capacity)
        resize(capacity == 0 ? INIT_SET_CAPACITY : capacity * SET_CAPACITY_GROWTH_FACTOR);
    
    data[size] = value;
    ++size;
}

template<ContainerElemType T>
template<Convertible<T> U>
int Set<T>::lower_bound(const U &value) const noexcept
{
    int left = 0;
    int right = size;
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (data[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

template<ContainerElemType T>
std::ostream &operator<<(std::ostream &os, const Set<T> &set)
{
    os << "{ ";
    std::ranges::copy(set, std::ostream_iterator<T>(os, " "));
    os << "}";
    return os;
}
