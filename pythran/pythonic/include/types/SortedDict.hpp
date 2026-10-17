#ifndef PYTHONIC_INCLUDE_TYPES_SORTEDDICT_HPP
#define PYTHONIC_INCLUDE_TYPES_SORTEDDICT_HPP

#include "pythonic/include/types/assignable.hpp"
#include "pythonic/include/types/empty_iterator.hpp"
#include "pythonic/include/types/dict.hpp"
#include "pythonic/include/types/nditerator.hpp"
#include "pythonic/include/types/slice.hpp"
#include "pythonic/include/types/tuple.hpp"
#include "pythonic/include/types/vectorizable_type.hpp"
#include "pythonic/include/utils/allocate.hpp"
#include "pythonic/include/utils/int_.hpp"
#include "pythonic/include/utils/nested_container.hpp"
#include "pythonic/include/utils/reserve.hpp"
#include "pythonic/include/utils/shared_ref.hpp"

#include <algorithm>
#include <ostream>
#include <utility>
#include <map>

PYTHONIC_NS_BEGIN

namespace types
{
  template <class K, class V>
  using SortedDict_container = std::map<K, V, std::less<K>, utils::allocator<std::pair<const K, V>>>;

  /* SortedList */
  template <class K, class V>
  class SortedDict
  {
    // data holder
    using _key_type = std::remove_cv_t<std::remove_reference_t<K>>;
    using _value_type = std::remove_cv_t<std::remove_reference_t<V>>;
    using container_type = SortedDict_container<K, V>;

  public:
    utils::shared_ref<container_type> _data;

    SortedDict(container_type &&c) : _data(std::move(c))
    {
    }

  public:
    // types
    using reference = typename container_type::reference;
    using const_reference = typename container_type::const_reference;
    using iterator =
        utils::comparable_iterator<key_iterator_adaptator<typename container_type::iterator>>;
    using const_iterator =
        utils::comparable_iterator<key_iterator_adaptator<typename container_type::const_iterator>>;
    using item_iterator =
        utils::comparable_iterator<item_iterator_adaptator<typename container_type::iterator>>;
    using item_const_iterator = utils::comparable_iterator<
        item_iterator_adaptator<typename container_type::const_iterator>>;
    using key_iterator =
        utils::comparable_iterator<key_iterator_adaptator<typename container_type::iterator>>;
    using key_const_iterator =
        utils::comparable_iterator<key_iterator_adaptator<typename container_type::const_iterator>>;
    using value_iterator =
        utils::comparable_iterator<value_iterator_adaptator<typename container_type::iterator>>;
    using value_const_iterator = utils::comparable_iterator<
        value_iterator_adaptator<typename container_type::const_iterator>>;
    using size_type = typename container_type::size_type;
    using difference_type = typename container_type::difference_type;
    using value_type = typename container_type::value_type;
    using pointer = typename container_type::pointer;
    using const_pointer = typename container_type::const_pointer;

    // constructors
    SortedDict();
    template<class Kp, class Vp>
    SortedDict(dict<Kp, Vp> const&);

    // iterators
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;
    item_iterator item_begin();
    item_const_iterator item_begin() const;
    item_iterator item_end();
    item_const_iterator item_end() const;
    key_iterator key_begin();
    key_const_iterator key_begin() const;
    key_iterator key_end();
    key_const_iterator key_end() const;
    value_iterator value_begin();
    value_const_iterator value_begin() const;
    value_iterator value_end();
    value_const_iterator value_end() const;

    // dict interface
    operator bool() const;
    V &operator[](K const &key) &;

    template <class OtherKey>
    V &operator[](OtherKey const &key) &
    {
      return (*this)[K(key)];
    }
    V &operator[](K const &key) const &;

    template <class OtherKey>
    V &operator[](OtherKey const &key) const &
    {
      return (*this)[K(key)];
    }

    V &fast(K const &key) &;
    V &fast(K const &key) const &;

    item_const_iterator find(K const &key) const;

    void clear();

    SortedDict<K, V> copy() const;

    template <class W>
    typename __combined<V, W>::type get(K const &key, W d) const;

    none<V> get(K const &key) const;

    template <class W>
    V &setdefault(K const &key, W d);

    none<V> &setdefault(K const &key);

    template <class K0, class W0>
    void update(SortedDict<K0, W0> const &d);

    template <class K0, class W0>
    void update(dict<K0, W0> const &d);

    template <class Iterable>
    void update(Iterable const &d);

    template <class W>
    typename __combined<V, W>::type pop(K const &key, W d);

    V pop(K const &key);

    make_tuple_t<K, V> peekitem() const;
    make_tuple_t<K, V> peekitem(long index) const;

    make_tuple_t<K, V> popitem();
    make_tuple_t<K, V> popitem(long index);

    long size() const;

    dict_items<SortedDict<K, V>> items() const;
    dict_keys<SortedDict<K, V>> keys() const;
    dict_values<SortedDict<K, V>> values() const;

    // id interface
    intptr_t id() const;

    template <class T>
    bool contains(T const &key) const;
  };

} // namespace types

PYTHONIC_NS_END

/* overload std::get */
namespace std
{
  template <size_t I, class K, class V>
  auto get(pythonic::types::SortedDict<K, V> &d) -> decltype(d[I]);

  template <size_t I, class K, class V>
  auto get(pythonic::types::SortedDict<K, V> const &d) -> decltype(d[I]);

  template <size_t I, class K, class V>
  struct tuple_element<I, pythonic::types::SortedDict<K, V>> {
    using type = V;
  };
} // namespace std

/* type inference stuff  {*/
#include "pythonic/include/types/combined.hpp"
template <class K, class V, class Kp, class Vp>
struct __combined<pythonic::types::SortedDict<K, V>, pythonic::types::dict<Kp, Vp>> {
  using type = pythonic::types::SortedDict<typename __combined<K, Kp>::type, typename __combined<V, Vp>::type>;
};
/* } */


#endif

