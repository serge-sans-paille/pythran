#ifndef PYTHONIC_DISPATCH_VALUES_HPP
#define PYTHONIC_DISPATCH_VALUES_HPP

#include "pythonic/include/__dispatch__/values.hpp"

#include "pythonic/types/NoneType.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any>
  auto values(Any &&any) -> decltype(std::forward<Any>(any).values())
  {
    return std::forward<Any>(any).values();
  }
} // namespace __dispatch__
PYTHONIC_NS_END

#endif

