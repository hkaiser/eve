//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/module/core/compress/detail/compress_using_bmi.hpp>
#include <eve/module/core/compress/detail/compress_using_masks.hpp>
#include <eve/module/core/compress/detail/compress_using_native.hpp>
#include <eve/module/core/compress/detail/compress_using_switch.hpp>
#include <eve/module/core/regular/logical_and.hpp>
#include <eve/types/top_bits.hpp>

EVE_NAMESPACE::_
{

template<relative_conditional_expr C, typename T, typename U, width_type N>
auto
compress_(EVE_SUPPORTS(cpu_), C c, wide<T, N> v, logical<wide<U, N>> mask) noexcept
{
  static_assert(!eve::product_type<T>, "eve::compress does not support product types, compress each field separately");
  constexpr bool has_native = current_api >= avx512 || current_api >= sve || current_api >= rvv;

  if constexpr( C::is_complete && !C::is_inverted )
  {
    kumi::tuple cur {v, (std::ptrdiff_t)0};
    return kumi::tuple<decltype(cur)> {cur};
  }
  else if constexpr( has_native && C::is_complete ) return compress_using_native(v, mask);
  else if constexpr( has_native                   ) return compress_using_native(v, mask && c.mask(as(mask)));
  else if constexpr( N >= 4 && requires { requires abi_t<T, N>::supports_bmi_well; } )
  {
    return compress_using_bmi(v, top_bits {mask, c});
  }
  else if constexpr( current_api < ssse3          ) return compress_using_switch[c](v, mask);
  else                                              return compress_using_masks[c](v, mask);
}

template<typename L> struct compress_bits_to_logical
{
  // unfortunately, we are not consistent with integer types
  template<typename T, width_type N, std::integral I>
  auto operator()(kumi::tuple<wide<T, N>, I> bits_offset)
  {
    auto [bits, offset] = bits_offset;

    eve::as_wide_t<eve::element_type_t<L>, N> r;

    if constexpr( abi_t<T, N>::is_wide_logical ) r = bit_cast(bits, as(r));
    else r = bit_cast(to_logical(bits), as(r));

    return kumi::tuple {r, offset};
  }
};

template<relative_conditional_expr C, logical_simd_value T, logical_simd_value L>
auto
compress_(EVE_SUPPORTS(cpu_), C c, T v, L mask) noexcept
requires(T::size() == L::size())
{
  auto compressed = compress[c](v.bits(), mask);
  return kumi::map(compress_bits_to_logical<T> {}, compressed);
}

template<simd_value T, logical_simd_value L>
auto
compress_(EVE_SUPPORTS(cpu_), T v, L mask) noexcept
requires(T::size() == L::size())
{
  return compress[ignore_none](v, mask);
}
}
