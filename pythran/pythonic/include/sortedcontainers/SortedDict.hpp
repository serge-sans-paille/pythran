#ifndef PYTHONIC_INCLUDE_SORTEDCONTAINERS_SORTEDDICT_HPP
#define PYTHONIC_INCLUDE_SORTEDCONTAINERS_SORTEDDICT_HPP

#include "pythonic/include/types/SortedDict.hpp"
#include "pythonic/include/utils/functor.hpp"

#include <iterator>
#include <type_traits>

PYTHONIC_NS_BEGIN

namespace sortedcontainers
{

  namespace anonymous
  {
    template <class Iterable>
    auto SortedDict(Iterable &&iterable)
        -> types::SortedDict<std::decay_t<decltype(std::get<0>(*iterable.begin()))>,
                             std::decay_t<decltype(std::get<1>(*iterable.begin()))>>;
    template <class K, class V>
    types::SortedDict<K, V> SortedDict(types::dict<K, V> const &d) {
      return SortedDict(d.items());
    }
  } // namespace anonymous

  DEFINE_FUNCTOR(pythonic::sortedcontainers::anonymous, SortedDict);
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif
