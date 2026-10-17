#ifndef PYTHONIC_INCLUDE_DISPATCH_SYMMETRIC_DIFFERENCE_HPP
#define PYTHONIC_INCLUDE_DISPATCH_SYMMETRIC_DIFFERENCE_HPP

#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto symmetric_difference(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).symmetric_difference(std::forward<Args>(args)...));

  DEFINE_FUNCTOR(pythonic::__dispatch__, symmetric_difference);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
