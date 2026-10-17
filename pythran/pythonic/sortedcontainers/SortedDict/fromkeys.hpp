#ifndef PYTHONIC_SORTEDCONTAINERS_SORTEDDICT_FROMKEYS_HPP
#define PYTHONIC_SORTEDCONTAINERS_SORTEDDICT_FROMKEYS_HPP

#include "pythonic/include/sortedcontainers/SortedDict/fromkeys.hpp"

#include "pythonic/types/SortedDict.hpp"
#include "pythonic/utils/functor.hpp"

#include <type_traits>

PYTHONIC_NS_BEGIN

namespace sortedcontainers
{

  namespace SortedDict
  {

    template <class Iterable, class V>
    types::SortedDict<typename std::remove_reference_t<Iterable>::value_type, V> fromkeys(Iterable &&iter,
                                                                                    V const &v)
    {
      types::SortedDict<typename std::remove_reference_t<Iterable>::value_type,
                  V>
          D; // Allocate default capacity to dict
      for (auto const &i : iter)
        D[i] = v;
      return D;
    }
  } // namespace SortedDict
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif
