#ifndef PYTHONIC_INCLUDE_DISPATCH_DIFFERENCE_HPP
#define PYTHONIC_INCLUDE_DISPATCH_DIFFERENCE_HPP

#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto difference(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).difference(std::forward<Args>(args)...));

  DEFINE_FUNCTOR(pythonic::__dispatch__, difference);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
