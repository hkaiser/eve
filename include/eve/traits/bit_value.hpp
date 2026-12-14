//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/concept/value.hpp>
#include <eve/traits/as_wide.hpp>

#include <algorithm>
#include <cstddef>

EVE_NAMESPACE
{
  namespace _
  {
    // SIMD/* drive case
    // Equality of sizeof of type/element_type is enough
    template<typename T0, typename T1>
    inline constexpr bool bit_compatibility = false;

    template<simd_value T0, simd_value T1>
    inline constexpr bool bit_compatibility<T0,T1> = T0::alignment() == T1::alignment();

    template<simd_value T0, scalar_value T1>
    inline constexpr bool bit_compatibility<T0,T1> = sizeof(T1) == sizeof(element_type_t<T0>);

    // Scalar-leading case
    // Size contribution of an argument relative to the leading scalar T0:
    //    >0 : a SIMD argument, contributing its total byte size (alignment)
    //     0 : a scalar argument with the same size as T0 (compatible, skipped)
    //    -1 : any other argument (invalid bitwise mix)
    template<typename T0, typename T>
    inline constexpr std::ptrdiff_t bit_size_code = -1;

    template<value T0, simd_value T>
    inline constexpr std::ptrdiff_t bit_size_code<T0,T> = T::alignment();

    template<value T0, scalar_value T>
    requires( sizeof(T0) == sizeof(T) )
    inline constexpr std::ptrdiff_t bit_size_code<T0,T> = 0;

    // Common total size of the pack: the maximum of the size codes, or 0 when no
    // SIMD argument is present (all-scalar case).
    template<typename T0, typename... Ts>
    inline constexpr std::ptrdiff_t max_bit_size = (std::max)({ std::ptrdiff_t{0}, bit_size_code<T0,Ts>... });

    // A pack is a valid bitwise mix when no argument is mismatched and each argument
    // is either skipped (scalar of T0's size, code 0) or matches the common size.
    template<typename T0, typename... Ts>
    inline constexpr bool bit_size_valid =
        !((bit_size_code<T0,Ts> == -1) || ...)
     && (((bit_size_code<T0,Ts> == 0) || (bit_size_code<T0,Ts> == max_bit_size<T0,Ts...>)) && ...);

    // Every other argument is a scalar of the same size: the result is T0 itself.
    // Otherwise it is the wide of T0 that has the size of the SIMD arguments.
    template<typename... Ts>
    extern undefined bit_value_type;

    template<scalar_value T0, value... Ts>
    requires( bit_size_valid<T0,Ts...> && max_bit_size<T0,Ts...> == 0 )
    extern T0 bit_value_type<T0,Ts...>;

    template<scalar_value T0, value... Ts>
    requires( bit_size_valid<T0,Ts...> && max_bit_size<T0,Ts...> != 0 )
    extern as_wide_t<T0, max_bit_size<T0,Ts...> / sizeof(T0)> bit_value_type<T0,Ts...>;

    template<simd_value T0, value... Ts>
    requires( (bit_compatibility<T0,Ts> && ...) )
    extern T0 bit_value_type<T0,Ts...>;
  }

  template<typename... Ts>
  concept supports_bitwise_call = !std::same_as<decltype(_::bit_value_type<Ts...>), _::undefined>;

  template<typename... Ts>
  requires( supports_bitwise_call<Ts...> )
  using bit_value_t = decltype(_::bit_value_type<Ts...>);

  // Class form, for template-template uses such as kumi::apply_traits_t<eve::bit_value, Tup>.
  template<typename... Ts>
  struct bit_value {};

  template<typename... Ts>
  requires( supports_bitwise_call<Ts...> )
  struct bit_value<Ts...> { using type = bit_value_t<Ts...>; };
}
