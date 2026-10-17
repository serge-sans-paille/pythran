#ifndef PYTHONIC_DISPATCH_KEYS_HPP
#define PYTHONIC_DISPATCH_KEYS_HPP

#include "pythonic/include/__dispatch__/keys.hpp"

#include "pythonic/types/NoneType.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any>
  auto keys(Any &&any) -> decltype(std::forward<Any>(any).keys())
  {
    return std::forward<Any>(any).keys();
  }
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
