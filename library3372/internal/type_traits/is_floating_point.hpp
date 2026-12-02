// Repository: Library3372
// File: library3372/internal/type_traits/is_floating_point.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/type_traits/is_floating_point.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_TYPE_TRAITS_IS_FLOATING_POINT_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_TYPE_TRAITS_IS_FLOATING_POINT_HPP_

#include <concepts>
#include <type_traits>

namespace library3372::internal {

template <typename T>
struct is_floating_point
    : std::bool_constant<std::floating_point<T> ||
                         std::same_as<std::remove_cv_t<T>, __float128>> {};

template <typename T>
inline constexpr bool is_floating_point_v = is_floating_point<T>::value;

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_TYPE_TRAITS_IS_FLOATING_POINT_HPP_
