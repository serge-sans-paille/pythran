#ifndef PYTHONIC_TYPES_SORTEDSET_HPP
#define PYTHONIC_TYPES_SORTEDSET_HPP

#include "pythonic/include/types/SortedSet.hpp"

#include "pythonic/builtins/IndexError.hpp"
#include "pythonic/types/assignable.hpp"
#include "pythonic/types/empty_iterator.hpp"
#include "pythonic/types/set.hpp"
#include "pythonic/types/list.hpp"

#include "pythonic/utils/iterator.hpp"
#include "pythonic/utils/reserve.hpp"
#include "pythonic/utils/shared_ref.hpp"

#include "pythonic/builtins/in.hpp"

#include <algorithm>
#include <iterator>
#include <utility>

PYTHONIC_NS_BEGIN

namespace types
{

  /// SortedSet implementation
  // constructors
  template <class T>
  SortedSet<T>::SortedSet() : data(utils::no_memory())
  {
  }

  template <class T>
  template <class InputIterator>
  SortedSet<T>::SortedSet(InputIterator start, InputIterator stop) : data()
  {
    std::copy(start, stop, std::back_inserter(*this));
  }

  template <class T>
  SortedSet<T>::SortedSet(empty_set const &) : data()
  {
  }

  template <class T>
  SortedSet<T>::SortedSet(std::initializer_list<value_type> l) : data(std::move(l))
  {
  }

  template <class T>
  SortedSet<T>::SortedSet(SortedSet<T> const &other) : data(other.data)
  {
  }

  template <class T>
  template <class F>
  SortedSet<T>::SortedSet(SortedSet<F> const &other) : data()
  {
    std::copy(other.begin(), other.end(), std::inserter(*data, data->begin()));
  }

  // iterators
  template <class T>
  typename SortedSet<T>::iterator SortedSet<T>::begin()
  {
    return data->begin();
  }

  template <class T>
  typename SortedSet<T>::const_iterator SortedSet<T>::begin() const
  {
    return data->begin();
  }

  template <class T>
  typename SortedSet<T>::iterator SortedSet<T>::end()
  {
    return data->end();
  }

  template <class T>
  typename SortedSet<T>::const_iterator SortedSet<T>::end() const
  {
    return data->end();
  }

  // modifiers
  template <class T>
  T SortedSet<T>::pop()
  {
    if (size() <= 0)
      throw std::out_of_range("Trying to pop() an empty SortedSet.");
    auto &c = *data;

    T tmp = *c.rbegin();
    c.erase(tmp);
    return tmp;
  }

  template <class T>
  T SortedSet<T>::pop(long index)
  {
    if(index == -1)
      return pop();

    auto &c = *data;
    if (index < 0)
      index += c.size();

    if (index < 0 || static_cast<size_t>(index) >= c.size())
      throw types::IndexError(index);
    auto where = c.begin();
    std::advance(where, index);
    T val = *where;
    c.erase(where);
    return val;
  }

  template <class T>
  void SortedSet<T>::add(const T &x)
  {
    data->insert(x);
  }

  template <class T>
  void SortedSet<T>::push_back(const T &x)
  {
    data->insert(x);
  }

  template <class T>
  void SortedSet<T>::clear()
  {
    data->clear();
  }

  template <class T>
  template <class U>
  void SortedSet<T>::discard(U const &elem)
  {
    // Remove element elem from the SortedSet if it is present.
    data->erase(elem);
  }

  template <class T>
  template <class U>
  void SortedSet<T>::remove(U const &elem)
  {
    // Remove element elem from the SortedSet. Raises KeyError if elem is !
    // contained in the SortedSet.
    if (!data->erase(elem))
      throw std::runtime_error("SortedSet.delete() : couldn't delete element not in the SortedSet.");
  }

  template <class T>
  template <class U>
  long SortedSet<T>::count(U const &elem)
  {
    auto where = data->find(elem);
    return where == data->end() ? 0 : 1;
  }


  // set interface
  template <class T>
  SortedSet<T>::operator bool() const
  {
    return !data->empty();
  }

  template <class T>
  long SortedSet<T>::size() const
  {
    return data->size();
  }

  // Misc

  template <class T>
  SortedSet<T> SortedSet<T>::copy() const
  {
    return SortedSet<T>(begin(), end());
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::isdisjoint(U const &other) const
  {
    // Return true if the this has no elements in common with other.
    for (const_iterator it = begin(); it != end(); ++it) {
      if (in(other, *it))
        return false;
    }
    return true;
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::issubset(U const &other) const
  {
    // Test whether every element in the SortedSet is in other.
    for (const_iterator it = begin(); it != end(); ++it) {
      if (!in(other, *it))
        return false;
    }
    return true;
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::issuperset(U const &other) const
  {
    // Test whether every element in other is in the SortedSet.
    return other.issubset(*this);
  }

  template <class T>
  SortedSet<T> SortedSet<T>::union_() const
  {
    return SortedSet<T>(begin(), end());
  }

  template <class T>
  template <typename U, typename... Types>
  typename __combined<SortedSet<T>, U, Types...>::type SortedSet<T>::union_(U &&other, Types &&...others) const
  {
    typename __combined<SortedSet<T>, U, Types...>::type tmp = union_(std::forward<Types...>(others)...);
    tmp.data->insert(other.begin(), other.end());
    return tmp;
  }

  template <class T>
  template <typename... Types>
  none_type SortedSet<T>::update(Types &&...others)
  {
    *this = union_(std::forward<Types>(others)...);
    return {};
  }

  template <class T>
  SortedSet<T> SortedSet<T>::intersection() const
  {
    return SortedSet<T>(begin(), end());
  }

  template <class T>
  template <typename U, typename... Types>
  typename __combined<SortedSet<T>, U, Types...>::type SortedSet<T>::intersection(U const &other,
                                                                      Types const &...others) const
  {
    // Return a new SortedSet with elements common to the SortedSet && all others.
    typename __combined<SortedSet<T>, U, Types...>::type tmp = intersection(others...);
    for (auto it = begin(); it != end(); ++it) {
      if (!in(other, *it))
        tmp.discard(*it); // faster than remove() but ! direct interaction with data
    }
    return tmp;
  }

  template <class T>
  template <typename... Types>
  void SortedSet<T>::intersection_update(Types const &...others)
  {
    *this = intersection(others...);
  }

  template <class T>
  SortedSet<T> SortedSet<T>::difference() const
  {
    return SortedSet<T>(begin(), end());
  }

  template <class T>
  template <typename U, typename... Types>
  SortedSet<T> SortedSet<T>::difference(U const &other, Types const &...others) const
  {
    // Return a new SortedSet with elements in the SortedSet that are ! in the others.
    SortedSet<T> tmp = difference(others...);
    /*
                   for(iterator it=tmp.begin(); it!=tmp.end();++it){
                   if(other.get_data().find(*it)!=other.end())
                   tmp.discard(*it);
                   }
                   */ // This algo will do several times the same find(), because
       // std::set::erase() calls find. Lame!
    for (typename U::const_iterator it = other.begin(); it != other.end(); ++it) {
      tmp.discard(*it);
    }
    return tmp;
  }

  template <class T>
  template <class V>
  bool SortedSet<T>::contains(V const &v) const
  {
    return data->find(v) != data->end();
  }

  template <class T>
  template <typename... Types>
  void SortedSet<T>::difference_update(Types const &...others)
  {
    *this = difference(others...);
  }

  template <class T>
  template <typename U>
  SortedSet<typename __combined<T, U>::type> SortedSet<T>::symmetric_difference(SortedSet<U> const &other) const
  {
    // Return a new set with elements in either the set || other but ! both.
    // return ((*this-other) | (other-*this));

    // We must use fcts && ! operators because fcts have to handle any
    // iterable objects && operators only sets (cf python ref)
    return (this->difference(other)).union_(other.difference(*this));
  }

  template <class T>
  template <typename U>
  typename __combined<U, SortedSet<T>>::type SortedSet<T>::symmetric_difference(U const &other) const
  {
    // Return a new set with elements in either the set || other but ! both.
    SortedSet<typename std::iterator_traits<typename U::iterator>::value_type> tmp(other.begin(),
                                                                             other.end());

    // We must use fcts && ! operators because fcts have to handle any
    // iterable objects && operators only sets (cf python ref)
    return (this->difference(other)).union_(tmp.difference(*this));
  }

  template <class T>
  template <typename U>
  void SortedSet<T>::symmetric_difference_update(U const &other)
  {
    *this = symmetric_difference(other);
  }

  // Operators
  template <class T>
  template <class U>
  bool SortedSet<T>::operator==(SortedSet<U> const &other) const
  {
    return *data == *other.data;
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::operator<=(SortedSet<U> const &other) const
  {
    // Every element in *this is in other
    return issubset(other);
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::operator<(SortedSet<U> const &other) const
  {
    // Every element in this is in other && this != other
    return (*this <= other) && (this->size() != other.size());
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::operator>=(SortedSet<U> const &other) const
  {
    // Every element in other is in set
    return other <= *this;
  }

  template <class T>
  template <class U>
  bool SortedSet<T>::operator>(SortedSet<U> const &other) const
  {
    // Every element in other is in set && this != other
    return other < *this;
  }

  template <class T>
  template <class U>
  SortedSet<typename __combined<T, U>::type> SortedSet<T>::operator|(SortedSet<U> const &other) const
  {
    return union_(other);
  }

  template <class T>
  template <class U>
  void SortedSet<T>::operator|=(SortedSet<U> const &other)
  {
    update(other);
  }

  template <class T>
  template <class U>
  SortedSet<typename __combined<U, T>::type> SortedSet<T>::operator&(SortedSet<U> const &other) const
  {
    return intersection(other);
  }

  template <class T>
  template <class U>
  void SortedSet<T>::operator&=(SortedSet<U> const &other)
  {
    return intersection_update(other);
  }

  template <class T>
  template <class U>
  SortedSet<T> SortedSet<T>::operator-(SortedSet<U> const &other) const
  {
    return difference(other);
  }

  template <class T>
  template <class U>
  void SortedSet<T>::operator-=(SortedSet<U> const &other)
  {
    return difference_update(other);
  }

  template <class T>
  template <class U>
  SortedSet<typename __combined<U, T>::type> SortedSet<T>::operator^(SortedSet<U> const &other) const
  {
    return symmetric_difference(other);
  }

  template <class T>
  template <class U>
  void SortedSet<T>::operator^=(SortedSet<U> const &other)
  {
    return symmetric_difference_update(other);
  }

  template <class T>
  intptr_t SortedSet<T>::id() const
  {
    return reinterpret_cast<intptr_t>(&(*data));
  }

  template <class T>
  std::ostream &operator<<(std::ostream &os, SortedSet<T> const &v)
  {
    if (v.size() == 0) {
      return os << "SortedSet()";
    }
    os << "{";
    const char *commaSeparator = "";
    for (const auto &e : v) {
      os << commaSeparator << e;
      commaSeparator = ", ";
    }
    return os << "}";
  }

} // namespace types
PYTHONIC_NS_END

#endif
