#ifndef PYTHONIC_INCLUDE_SORTEDCONTAINERS_SORTEDDICT_PEEKITEM_HPP
#define PYTHONIC_INCLUDE_SORTEDCONTAINERS_SORTEDDICT_PEEKITEM_HPP

#include "pythonic/include/types/SortedDict.hpp"
#include "pythonic/include/utils/functor.hpp"

PYTHONIC_NS_BEGIN

namespace sortedcontainers
{

  namespace SortedDict
  {

    template <class D>
    auto peekitem(D &&d) -> decltype(std::forward<D>(d).peekitem());

    template <class D>
    auto peekitem(D &&d, long index) -> decltype(std::forward<D>(d).peekitem(index));

    DEFINE_FUNCTOR(pythonic::sortedcontainers::SortedDict, peekitem);
  } // namespace SortedDict
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif
