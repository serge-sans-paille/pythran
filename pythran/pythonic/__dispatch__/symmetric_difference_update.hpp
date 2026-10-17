#ifndef PYTHONIC_DISPATCH_SYMMETRIC_DIFFERENCE_UPDATE_HPP
#define PYTHONIC_DISPATCH_SYMMETRIC_DIFFERENCE_UPDATE_HPP

#include "pythonic/include/__dispatch__/symmetric_difference_update.hpp"
#include "pythonic/types/NoneType.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class Any, class... Args>
  types::none_type symmetric_difference_update(Any &&any, Args &&...args) {
    std::forward<Any>(any).symmetric_difference_update(std::forward<Args>(args)...);
    return {};
  }

} // namespace __dispatch__
PYTHONIC_NS_END

#endif

