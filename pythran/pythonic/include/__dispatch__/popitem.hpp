#ifndef PYTHONIC_INCLUDE_DISPATCH_POPITEM_HPP
#define PYTHONIC_INCLUDE_DISPATCH_POPITEM_HPP

#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{
  template <class Any, class... Arg0>
  auto popitem(Any &&any, Arg0 &&...arg0) -> decltype(any.popitem(std::forward<Arg0>(arg0)...));

  DEFINE_FUNCTOR(pythonic::__dispatch__, popitem);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
