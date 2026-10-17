#ifndef PYTHONIC_INCLUDE_DISPATCH_ITEMS_HPP
#define PYTHONIC_INCLUDE_DISPATCH_ITEMS_HPP

#include "pythonic/include/types/NoneType.hpp"
#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any>
  auto items(Any &&any) -> decltype(std::forward<Any>(any).items());

  DEFINE_FUNCTOR(pythonic::__dispatch__, items);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif

