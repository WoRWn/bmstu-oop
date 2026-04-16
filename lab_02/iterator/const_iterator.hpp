#pragma once
#include "const_iterator.h"
#include "iterator_errors.h"
#include "concepts.h"

template<ContainerElemType T>
ConstIterator<T>::ConstIterator() noexcept {}

template<ContainerElemType T>
ConstIterator<T>::ConstIterator(std::shared_ptr<T[]> data_ptr, int idx, int sz) noexcept : container_ptr(data_ptr) 
{
    container_index = idx;
    container_size = sz;
}

template<ContainerElemType T>
void ConstIterator<T>::IsContainerValid() const 
{
    if (container_ptr.expired())
        throw ExpiredDataError(__FILE__, typeid(*this).name(), __func__, __LINE__);
}

template<ContainerElemType T>
typename ConstIterator<T>::reference ConstIterator<T>::operator*() const 
{
    IsContainerValid();

    auto data = container_ptr.lock();
    return data[container_index];
}

template<ContainerElemType T>
typename ConstIterator<T>::pointer ConstIterator<T>::operator->() const
{
    return &(**this);
} 

template<ContainerElemType T>
ConstIterator<T>& ConstIterator<T>::operator++() noexcept
{
    ++container_index;
    return *this;
}

template<ContainerElemType T>
ConstIterator<T> ConstIterator<T>::operator++(int) noexcept
{
    ConstIterator tmp = *this;
    ++(*this);
    return tmp;
}

template<ContainerElemType T>
ConstIterator<T>& ConstIterator<T>::operator--() noexcept
{
    --container_index;
    return *this;
}

template<ContainerElemType T>
ConstIterator<T> ConstIterator<T>::operator--(int) noexcept
{
    ConstIterator tmp = *this;
    --(*this);
    return tmp;
}

template<ContainerElemType T>
ConstIterator<T> ConstIterator<T>::operator+(difference_type n) const noexcept
{
    ConstIterator tmp = *this;
    tmp += n;
    return tmp;
}

template<ContainerElemType T>
ConstIterator<T> operator+(typename ConstIterator<T>::difference_type n, const ConstIterator<T> &it) noexcept
{
    it += n;
    return it;
}


template<ContainerElemType T>
ConstIterator<T> ConstIterator<T>::operator-(difference_type n) const noexcept
{
    ConstIterator tmp = *this;
    tmp -= n;
    return tmp;
}

template<ContainerElemType T>
ConstIterator<T>& ConstIterator<T>::operator+=(difference_type n) noexcept
{
    container_index += n;
    return *this;
}

template<ContainerElemType T>
ConstIterator<T>& ConstIterator<T>::operator-=(difference_type n) noexcept
{
    container_index -= n;
    return *this;
}

template<ContainerElemType T>
typename ConstIterator<T>::reference ConstIterator<T>::operator[](difference_type n) const 
{
    IsContainerValid();

    auto data = container_ptr.lock(); 
    return data[container_index + n];
}

template<ContainerElemType T>
typename ConstIterator<T>::difference_type ConstIterator<T>::operator-(const ConstIterator& other) const noexcept
{
    return container_index - other.container_index;
}

template<ContainerElemType T>
std::strong_ordering ConstIterator<T>::operator<=>(const ConstIterator<T> &other) const noexcept
{
    return container_index <=> other.container_index;
}

template<ContainerElemType T>
bool ConstIterator<T>::operator==(const ConstIterator<T> &other) const noexcept
{
    return container_ptr.lock() == other.container_ptr.lock() && container_index == other.container_index;
}

template<ContainerElemType T>
ConstIterator<T>::operator bool() const noexcept
{
    return !container_ptr.expired();
}
