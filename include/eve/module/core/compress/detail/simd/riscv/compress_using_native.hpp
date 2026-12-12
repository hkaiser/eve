//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once
#include <eve/conditional.hpp>
#include <eve/module/core/regular/count_true.hpp>
#include <eve/module/core/regular/simd_cast.hpp>
EVE_NAMESPACE::_
{

template<callable_options O, typename T, width_type N, typename U>
auto
compress_using_native_(EVE_REQUIRES(rvv_), O const&, wide<T, N> v, logical<wide<U, N>> mask) noexcept
requires rvv_abi<abi_t<T, N>>
{
  auto                formated_mask   = simd_cast(mask, as<logical<wide<T, N>>> {});
  wide<T, N>          init {0};
  wide<T, N>          compressed      = __riscv_vcompress_tu(init, v, formated_mask, N);
  auto                new_element_num = count_true(formated_mask);
  kumi::tuple         cur {compressed, new_element_num};
  return kumi::tuple<decltype(cur)> {cur};
}
}
