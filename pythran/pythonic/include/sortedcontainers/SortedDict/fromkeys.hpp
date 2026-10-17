#ifndef PYTHONIC_INCLUDE_SORTEDCONTAINERS_SORTEDDICT_FROMKEYS_HPP
#define PYTHONIC_INCLUDE_SORTEDCONTAINERS_SORTEDDICT_FROMKEYS_HPP

#include "pythonic/include/builtins/None.hpp"
#include "pythonic/include/types/SortedDict.hpp"
#include "pythonic/include/utils/functor.hpp"

#include <type_traits>

PYTHONIC_NS_BEGIN

namespace sortedcontainers
{

  namespace SortedDict
  {

    template <class Iterable, class V = types::none_type>
    types::SortedDict<typename std::remove_reference_t<Iterable>::value_type, V>
    fromkeys(Iterable &&iter, V const &v = builtins::None);

    DEFINE_FUNCTOR(pythonic::sortedcontainers::SortedDict, fromkeys);
  } // namespace SortedDict
} // namespace sortedcontainers
PYTHONIC_NS_END

#endif
