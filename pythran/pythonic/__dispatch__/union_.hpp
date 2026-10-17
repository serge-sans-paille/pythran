#ifndef PYTHONIC_DISPATCH_UNION_HPP
#define PYTHONIC_DISPATCH_UNION_HPP

#include "pythonic/include/__dispatch__/union_.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  auto union_(Any &&any, Args &&...args) -> decltype(std::forward<Any>(any).union_(std::forward<Args>(args)...)) {
    return std::forward<Any>(any).union_(std::forward<Args>(args)...);
  }

} // namespace __dispatch__
PYTHONIC_NS_END

#endif

