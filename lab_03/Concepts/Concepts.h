#pragma once

#include <concepts>

template<typename From, typename To>
concept ConvertibleTo = std::convertible_to<From, To>;

template<typename Derived, typename Base>
concept Derivative = std::is_abstract_v<Base> && std::is_base_of_v<Base, Derived>;

template<typename Type>
concept NotAbstract = !std::is_abstract_v<Type>;

template<typename Type>
concept DefaultConstructible = std::is_default_constructible_v<Type>;