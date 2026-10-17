#ifndef PYTHONIC_DISPATCH_DIFFERENCE_HPP
#define PYTHONIC_DISPATCH_DIFFERENCE_HPP

#include "pythonic/include/__dispatch__/difference.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto difference(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).difference(std::forward<Args>(args)...)) {
    return std::forward<Any>(any).difference(std::forward<Args>(args)...);
  }

} // namespace __dispatch__
PYTHONIC_NS_END

#endif

