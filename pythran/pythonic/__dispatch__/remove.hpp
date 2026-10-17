#ifndef PYTHONIC_DISPATCH_REMOVE_HPP
#define PYTHONIC_DISPATCH_REMOVE_HPP

#include "pythonic/include/__dispatch__/remove.hpp"

#include "pythonic/types/NoneType.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{
  template <class Any, class Arg0>
  types::none_type remove(Any &any, Arg0 const &arg0)
  {
    any.remove(arg0);
    return {};
  }
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
