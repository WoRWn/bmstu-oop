#ifndef SET_H
#define SET_H
#include "const_iterator.h"
#include "base_set.h"
#include <initializer_list>
#include <ranges>
#include <compare>
#include "concepts.h"

template<ContainerElemType T>
class Set final : public BaseSet
{
public:
    // Алиасы
    using value_type = T;
    using size_type = int;
    using const_iterator = ConstIterator<T>;

    // Констуркторы без шаблонов
    Set() noexcept;

    Set(size_type arr_size, const T* array);

    Set(const Set<T> &other);

    Set(Set<T> &&other) noexcept;

    explicit Set(std::initializer_list<T> list);

    // Конструкторы с шаблонами
    template<Convertible<T> U>
    Set(size_type arr_size, const U* array);

    template<Convertible<T> U>
    Set(const Set<U> &other);

    template<Convertible<T> U>
    Set(Set<U> &&other) noexcept;

    template<Convertible<T> U>
    explicit Set(std::initializer_list<U> list);

    // Конструкторы от диапазона
    template<ConvertibleRange<T> R>
    Set(const R &range);

    template<ConvertibleRange<T> R>
    Set(R&& range);

    // Конструкторы от контейнера
    template<ConvertibleContainer<T> C>
    Set(const C &container);

    template<ConvertibleContainer<T> C>
    Set(C &&container);

    // Конструкторы от итератора
    template<ConvertibleIterator<T> It, Sentinel<It> S>
    Set(const It &begin, const S &end);

    // Деструктор 
    ~Set() noexcept = default;

    // Операторы присваивания
    Set<T> &operator=(const Set &other);

    Set<T> &operator=(Set &&other) noexcept;

    Set<T> &operator=(std::initializer_list<T> list);

    // Операторы присваивания c шаблоном
    template<Convertible<T> U>
    Set<T> &operator=(const Set<U> &other);

    template<Convertible<T> U>
    Set<T> &operator=(Set<U> &&other) noexcept;

    template<Convertible<T> U>
    Set<T> &operator=(std::initializer_list<U> list);

    // Операторы присваивания диапазона с шаблоном
    template<ConvertibleRange<T> R>
    Set<T> &operator=(const R &range);

    template<ConvertibleRange<T> R>
    Set<T> &operator=(R &&range);

    // Операторы присваивания контейнера с шаблоном
    template<ConvertibleContainer<T> C>
    Set<T> &operator=(const C &container);

    template<ConvertibleContainer<T> C>
    Set<T> &operator=(C &&other);

    // Размер
    size_type Size() const noexcept override;
     
    // Проверка на пустоту
    bool IsEmpty() const noexcept override;

    // Очистка
    void Clear() noexcept override;

    void operator!() noexcept;

    // Проверка на наличие элемента
    template<Convertible<T> U>
    bool Contains(const U &value) const noexcept;

    // Добавление элемента
    template<Convertible<T> U>
    void Add(const U &value) noexcept;

    template<Convertible<T> U>
    Set<T> operator+=(const U &value) noexcept;

    template<Convertible<T> U>
    void operator+(const U &value) noexcept;

    // Удаление элемента
    template<Convertible<T> U>
    void Erase(const U &value) noexcept;

    template<Convertible<T> U>
    Set<T> operator-=(const U &value) noexcept;

    template<Convertible<T> U>
    void operator-(const U &value) noexcept;

    // Объединение
    template<Convertible<T> U>
    Set<T> Union(const Set<U> &other);

    template<Convertible<T> U>
    Set<T> &operator|=(const Set<U> &other) noexcept;

    template<Convertible<T> U>
    Set<T> &operator+=(const Set<U> &other) noexcept;

    template<HasCommon<T> U>
    Set<std::common_type_t<T, U>> operator|(const Set<U> &other) noexcept;

    template<HasCommon<T> U>
    Set<std::common_type_t<T, U>> operator+(const Set<U> &other) noexcept;

    // Пересечение
    template<Convertible<T> U>
    Set<T> Intersection(const Set<U> &other);

    template<Convertible<T> U>
    Set<T> &operator&=(const Set<U> &other) noexcept;

    template<Convertible<T> U>  
    Set<T> &operator*=(const Set<U> &other) noexcept;

    template<HasCommon<T> U>
    Set<std::common_type_t<T, U>> operator&(const Set<U> &other) noexcept;

    template<HasCommon<T> U>
    Set<std::common_type_t<T, U>> operator*(const Set<U> &other) noexcept;

    // Разность
    template<Convertible<T> U>
    Set<T> Difference(const Set<U> &other);

    template<Convertible<T> U>
    Set<T> &operator-=(const Set<U> &other) noexcept;

    template<HasCommon<T> U>
    Set<std::common_type_t<T, U>> operator-(const Set<U> &other) noexcept;

    // Симметрическая разность
    template<Convertible<T> U>
    Set<T> SymmetricDifference(const Set<U> &other);

    template<Convertible<T> U>
    Set<T> &operator^=(const Set<U> &other) noexcept;    

    template<HasCommon<T> U>
    Set<std::common_type_t<T, U>> operator^(const Set<U> &other) noexcept;

    // Сравнение
    template<Convertible<T> U>
    bool operator==(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    std::strong_ordering operator<=>(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsEqual(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsNotEqual(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsLess(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsGreater(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsLessOrEqual(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsGreaterOrEqual(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsSubSetOf(const Set<U> &other) const noexcept;

    template<Convertible<T> U>
    bool IsSuperSetOf(const Set<U> &other)  const noexcept;

    // Итераторы
    const_iterator begin() const noexcept;

    const_iterator end() const noexcept;

    const_iterator cbegin() const noexcept;

    const_iterator cend() const noexcept;

    std::reverse_iterator<const_iterator> rbegin() const noexcept;

    std::reverse_iterator<const_iterator> rend() const noexcept;

    std::reverse_iterator<const_iterator> crbegin() const noexcept; 

    std::reverse_iterator<const_iterator> crend() const noexcept;

private:
    std::shared_ptr<T[]> data;
    int capacity;

    void resize(size_type new_capacity) noexcept;

    std::shared_ptr<T[]> alloc_array(size_type capacity);

    template<Convertible<T> U>
    int lower_bound(const U &value) const noexcept;

    template<Convertible<T> U>
    void push_back(const U &value) noexcept;
};

#include "set.hpp"

static_assert(std::ranges::contiguous_range<Set<int>>);

#endif
