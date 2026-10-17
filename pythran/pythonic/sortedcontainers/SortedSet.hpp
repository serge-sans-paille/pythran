#ifndef PYTHONIC_SORTEDCONTAINERS_SORTEDSET_HPP
#define PYTHONIC_SORTEDCONTAINERS_SORTEDSET_HPP

#include "pythonic/include/sortedcontainers/SortedSet.hpp"

#include "pythonic/types/SortedSet.hpp"
#include "pythonic/utils/functor.hpp"

#include <iterator>
#include <type_traits>

PYTHONIC_NS_BEGIN

namespace sortedcontainers
{

  namespace anonymous
  {
    template <class Iterable>
    types::SortedSet<std::decay_t<typename std::iterator_traits<
        typename std::remove_reference_t<Iterable>::iterator>::value_type>>
    SortedSet(Iterable &&t)
    {
      return {t.begin(), t.end()};
    }
  } // namespace anonymous
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif
