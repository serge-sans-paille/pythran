#ifndef PYTHONIC_INCLUDE_DISPATCH_VALUES_HPP
#define PYTHONIC_INCLUDE_DISPATCH_VALUES_HPP

#include "pythonic/include/types/NoneType.hpp"
#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any>
  auto values(Any &&any) -> decltype(std::forward<Any>(any).values());

  DEFINE_FUNCTOR(pythonic::__dispatch__, values);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif

