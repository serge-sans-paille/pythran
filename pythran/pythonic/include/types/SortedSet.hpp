#ifndef PYTHONIC_INCLUDE_TYPES_SORTEDSET_HPP
#define PYTHONIC_INCLUDE_TYPES_SORTEDSET_HPP

#include "pythonic/include/types/assignable.hpp"
#include "pythonic/include/types/empty_iterator.hpp"
#include "pythonic/include/types/list.hpp"
#include "pythonic/include/types/set.hpp"

#include "pythonic/include/utils/allocate.hpp"
#include "pythonic/include/utils/iterator.hpp"
#include "pythonic/include/utils/reserve.hpp"
#include "pythonic/include/utils/shared_ref.hpp"

#include "pythonic/include/builtins/in.hpp"

#include <algorithm>
#include <iterator>
#include <set>
#include <utility>

PYTHONIC_NS_BEGIN
namespace types
{
  template <class T>
  class SortedSet;
} // namespace types
PYTHONIC_NS_END

namespace std
{
  template <size_t I, class T>
  struct tuple_element<I, pythonic::types::SortedSet<T>> {
    using type = typename pythonic::types::SortedSet<T>::value_type;
  };
} // namespace std

/* type inference stuff  {*/
#include "pythonic/include/types/combined.hpp"
template <class A, class B>
struct __combined<container<A>, pythonic::types::SortedSet<B>> {
  using type = pythonic::types::SortedSet<typename __combined<A, B>::type>;
};

template <class B>
struct __combined<pythonic::types::empty_set, pythonic::types::SortedSet<B>> {
  using type = pythonic::types::SortedSet<B>;
};

template <class B>
struct __combined<pythonic::types::SortedSet<B>, pythonic::types::empty_set> {
  using type = pythonic::types::SortedSet<B>;
};

template <class A, class B>
struct __combined<pythonic::types::SortedSet<B>, container<A>> {
  using type = pythonic::types::SortedSet<typename __combined<A, B>::type>;
};

template <class A, class B>
struct __combined<pythonic::types::list<A>, pythonic::types::SortedSet<B>> {
  using type = pythonic::types::SortedSet<typename __combined<A, B>::type>;
};

template <class A, class B>
struct __combined<pythonic::types::SortedSet<B>, pythonic::types::list<A>> {
  using type = pythonic::types::SortedSet<typename __combined<A, B>::type>;
};

template <class K, class V>
struct __combined<indexable<K>, pythonic::types::SortedSet<V>> {
  using type = pythonic::types::SortedSet<V>;
};

template <class K, class V>
struct __combined<pythonic::types::SortedSet<V>, indexable<K>> {
  using type = pythonic::types::SortedSet<V>;
};

template <class K, class V1, class V2>
struct __combined<indexable_container<K, V1>, pythonic::types::SortedSet<V2>> {
  using type = pythonic::types::SortedSet<decltype(std::declval<V1>() + std::declval<V2>())>;
};

template <class K, class V1, class V2>
struct __combined<pythonic::types::SortedSet<V2>, indexable_container<K, V1>> {
  using type = pythonic::types::SortedSet<decltype(std::declval<V1>() + std::declval<V2>())>;
};

template <class T0, class T1>
struct __combined<pythonic::types::SortedSet<T0>, pythonic::types::SortedSet<T1>> {
  using type = pythonic::types::SortedSet<typename __combined<T0, T1>::type>;
};

/* } */

PYTHONIC_NS_BEGIN

namespace types
{

  template <class T>
  class SortedSet
  {

    // data holder
    using _type = std::remove_cv_t<std::remove_reference_t<T>>;
    using container_type =
        std::set<_type, std::less<_type>, utils::allocator<_type>>;
    utils::shared_ref<container_type> data;

  public:
    template <class U>
    friend class SortedSet;

    // types
    using reference = typename container_type::reference;
    using const_reference = typename container_type::const_reference;
    using iterator = typename container_type::iterator;
    using const_iterator = typename container_type::const_iterator;
    using size_type = typename container_type::size_type;
    using difference_type = typename container_type::difference_type;
    using value_type = typename container_type::value_type;
    using allocator_type = typename container_type::allocator_type;
    using pointer = typename container_type::pointer;
    using const_pointer = typename container_type::const_pointer;

    // constructors
    SortedSet();
    template <class InputIterator>
    SortedSet(InputIterator start, InputIterator stop);
    SortedSet(empty_set const &);
    SortedSet(std::initializer_list<value_type> l);
    SortedSet(SortedSet<T> const &other);
    template <class F>
    SortedSet(SortedSet<F> const &other);

    // iterators
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;

    // modifiers
    T pop();
    T pop(long index);
    void add(const T &x);
    void push_back(const T &x);
    void clear();

    template <class U>
    void discard(U const &elem);

    template <class U>
    void remove(U const &elem);

    template <class U>
    long count(U const &elem);

    // set interface
    operator bool() const;

    long size() const;

    // Misc

    SortedSet<T> copy() const;

    template <class U>
    bool isdisjoint(U const &other) const;

    template <class U>
    bool issubset(U const &other) const;

    template <class U>
    bool issuperset(U const &other) const;

    SortedSet<T> union_() const;

    template <typename U, typename... Types>
    typename __combined<SortedSet<T>, U, Types...>::type union_(U &&other, Types &&...others) const;

    template <typename... Types>
    none_type update(Types &&...others);

    SortedSet<T> intersection() const;

    template <typename U, typename... Types>
    typename __combined<SortedSet<T>, U, Types...>::type intersection(U const &other,
                                                                Types const &...others) const;

    template <typename... Types>
    void intersection_update(Types const &...others);

    SortedSet<T> difference() const;

    template <typename U, typename... Types>
    SortedSet<T> difference(U const &other, Types const &...others) const;

    template <class V>
    bool contains(V const &v) const;

    template <typename... Types>
    void difference_update(Types const &...others);

    template <typename U>
    SortedSet<typename __combined<T, U>::type> symmetric_difference(SortedSet<U> const &other) const;

    template <typename U>
    typename __combined<U, SortedSet<T>>::type symmetric_difference(U const &other) const;

    template <typename U>
    void symmetric_difference_update(U const &other);

    // Operators
    template <class U>
    bool operator==(SortedSet<U> const &other) const;

    template <class U>
    bool operator<=(SortedSet<U> const &other) const;

    template <class U>
    bool operator<(SortedSet<U> const &other) const;

    template <class U>
    bool operator>=(SortedSet<U> const &other) const;

    template <class U>
    bool operator>(SortedSet<U> const &other) const;

    template <class U>
    SortedSet<typename __combined<T, U>::type> operator|(SortedSet<U> const &other) const;

    template <class U>
    void operator|=(SortedSet<U> const &other);

    template <class U>
    SortedSet<typename __combined<U, T>::type> operator&(SortedSet<U> const &other) const;

    template <class U>
    void operator&=(SortedSet<U> const &other);

    template <class U>
    SortedSet<T> operator-(SortedSet<U> const &other) const;

    template <class U>
    void operator-=(SortedSet<U> const &other);

    template <class U>
    SortedSet<typename __combined<U, T>::type> operator^(SortedSet<U> const &other) const;

    template <class U>
    void operator^=(SortedSet<U> const &other);

    intptr_t id() const;

    template <class U>
    friend std::ostream &operator<<(std::ostream &os, SortedSet<U> const &v);
  };

} // namespace types

template <class T>
struct assignable<types::SortedSet<T>> {
  using type = types::SortedSet<typename assignable<T>::type>;
};
PYTHONIC_NS_END

#endif
