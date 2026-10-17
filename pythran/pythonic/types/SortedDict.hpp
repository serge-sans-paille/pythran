#ifndef PYTHONIC_TYPES_SORTEDDICT_HPP
#define PYTHONIC_TYPES_SORTEDDICT_HPP

#include "pythonic/include/types/SortedDict.hpp"

#include "pythonic/types/dict.hpp"
#include "pythonic/builtins/KeyError.hpp"

PYTHONIC_NS_BEGIN

namespace types
{
    template<class K, class V>
    SortedDict<K, V>::SortedDict() : SortedDict{container_type{}} {}

    template<class K, class V>
    template<class Kp, class Vp>
    SortedDict<K, V>::SortedDict(dict<Kp, Vp> const& d) : SortedDict{container_type{d.item_begin(), d.item_end(), d.size()}} {}

    // dict interface

    template<class K, class V>
    V & SortedDict<K, V>::operator[](K const & k) const &{
      auto where = _data->find(k);
      if(where == _data->end())
        throw types::KeyError(k);
      return where->second;
    }

    template<class K, class V>
    V & SortedDict<K, V>::operator[](K const & k) & {
      return (*_data)[k];
    }

    template<class K, class V>
    long SortedDict<K, V>::size() const {
      return _data->size();
    }

    template<class K, class V>
    template <class T>
    bool SortedDict<K, V>::contains(T const &key) const {
      return _data->find(key) != _data->end();
    }

    template<class K, class V>
    template <class W>
    typename __combined<V, W>::type SortedDict<K, V>::get(K const &key, W d) const {
      auto where = _data->find(key);
      if(where != _data->end())
        return where->second;
      else
        return d;
    }

    template<class K, class V>
    none<V> SortedDict<K, V>::get(K const &key) const {
      auto where = _data->find(key);
      if(where != _data->end())
        return {where->second};
      else
        return {};
    }


    template<class K, class V>
    template <class W>
    V &SortedDict<K, V>::setdefault(K const &key, W d) {
      auto ivalue = _data->find(key);
      if (ivalue != _data->end())
        return ivalue->second;
      else
        return (*_data)[key] = d;
    }

    template<class K, class V>
    none<V> &SortedDict<K, V>::setdefault(K const &key) {
      auto ivalue = _data->find(key);
      if (ivalue != _data->end())
        return ivalue->second;
      else
        return (*_data)[key] = builtins::None;
    }
    template<class K, class V>
    template <class K0, class W0>
    void SortedDict<K, V>::update(dict<K0, W0> const &d) {
    for (auto kv : d.items())
      (*_data)[std::get<0>(kv)] = std::get<1>(kv);
    }

    template<class K, class V>
    template <class K0, class W0>
    void SortedDict<K, V>::update(SortedDict<K0, W0> const &d) {
    for (auto kv : *d._data)
      (*_data)[kv.first] = kv.second;
    }

    template<class K, class V>
    template <class Iterable>
    void SortedDict<K, V>::update(Iterable const &d) {
    for (auto kv : d)
      (*_data)[std::get<0>(kv)] = std::get<1>(kv);
    }

    template<class K, class V>
    void SortedDict<K, V>::clear() {
      _data->clear();
    }

    template<class K, class V>
    SortedDict<K, V> SortedDict<K, V>::copy() const {
      return {container_type{_data->begin(), _data->end()}};
    }

    template <class K, class V>
    template <class W>
    typename __combined<V, W>::type SortedDict<K, V>::pop(K const &key, W d)
    {
      auto ivalue = _data->find(key);
      if (ivalue != _data->end()) {
        auto tmp = ivalue->second;
        _data->erase(ivalue);
        return tmp;
      } else
        return d;
    }

    template <class K, class V>
    V SortedDict<K, V>::pop(K const &key)
    {
      auto ivalue = _data->find(key);
      if (ivalue != _data->end()) {
        auto tmp = ivalue->second;
        _data->erase(ivalue);
        return tmp;
      } else
        throw types::KeyError(key);
    }

    template <class K, class V>
    make_tuple_t<K, V> SortedDict<K, V>::peekitem() const
    {
      if (_data->empty())
        throw types::KeyError("dictionary is empty");
      else {
        auto b = _data->rbegin();
        return make_tuple_t<K, V>{b->first, b->second};
      }
    }

    template <class K, class V>
    make_tuple_t<K, V> SortedDict<K, V>::peekitem(long index) const
    {
      auto b = _data->begin();
      if (b == _data->end())
        throw types::KeyError("dictionary is empty");
      else {
        if (index <0)
          index += _data->size();

        std::advance(b, index);
        return make_tuple_t<K, V>{b->first, b->second};
      }
    }


    template <class K, class V>
    make_tuple_t<K, V> SortedDict<K, V>::popitem()
    {
      if (_data->empty())
        throw types::KeyError("dictionary is empty");
      else {
        auto b = _data->rbegin();
        auto r = *b;
        _data->erase(r.first);
        return make_tuple_t<K, V>{r.first, r.second};
      }
    }

    template <class K, class V>
    make_tuple_t<K, V> SortedDict<K, V>::popitem(long index)
    {
      auto b = _data->begin();
      if (b == _data->end())
        throw types::KeyError("dictionary is empty");
      else {
        if (index <0)
          index += _data->size();

        std::advance(b, index);
        auto r = *b;
        _data->erase(b);
        return make_tuple_t<K, V>{r.first, r.second};
      }
    }

    // iterators
    template <class K, class V>
    typename SortedDict<K, V>::iterator SortedDict<K, V>::begin()
    {
      return typename SortedDict<K, V>::iterator(_data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::const_iterator SortedDict<K, V>::begin() const
    {
      return key_iterator_adaptator<typename container_type::const_iterator>(
          _data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::iterator SortedDict<K, V>::end()
    {
      return typename SortedDict<K, V>::iterator(_data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::const_iterator SortedDict<K, V>::end() const
    {
      return key_iterator_adaptator<typename container_type::const_iterator>(_data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::item_iterator SortedDict<K, V>::item_begin()
    {
      return item_iterator_adaptator<typename container_type::iterator>(_data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::item_const_iterator SortedDict<K, V>::item_begin() const
    {
      return item_iterator_adaptator<typename container_type::const_iterator>(
          _data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::item_iterator SortedDict<K, V>::item_end()
    {
      return item_iterator_adaptator<typename container_type::iterator>(_data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::item_const_iterator SortedDict<K, V>::item_end() const
    {
      return item_iterator_adaptator<typename container_type::const_iterator>(
          _data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::key_iterator SortedDict<K, V>::key_begin()
    {
      return key_iterator_adaptator<typename container_type::iterator>(_data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::key_const_iterator SortedDict<K, V>::key_begin() const
    {
      return key_iterator_adaptator<typename container_type::const_iterator>(
          _data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::key_iterator SortedDict<K, V>::key_end()
    {
      return key_iterator_adaptator<typename container_type::iterator>(_data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::key_const_iterator SortedDict<K, V>::key_end() const
    {
      return key_iterator_adaptator<typename container_type::const_iterator>(_data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::value_iterator SortedDict<K, V>::value_begin()
    {
      return value_iterator_adaptator<typename container_type::iterator>(_data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::value_const_iterator SortedDict<K, V>::value_begin() const
    {
      return value_iterator_adaptator<typename container_type::const_iterator>(
          _data->begin());
    }

    template <class K, class V>
    typename SortedDict<K, V>::value_iterator SortedDict<K, V>::value_end()
    {
      return value_iterator_adaptator<typename container_type::iterator>(_data->end());
    }

    template <class K, class V>
    typename SortedDict<K, V>::value_const_iterator SortedDict<K, V>::value_end() const
    {
      return value_iterator_adaptator<typename container_type::const_iterator>(
          _data->end());
    }

    template <class K, class V>
    dict_items<SortedDict<K, V>> SortedDict<K, V>::items() const {
      return {*this};
    }
    template <class K, class V>
    dict_keys<SortedDict<K, V>> SortedDict<K, V>::keys() const {
      return {*this};
    }
    template <class K, class V>
    dict_values<SortedDict<K, V>> SortedDict<K, V>::values() const {
      return {*this};
    }

} // namespace types

PYTHONIC_NS_END

/* overload std::get */
namespace std
{
  template <size_t I, class K, class V>
  auto get(pythonic::types::SortedDict<K, V> &d) -> decltype(d[I])
  {
    return d[I];
  }

  template <size_t I, class K, class V>
  auto get(pythonic::types::SortedDict<K, V> const &d) -> decltype(d[I])
  {
    return d[I];
  }
} // namespace std
#endif

