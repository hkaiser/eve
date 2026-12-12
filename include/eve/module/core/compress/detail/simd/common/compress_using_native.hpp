//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

EVE_NAMESPACE::_
{
  template<callable_options O, typename T, typename U, width_type N>
  auto compress_using_native_(EVE_REQUIRES(cpu_), O const&, wide<T, N> v, logical<wide<U, N>> mask) noexcept
  {
    auto [l, h]   = v.slice();
    auto [ml, mh] = mask.slice();
    return kumi::cat(compress_using_native(l, ml), compress_using_native(h, mh));
  }
}
