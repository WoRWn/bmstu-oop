#ifndef CONCEPTS_H
#define CONCEPTS_H

#include <concepts>
#include <compare>
#include <ranges>
#include <iterator>
#include <type_traits>

// Конструкторы и присваивание копирования и перемещения
template<typename T>
concept Copyable = std::copyable<T>;

// Сравнение элементов
template<typename T>
concept Ordered = std::totally_ordered<T>;

// Элемент контейнера
template<typename T>
concept ContainerElemType = Copyable<T> && Ordered<T>;

// Конвертируемость
template <typename From, typename To>
concept Convertible = std::convertible_to<From, To>;

// Общий тип
template<typename T, typename U>
concept HasCommon = requires { typename std::common_type_t<T, U>; };

// Итераторы
template<typename It>
concept Iterator = std::input_iterator<It>;

template<typename It, typename T>
concept ConvertibleIterator = Iterator<It> && Convertible<std::iter_value_t<It>, T>;

template<typename S, typename It>
concept Sentinel = std::sentinel_for<S, It>;

// Диапазоны
template<typename R>
concept Range = std::ranges::input_range<R>;

template<typename R, typename T>
concept ConvertibleRange = Range<R> && Convertible<std::ranges::range_value_t<R>, T>;

// Контейнеры
template<typename C>
concept Container = Range<C> && requires(C c) 
{ 
    typename C::value_type;
    typename C::iterator;
    typename C::const_iterator; 

    { c.cbegin() } -> std::same_as<typename C::const_iterator>;
    { c.cend() } -> std::same_as<typename C::const_iterator>;
};

template<typename C, typename T>
concept ConvertibleContainer = Container<C> && Convertible<typename std::remove_reference_t<C>::value_type, T>;

#endif
