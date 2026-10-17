#ifndef PYTHONIC_INCLUDE_DISPATCH_INTERSECTION_HPP
#define PYTHONIC_INCLUDE_DISPATCH_INTERSECTION_HPP

#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto intersection(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).intersection(std::forward<Args>(args)...));

  DEFINE_FUNCTOR(pythonic::__dispatch__, intersection);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
