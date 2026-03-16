#ifndef CONST_ITERATOR_H
#define CONST_ITERATOR_H

#include <memory>
#include <compare>
#include <iterator>
#include "base_iterator.h"
#include "concepts.h"

template<ContainerElemType T>
class Set;

template<ContainerElemType T>
class ConstIterator : public BaseIterator
{
public:
    // Алиасы
    using iterator_category = std::random_access_iterator_tag;
    using value_type = const T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&; 

    using element_type = const T;
    using iterator_concept = std::contiguous_iterator_tag;

    // Конструкторы
    ConstIterator() noexcept;
    ConstIterator(const ConstIterator<T> &other) noexcept = default;
    ConstIterator(ConstIterator<T> &&other) noexcept = default;

    // Деструктор
    ~ConstIterator() noexcept override = default;

    // Операторы присваивания
    ConstIterator& operator=(const ConstIterator&) noexcept = default;
    ConstIterator& operator=(ConstIterator&&) noexcept = default;

    // Операторы доступа
    reference operator*() const;
    pointer operator->() const noexcept;
    reference operator[](difference_type n) const;

    // Операторы увеличения индекса
    ConstIterator<T> &operator++() noexcept;
    ConstIterator<T> operator++(int) noexcept;
    ConstIterator& operator+=(difference_type n) noexcept;
    ConstIterator<T> operator+(difference_type n) const noexcept;

    // Операторы уменьшения индекса
    ConstIterator<T> &operator--() noexcept;
    ConstIterator<T> operator--(int) noexcept;
    ConstIterator& operator-=(difference_type n) noexcept;
    ConstIterator<T> operator-(difference_type n) const noexcept;
    difference_type operator-(const ConstIterator& other) const noexcept;

    // Операторы сравнения
    std::partial_ordering operator<=>(const ConstIterator<T> &other) const noexcept;
    bool operator==(const ConstIterator<T> &other) const noexcept;

private:
    std::weak_ptr<T[]> container_ptr;

    void IsContainerValid() const;

    friend class Set<T>;
    explicit ConstIterator(std::shared_ptr<T[]>, int index, int size) noexcept; 
};

template<typename T>
ConstIterator<T> operator+(typename ConstIterator<T>::difference_type n, const ConstIterator<T> &it) noexcept;

#include "const_iterator.hpp"

static_assert(std::contiguous_iterator<ConstIterator<int>>);

#endif
