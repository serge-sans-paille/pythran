#ifndef PYTHONIC_INCLUDE_DISPATCH_SYMMETRIC_DIFFERENCE_UPDATE_HPP
#define PYTHONIC_INCLUDE_DISPATCH_SYMMETRIC_DIFFERENCE_UPDATE_HPP

#include "pythonic/include/utils/functor.hpp"
#include "pythonic/include/types/NoneType.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  types::none_type symmetric_difference_update(Any &&any, Args &&...args);

  DEFINE_FUNCTOR(pythonic::__dispatch__, symmetric_difference_update);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
