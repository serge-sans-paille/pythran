#ifndef PYTHONIC_DISPATCH_SYMMETRIC_DIFFERENCE_HPP
#define PYTHONIC_DISPATCH_SYMMETRIC_DIFFERENCE_HPP

#include "pythonic/include/__dispatch__/symmetric_difference.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto symmetric_difference(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).symmetric_difference(std::forward<Args>(args)...)) {
    return std::forward<Any>(any).symmetric_difference(std::forward<Args>(args)...);
  }

} // namespace __dispatch__
PYTHONIC_NS_END

#endif

