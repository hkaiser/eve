//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/arch.hpp>
#include <eve/detail/implementation.hpp>

// compress_using_native
//
// Implementation of compress for platforms with a hardware compress instruction:
// vpcompress (avx512), svcompact (sve), vcompress (rvv).
EVE_NAMESPACE::_
{
  template<typename Options>
  struct compress_using_native_t : callable<compress_using_native_t, Options>
  {
    template<typename T, typename U, width_type N>
    auto operator()(wide<T, N> v, logical<wide<U, N>> mask) const noexcept
    {
      return EVE_DISPATCH_CALL_NT(v, mask);
    }

    EVE_CALLABLE_OBJECT(compress_using_native_t, compress_using_native_);
  };

  inline constexpr auto compress_using_native = functor<compress_using_native_t>;
}

#include <eve/module/core/compress/detail/simd/common/compress_using_native.hpp>

#if defined(EVE_INCLUDE_X86_HEADER)
#  include <eve/module/core/compress/detail/simd/x86/compress_using_native.hpp>
#endif

#if defined(EVE_INCLUDE_ARM_SVE_HEADER)
#  include <eve/module/core/compress/detail/simd/arm/sve/compress_using_native.hpp>
#endif

#if defined(EVE_INCLUDE_RISCV_HEADER)
#  include <eve/module/core/compress/detail/simd/riscv/compress_using_native.hpp>
#endif
