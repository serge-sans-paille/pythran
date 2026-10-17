#ifndef PYTHONIC_SORTEDCONTAINERS_SORTEDDICT_PEEKITEM_HPP
#define PYTHONIC_SORTEDCONTAINERS_SORTEDDICT_PEEKITEM_HPP

#include "pythonic/include/sortedcontainers/SortedDict/peekitem.hpp"
#include "pythonic/types/SortedDict.hpp"
#include "pythonic/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace sortedcontainers
{

  namespace SortedDict
  {

    template <class D>
    auto peekitem(D &&d) -> decltype(std::forward<D>(d).peekitem()) {
      return std::forward<D>(d).peekitem();
    }

    template <class D>
    auto peekitem(D &&d, long index) -> decltype(std::forward<D>(d).peekitem(index)) {
      return std::forward<D>(d).peekitem(index);
    }

  } // namespace SortedDict
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif

