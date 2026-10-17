#ifndef PYTHONIC_INCLUDE_DISPATCH_GET_HPP
#define PYTHONIC_INCLUDE_DISPATCH_GET_HPP

#include "pythonic/include/types/NoneType.hpp"
#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto get(Any &&any, Args&&... args) -> decltype(std::forward<Any>(any).get(std::forward<Args>(args)...));

  DEFINE_FUNCTOR(pythonic::__dispatch__, get);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
