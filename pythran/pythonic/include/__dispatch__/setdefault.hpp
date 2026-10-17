#ifndef PYTHONIC_INCLUDE_DISPATCH_SETDEFAULT_HPP
#define PYTHONIC_INCLUDE_DISPATCH_SETDEFAULT_HPP

#include "pythonic/include/types/NoneType.hpp"
#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace __dispatch__
{

  template <class D, class W, class X>
  decltype(auto) setdefault(D &&d, W const &k, X const &default_) {
    return std::forward<D>(d).setdefault(k, default_);
  }

  template <class D, class W>
  decltype(auto) setdefault(D &&d, W const &k) {
    return std::forward<D>(d).get(k);
  }

  DEFINE_FUNCTOR(pythonic::__dispatch__, setdefault);
} // namespace __dispatch__
PYTHONIC_NS_END

#endif
