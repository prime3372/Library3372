// Repository: Library3372
// File: library3372/internal/algebra/abelian_group.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/algebra/abelian_group.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_ALGEBRA_ABELIAN_GROUP_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_ALGEBRA_ABELIAN_GROUP_HPP_

#include <array>
#include <concepts>
#include <tuple>
#include <type_traits>
#include <utility>

#include "library3372/internal/type_traits/is_floating_point.hpp"
#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/internal/type_traits/is_modint.hpp"
#include "library3372/internal/type_traits/to_unsigned.hpp"

namespace library3372::internal {

template <typename T>
struct is_exact_additive_scalar
    : std::bool_constant<std::is_object_v<T> && !std::is_const_v<T> &&
                         !std::is_volatile_v<T> && !std::same_as<T, bool> &&
                         (is_integer_v<T> || is_modint_v<T>)> {};

template <typename T, bool AllowFloat>
struct is_abelian_group : std::false_type {};

template <typename T, bool AllowFloat>
inline constexpr bool is_abelian_group_v =
    is_abelian_group<T, AllowFloat>::value;

template <typename T, bool AllowFloat>
  requires(is_exact_additive_scalar<T>::value ||
           (AllowFloat && std::is_object_v<T> && !std::is_const_v<T> &&
            !std::is_volatile_v<T> && is_floating_point_v<T>))
struct is_abelian_group<T, AllowFloat> : std::true_type {};

template <typename T1, typename T2, bool AllowFloat>
  requires(is_abelian_group_v<T1, AllowFloat> &&
           is_abelian_group_v<T2, AllowFloat>)
struct is_abelian_group<std::pair<T1, T2>, AllowFloat> : std::true_type {};

template <typename... Ts, bool AllowFloat>
  requires(is_abelian_group_v<Ts, AllowFloat> && ...)
struct is_abelian_group<std::tuple<Ts...>, AllowFloat> : std::true_type {};

template <typename T, decltype(sizeof(0)) N, bool AllowFloat>
  requires(is_abelian_group_v<T, AllowFloat>)
struct is_abelian_group<std::array<T, N>, AllowFloat> : std::true_type {};

template <typename T>
concept AbelianGroup = is_abelian_group_v<T, true>;

template <typename T>
concept ExactAbelianGroup = is_abelian_group_v<T, false>;

template <typename T> struct is_tuple_like : std::false_type {};

template <typename T1, typename T2>
struct is_tuple_like<std::pair<T1, T2>> : std::true_type {};

template <typename... Ts>
struct is_tuple_like<std::tuple<Ts...>> : std::true_type {};

template <typename T, decltype(sizeof(0)) N>
struct is_tuple_like<std::array<T, N>> : std::true_type {};

template <typename T> struct abelian_storage {
  using type = to_unsigned_t<T>;
};

template <typename T1, typename T2> struct abelian_storage<std::pair<T1, T2>> {
  using type = std::pair<typename abelian_storage<T1>::type,
                         typename abelian_storage<T2>::type>;
};

template <typename... Ts> struct abelian_storage<std::tuple<Ts...>> {
  using type = std::tuple<typename abelian_storage<Ts>::type...>;
};

template <typename T, decltype(sizeof(0)) N>
struct abelian_storage<std::array<T, N>> {
  using type = std::array<typename abelian_storage<T>::type, N>;
};

template <typename T>
  requires AbelianGroup<T>
struct AbelianGroupAdapter {
  using Storage = typename abelian_storage<T>::type;

  static Storage to_storage(const T& x) {
    if constexpr (is_tuple_like<T>::value) {
      return to_storage_tuple(x,
                              std::make_index_sequence<std::tuple_size_v<T>>{});
    } else if constexpr (std::same_as<T, Storage>) {
      return x;
    } else {
      return (Storage)x;
    }
  }

  static T from_storage(const Storage& s) {
    if constexpr (is_tuple_like<T>::value) {
      return from_storage_tuple(
          s, std::make_index_sequence<std::tuple_size_v<T>>{});
    } else if constexpr (std::same_as<T, Storage>) {
      return s;
    } else {
      return (T)s;
    }
  }

  static void add_assign(Storage& a, const Storage& b) {
    if constexpr (is_tuple_like<T>::value) {
      add_assign_tuple(a, b, std::make_index_sequence<std::tuple_size_v<T>>{});
    } else if constexpr (sizeof(Storage) < sizeof(int) &&
                         is_integer_v<Storage>) {
      a = (Storage)(a + b);
    } else {
      a += b;
    }
  }

  static void sub_assign(Storage& a, const Storage& b) {
    if constexpr (is_tuple_like<T>::value) {
      sub_assign_tuple(a, b, std::make_index_sequence<std::tuple_size_v<T>>{});
    } else if constexpr (sizeof(Storage) < sizeof(int) &&
                         is_integer_v<Storage>) {
      a = (Storage)(a - b);
    } else {
      a -= b;
    }
  }

  static Storage add_val(Storage a, const Storage& b) {
    add_assign(a, b);
    return a;
  }

  static Storage sub_val(Storage a, const Storage& b) {
    sub_assign(a, b);
    return a;
  }

  static Storage neg_val(const Storage& a) { return sub_val(Storage{}, a); }

  static Storage mul_int(int k, Storage x) {
    if constexpr (is_tuple_like<T>::value) {
      mul_int_tuple(k, x, std::make_index_sequence<std::tuple_size_v<T>>{});
      return x;
    } else if constexpr (is_integer_v<Storage>) {
      if constexpr (sizeof(Storage) < sizeof(int)) {
        return (Storage)((unsigned int)x * (unsigned int)k);
      } else {
        return x * (Storage)k;
      }
    } else if constexpr (is_floating_point_v<Storage>) {
      x *= (Storage)k;
      return x;
    } else {
      x *= k;
      return x;
    }
  }

 private:
  template <decltype(sizeof(0))... Is>
  static Storage to_storage_tuple([[maybe_unused]] const T& x,
                                  std::index_sequence<Is...>) {
    return Storage{AbelianGroupAdapter<std::tuple_element_t<Is, T>>::to_storage(
        std::get<Is>(x))...};
  }

  template <decltype(sizeof(0))... Is>
  static T from_storage_tuple([[maybe_unused]] const Storage& s,
                              std::index_sequence<Is...>) {
    return T{AbelianGroupAdapter<std::tuple_element_t<Is, T>>::from_storage(
        std::get<Is>(s))...};
  }

  template <decltype(sizeof(0))... Is>
  static void add_assign_tuple([[maybe_unused]] Storage& a,
                               [[maybe_unused]] const Storage& b,
                               std::index_sequence<Is...>) {
    (AbelianGroupAdapter<std::tuple_element_t<Is, T>>::add_assign(
         std::get<Is>(a), std::get<Is>(b)),
     ...);
  }

  template <decltype(sizeof(0))... Is>
  static void sub_assign_tuple([[maybe_unused]] Storage& a,
                               [[maybe_unused]] const Storage& b,
                               std::index_sequence<Is...>) {
    (AbelianGroupAdapter<std::tuple_element_t<Is, T>>::sub_assign(
         std::get<Is>(a), std::get<Is>(b)),
     ...);
  }

  template <decltype(sizeof(0))... Is>
  static void mul_int_tuple([[maybe_unused]] int k, [[maybe_unused]] Storage& x,
                            std::index_sequence<Is...>) {
    ((std::get<Is>(x) =
          AbelianGroupAdapter<std::tuple_element_t<Is, T>>::mul_int(
              k, std::move(std::get<Is>(x)))),
     ...);
  }
};

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_ALGEBRA_ABELIAN_GROUP_HPP_
