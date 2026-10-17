#ifndef PYTHONIC_INCLUDE_DISPATCH_UNION_HPP
#define PYTHONIC_INCLUDE_DISPATCH_UNION_HPP

#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto union_(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).union_(std::forward<Args>(args)...));

  DEFINE_FUNCTOR(pythonic::__dispatch__, union_);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
