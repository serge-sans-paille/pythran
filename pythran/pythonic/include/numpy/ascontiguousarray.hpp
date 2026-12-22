#ifndef PYTHONIC_INCLUDE_NUMPY_ASCONTIGUOUSARRAY_HPP
#define PYTHONIC_INCLUDE_NUMPY_ASCONTIGUOUSARRAY_HPP

#include "pythonic/include/numpy/asarray.hpp"

PYTHONIC_NS_BEGIN

namespace numpy
{
  template <class E, class T>
  struct _ascontiguousarray : _asarray<E, T> {
  };

  template <class Arg, class... S, class T>
  struct _ascontiguousarray<types::numpy_gexpr<Arg, S...>, T> {
    template <class... Types>
    auto operator()(Types &&...args) {
      if constexpr (types::numpy_gexpr<Arg, S...>::is_flat) {
        return _ascontiguousarray<std::decay_t<Arg>, T>{}(std::forward<Types>(args)...);
      }
      else {
        return array(std::forward<Types>(args)...);
      }
    }
  };

  template <class E>
  auto ascontiguousarray(E &&e, types::none_type d = types::none_type()) {
    return _ascontiguousarray<std::decay_t<E>, typename types::dtype_of<std::decay_t<E>>::type>{}(std::forward<E>(e));
  }

  template <class E, class dtype>
  auto ascontiguousarray(E &&e, dtype d) {
    return _ascontiguousarray<std::decay_t<E>, typename dtype::type>{}(std::forward<E>(e), d);
  }

  DEFINE_FUNCTOR(pythonic::numpy, ascontiguousarray);
}
PYTHONIC_NS_END

#endif
