#ifndef PYTHONIC_DISPATCH_INTERSECTION_HPP
#define PYTHONIC_DISPATCH_INTERSECTION_HPP

#include "pythonic/include/__dispatch__/intersection.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto intersection(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).intersection(std::forward<Args>(args)...)) {
    return std::forward<Any>(any).intersection(std::forward<Args>(args)...);
  }

} // namespace __dispatch__
PYTHONIC_NS_END

#endif

