#ifndef PYTHONIC_DISPATCH_GET_HPP
#define PYTHONIC_DISPATCH_GET_HPP

#include "pythonic/include/__dispatch__/get.hpp"
#include "pythonic/types/NoneType.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto get(Any &&any, Args&&... args) -> decltype(std::forward<Any>(any).get(std::forward<Args>(args)...)) {
    return std::forward<Any>(any).get(std::forward<Args>(args)...);
  }

} // namespace __dispatch__
PYTHONIC_NS_END

#endif

