//==================================================================================================
/*
  EVE - Expressive Vector Engine
  Copyright : EVE Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#pragma once

#include <eve/config.hpp>

#include <concepts>
#include <type_traits>

EVE_NAMESPACE::_
{
  // instance concept
  template <typename T, template <typename ...> class Templ>
  inline constexpr bool instance_of_v = false;

  template <typename ...Args, template <typename ...> class Templ>
  inline constexpr bool instance_of_v<Templ<Args...>, Templ> = true;

  template <typename T, template <typename ...> class Templ>
  concept instance_of = instance_of_v<std::remove_cvref_t<T>, Templ>;

  // A type whose size is known: excludes void, function, incomplete and sizeless (e.g. SVE
  // register) types.
  template<typename T>
  concept sized_type = requires { sizeof(T); };

  template<typename T, typename... Ts>
  concept one_of = (std::same_as<T,Ts> || ... || false);

  template<typename T, typename... Ts>
  concept all_the_same =  (std::same_as<T,Ts> && ... && true);
}
