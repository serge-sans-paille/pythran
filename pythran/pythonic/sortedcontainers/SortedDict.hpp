#ifndef PYTHONIC_SORTEDCONTAINERS_SORTEDDICT_HPP
#define PYTHONIC_SORTEDCONTAINERS_SORTEDDICT_HPP

#include "pythonic/include/sortedcontainers/SortedDict.hpp"

#include "pythonic/types/SortedDict.hpp"
#include "pythonic/utils/functor.hpp"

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
                             std::decay_t<decltype(std::get<1>(*iterable.begin()))>>
    {
      types::SortedDict_container<std::decay_t<decltype(std::get<0>(*iterable.begin()))>,
                        std::decay_t<decltype(std::get<1>(*iterable.begin()))>>
          out;
      for (auto const &i : iterable)
        out[std::get<0>(i)] = std::get<1>(i);
      return {std::move(out)};
    }
  } // namespace anonymous
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif

