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

template <typename T, bool AllowFloat>
struct is_abelian_group : std::false_type {};

template <typename T, bool AllowFloat>
  requires(std::same_as<T, std::remove_cv_t<T>> && !std::same_as<T, bool> &&
           (is_integer_v<T> || is_modint_v<T> ||
            (AllowFloat && is_floating_point_v<T>)))
struct is_abelian_group<T, AllowFloat> : std::true_type {};

template <typename T1, typename T2, bool AllowFloat>
  requires(is_abelian_group<T1, AllowFloat>::value &&
           is_abelian_group<T2, AllowFloat>::value)
struct is_abelian_group<std::pair<T1, T2>, AllowFloat> : std::true_type {};

template <typename... Ts, bool AllowFloat>
  requires(is_abelian_group<Ts, AllowFloat>::value && ...)
struct is_abelian_group<std::tuple<Ts...>, AllowFloat> : std::true_type {};

template <typename T, decltype(sizeof(0)) N, bool AllowFloat>
  requires(is_abelian_group<T, AllowFloat>::value)
struct is_abelian_group<std::array<T, N>, AllowFloat> : std::true_type {};

template <typename T>
concept AbelianGroup = is_abelian_group<T, true>::value;

template <typename T>
concept ExactAbelianGroup = is_abelian_group<T, false>::value;

template <typename T> struct abelian_storage : std::false_type {
  using type = to_unsigned_t<T>;
};

template <typename T1, typename T2>
struct abelian_storage<std::pair<T1, T2>> : std::true_type {
  using type = std::pair<typename abelian_storage<T1>::type,
                         typename abelian_storage<T2>::type>;
};

template <typename... Ts>
struct abelian_storage<std::tuple<Ts...>> : std::true_type {
  using type = std::tuple<typename abelian_storage<Ts>::type...>;
};

template <typename T, decltype(sizeof(0)) N>
struct abelian_storage<std::array<T, N>> : std::true_type {
  using type = std::array<typename abelian_storage<T>::type, N>;
};

template <typename T>
  requires AbelianGroup<T>
struct AbelianGroupAdapter {
  using Storage = typename abelian_storage<T>::type;

  static Storage to_storage([[maybe_unused]] const T& x) {
    if constexpr (!abelian_storage<T>::value) {
      return (Storage)x;
    } else {
      return apply_idx(
          [&]<decltype(sizeof(0))... Is>(std::index_sequence<Is...>) {
            return Storage{Elem<Is>::to_storage(std::get<Is>(x))...};
          });
    }
  }

  static T from_storage([[maybe_unused]] const Storage& s) {
    if constexpr (!abelian_storage<T>::value) {
      return (T)s;
    } else {
      return apply_idx(
          [&]<decltype(sizeof(0))... Is>(std::index_sequence<Is...>) {
            return T{Elem<Is>::from_storage(std::get<Is>(s))...};
          });
    }
  }

  static void add_assign([[maybe_unused]] Storage& a,
                         [[maybe_unused]] const Storage& b) {
    if constexpr (abelian_storage<T>::value) {
      apply_idx([&]<decltype(sizeof(0))... Is>(std::index_sequence<Is...>) {
        (Elem<Is>::add_assign(std::get<Is>(a), std::get<Is>(b)), ...);
      });
    } else if constexpr (sizeof(Storage) < sizeof(int) &&
                         is_integer_v<Storage>) {
      a = (Storage)(a + b);
    } else {
      a += b;
    }
  }

  static void sub_assign([[maybe_unused]] Storage& a,
                         [[maybe_unused]] const Storage& b) {
    if constexpr (abelian_storage<T>::value) {
      apply_idx([&]<decltype(sizeof(0))... Is>(std::index_sequence<Is...>) {
        (Elem<Is>::sub_assign(std::get<Is>(a), std::get<Is>(b)), ...);
      });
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

  static Storage mul_int([[maybe_unused]] int k, Storage x) {
    if constexpr (abelian_storage<T>::value) {
      return apply_idx(
          [&]<decltype(sizeof(0))... Is>(std::index_sequence<Is...>) {
            return Storage{Elem<Is>::mul_int(k, std::move(std::get<Is>(x)))...};
          });
    } else if constexpr (sizeof(Storage) < sizeof(int) &&
                         is_integer_v<Storage>) {
      return (Storage)((unsigned int)x * (unsigned int)k);
    } else {
      return x * (Storage)k;
    }
  }

 private:
  template <decltype(sizeof(0)) I>
  using Elem = AbelianGroupAdapter<std::tuple_element_t<I, T>>;

  template <typename F> static decltype(auto) apply_idx(F&& f) {
    return f(std::make_index_sequence<std::tuple_size_v<T>>{});
  }
};

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_ALGEBRA_ABELIAN_GROUP_HPP_
