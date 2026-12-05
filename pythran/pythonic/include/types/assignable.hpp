#ifndef PYTHONIC_INCLUDE_TYPES_ASSIGNABLE_HPP
#define PYTHONIC_INCLUDE_TYPES_ASSIGNABLE_HPP

#include <type_traits>
#include <utility>

PYTHONIC_NS_BEGIN

namespace types
{

  template <class T>
  constexpr T as_const(T &&t) noexcept
  {
    return std::forward<T>(t);
  }

  // Pass all scalars by value when called through pythonic::types::call
  template <class T, bool is_integral>
  struct by_val {
    using type = T;
  };
  template <class T>
  struct by_val<T &, true> {
    using type = T;
  };
  template <class T>
  struct by_val<T &&, true> {
    using type = T;
  };
  template <class T>
  struct by_val<T const &, true> {
    using type = T;
  };

  template <class T>
  using by_val_t = typename by_val<T, std::is_integral_v<std::decay_t<T>>>::type;

  struct call {
    template <class F, class... Args>
    auto operator()(F &&f, Args &&...args) const
        -> decltype(std::forward<F>(f).template operator()<by_val_t<Args>...>(
            static_cast<by_val_t<Args>>(args)...))
    {
      return std::forward<F>(f).template operator()<by_val_t<Args>...>(
          static_cast<by_val_t<Args>>(args)...);
    }
  };

  template <class... Ts>
  class pack_args
  {
    std::tuple<Ts...> args;

  public:
    pack_args(Ts... args) : args{std::forward<Ts>(args)...}
    {
    }
    auto get() &&
    {
      return std::move(args);
    }
  };

  template <class... Ts>
  pack_args(Ts &&...) -> pack_args<Ts...>;

} // namespace types

struct dummy {
};

template <class T>
struct assignable {
  using type = T;
};

template <class T>
struct assignable<T const> : assignable<T> {
};

template <class T>
struct assignable<T const &> : assignable<T> {
};

template <class T>
struct assignable<T &> : assignable<T> {
};

template <class T>
struct assignable<T &&> : assignable<T> {
};

template<class T>
typename assignable<T>::type make_assignable(T&& val) {
  return std::forward<T>(val);
}


template <class T>
struct lazy : assignable<T> {
}; // very conservative

template<class T>
typename lazy<T>::type make_lazy(T&& val) {
  return std::forward<T>(val);
}

template <class T>
struct assignable_noescape : assignable<T> {
};

template <class T>
struct assignable_noescape<T const> : assignable_noescape<T> {
};

template <class T>
struct assignable_noescape<T const &> : assignable_noescape<T> {
};

template <class T>
struct assignable_noescape<T &> : assignable_noescape<T> {
};

template <class T>
struct assignable_noescape<T &&> : assignable_noescape<T> {
};

template<class T>
typename assignable_noescape<T>::type make_assignable_noescape(T&& val) {
  return std::forward<T>(val);
}

template <class T>
struct returnable : assignable<T> {
};

template <class T>
struct returnable<T const &> : assignable<typename returnable<T>::type> {
};

template <class T>
struct returnable<T &> : assignable<typename returnable<T>::type> {
};

template <class T>
struct returnable<T &&> : assignable<typename returnable<T>::type> {
};
PYTHONIC_NS_END

#endif
