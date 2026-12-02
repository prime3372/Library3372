// Repository: Library3372
// File: library3372/internal/type_traits/is_modint.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/type_traits/is_modint.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_TYPE_TRAITS_IS_MODINT_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_TYPE_TRAITS_IS_MODINT_HPP_

#include <type_traits>

namespace library3372::internal {

template <typename T> struct is_modint_impl : std::false_type {};

template <typename T> struct is_modint : is_modint_impl<std::remove_cv_t<T>> {};

template <typename T> inline constexpr bool is_modint_v = is_modint<T>::value;

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_TYPE_TRAITS_IS_MODINT_HPP_
