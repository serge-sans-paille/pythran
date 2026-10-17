#ifndef PYTHONIC_DISPATCH_ITEMS_HPP
#define PYTHONIC_DISPATCH_ITEMS_HPP

#include "pythonic/include/__dispatch__/items.hpp"

#include "pythonic/types/NoneType.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any>
  auto items(Any &&any) -> decltype(std::forward<Any>(any).items())
  {
    return std::forward<Any>(any).items();
  }
} // namespace __dispatch__
PYTHONIC_NS_END

#endif

