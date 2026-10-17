#ifndef PYTHONIC_INCLUDE_DISPATCH_INTERSECTION_UPDATE_HPP
#define PYTHONIC_INCLUDE_DISPATCH_INTERSECTION_UPDATE_HPP

#include "pythonic/include/utils/functor.hpp"
#include "pythonic/include/types/NoneType.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  types::none_type intersection_update(Any &&any, Args &&...args);

  DEFINE_FUNCTOR(pythonic::__dispatch__, intersection_update);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
