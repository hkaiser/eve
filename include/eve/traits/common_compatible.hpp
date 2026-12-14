//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/concept/value.hpp>
#include <eve/detail/traits.hpp>
#include <eve/traits/as_floating_point.hpp>

EVE_NAMESPACE::_
{
  // First SIMD type and first value type of a pack, `undefined` when there is none.
  // Declared types below read other variable templates through alias templates: written in place,
  // MSVC can resolve such a decltype against the primary template instead of the specialization.
  template<typename... Ts>
  extern undefined first_simd_of;

  template<typename... Ts>
  using first_simd_of_t = decltype(first_simd_of<Ts...>);

  template<typename T, typename... Ts>
  extern first_simd_of_t<Ts...> first_simd_of<T, Ts...>;

  template<simd_value T, typename... Ts>
  extern T first_simd_of<T, Ts...>;

  template<typename... Ts>
  extern undefined first_value_of;

  template<typename... Ts>
  using first_value_of_t = decltype(first_value_of<Ts...>);

  template<typename T, typename... Ts>
  extern first_value_of_t<Ts...> first_value_of<T, Ts...>;

  template<value T, typename... Ts>
  extern T first_value_of<T, Ts...>;

  // Compatible: every SIMD argument is the same type, or, without any SIMD argument, every value
  // is the same scalar type. Arguments that are not values are ignored.
  template<typename... Ts>
  inline constexpr bool is_common_compatible_pack_v =
      (   (simd_value<Ts> || ...)
      &&  ((!simd_value<Ts> || std::same_as<Ts, decltype(first_simd_of<Ts...>)>) && ...)
      )
  ||  (   !(simd_value<Ts> || ...) && (value<Ts> || ...)
      &&  ((!value<Ts> || std::same_as<Ts, decltype(first_value_of<Ts...>)>) && ...)
      );

  template<typename... Ts>
  inline constexpr bool any_simd_v = (simd_value<Ts> || ...);

  template<typename...> extern undefined common_compatible;

  template<typename T>
  extern T common_compatible<T>;

  template<typename T0, typename T1, typename... Ts>
  requires( is_common_compatible_pack_v<T0, T1, Ts...> && any_simd_v<T0, T1, Ts...> )
  extern first_simd_of_t<T0, T1, Ts...> common_compatible<T0, T1, Ts...>;

  template<typename T0, typename T1, typename... Ts>
  requires( is_common_compatible_pack_v<T0, T1, Ts...> && !any_simd_v<T0, T1, Ts...> )
  extern first_value_of_t<T0, T1, Ts...> common_compatible<T0, T1, Ts...>;
}

EVE_NAMESPACE
{
  //================================================================================================
  //! @addtogroup eve_traits
  //! @{
  //!
  //! @typedef common_compatible_t
  //!
  //! @brief Computes the type compatible with a list of [values](@ref eve::value)
  //!
  //! **Required header:** `#include <eve/traits/common_compatible.hpp>`
  //!
  //! If all `Ts...` are all identical to a given `T` and model eve::value, provides the
  //! type `T`.
  //!
  //! If `Ts...` contains a set of types modeling eve::scalar_value and a set of types modeling
  //! eve::simd_value all identical to a given `T`, provides the type `T`.
  //!
  //! Otherwise, common_compatible_t<Ts...> does not name a type (substitution failure).
  //!
  //! @tparam Ts Variadic list of types to process
  //!
  //! #### Helper types
  //!
  //! @code{.cpp}
  //! template<typename Ts...>
  //! using common_compatible_t = decltype(_::common_compatible<Ts...>);
  //! @endcode
  //!
  //! <br/>
  //! #### Example
  //!
  //! [**See it live on Compiler Explorer**](https://godbolt.org/z/h8eePWxn3)
  //!
  //! @include{lineno} doc/traits/common_compatible.cpp
  //!
  //! @}
  //================================================================================================
  template<typename... Ts>
  requires( sizeof...(Ts) > 0 && (sizeof...(Ts) == 1 || _::is_common_compatible_pack_v<Ts...>) )
  using common_compatible_t = decltype(_::common_compatible<Ts...>);

  template < typename... Ts> using common_compatible_floating_t =
    as_floating_point_t<common_compatible_t<Ts...>>;

  template < typename... Ts> using common_compatible_floating_elt_t =
    element_type_t<common_compatible_floating_t<Ts...>>;
}
