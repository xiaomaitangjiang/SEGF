#pragma once

#include <algorithm>
#include <cstddef>
#include <tuple>
#include <type_traits>

#include "Base/iterator.hpp"
#include "util.hpp"

namespace ecs::ensemble {

// todo not finished

using ecs::iterator::basic_iterator;
using std::tuple;

using std::conjunction;
using std::size_t;
using util::is_same_t;
using util::is_valid_iterator_t;
/*
template <typename... Element_Ts>
class basic_ensemble_iterator
{
  template <typename T>
  using Iterator = basic_iterator<T>;

  template <typename... Ts>
  using Iterators = tuple<basic_iterator<Ts>...>;

public:
  using iterator_category =
      typename Iterators<Element_Ts...>::iterator_category;
  using value_type = typename Iterators<Element_Ts...>::value_type;
  using difference_type = typename Iterators<Element_Ts...>::difference_type;
  using pointer = typename Iterators<Element_Ts...>::pointer;
  using reference = typename Iterators<Element_Ts...>::reference;

public:
  explicit basic_ensemble_iterator() = default;

  explicit basic_ensemble_iterator(Element_Ts*... container_ptrs)
      : container_iters(Iterators<Element_Ts...>(container_ptrs...))
  {
  }

  template <typename... Entity_Iters,
            typename = std::void_t<
                conjunction<is_valid_iterator_t<Entity_Iters>...>,
                is_same_t<tuple<Entity_Iters...>, tuple<Element_Ts...>>>>
  explicit basic_ensemble_iterator(Entity_Iters... E_Iter)
      : container_iters(tuple<Entity_Iters...>(E_Iter...))
  {
  }


//判断是否依然在某个特化下容器的范围内,如超过了则指向下一个容器
//后置递增
basic_ensemble_iterator<Element_Ts...>& operator++(int)
{

}

// 判断是否依然在某个特化下容器的范围内,如超过了则指向下一个容器
//前置递增
basic_ensemble_iterator<Element_Ts...> operator++() {}

private:
Iterators<Element_Ts...> container_iters;

};
*/
using iterator::basic_iterator;
using std::enable_if_t;
using std::remove_cv_t;
using std::tuple;
using util::has_same_v;
using std::is_class_v;

template <template <typename... Args> typename container, typename... Args>
class Ensemble
{
  using Storage = tuple<container<Args>...>;
  using Types = tuple<typename container<Args>::value_type...>;

public:
  Ensemble() = default;

  template <typename... Ts,
            typename = std::enable_if_t<std::is_same_v<
                std::tuple<Ts...>, std::tuple<container<Args>...>>>>
  explicit Ensemble(Ts... args) : ensemble_(args...)
  {
  }

  Ensemble(const Ensemble& other) : ensemble_(other.ensemble_) {}
  Ensemble(Ensemble&& other) noexcept : ensemble_(std::move(other.ensemble_)) {}

  ~Ensemble() = default;

  template <typename T, typename Original_T = remove_cv_t<T>>
  Original_T find(const Original_T& elem)
  {
    static_assert(has_same_v<container<Original_T>,
                             typename container<Args>::value_type...>,
                  "There's no match type inside the container");

    auto& container_temp = std::get<container<Original_T>>(ensemble_);

    if constexpr(is_class_v<Original_T>)
    {
      return Original_T(*std::find(container_temp.first(), container_temp.end(), elem)); 
    }
    return *std::find(container_temp.first(), container_temp.end(), elem);
  }

  template <typename T, typename Original_T = remove_cv_t<T>>
  basic_iterator<Original_T> begin()
  {
    static_assert(has_same_v<container<Original_T>,
                             typename container<Args>::value_type...>,
                  "There's no match type inside the container");
    return get<container<Original_T>>().begin();
  }

  template <typename T, typename Original_T = remove_cv_t<T>>
  basic_iterator<Original_T> end()
  {
    static_assert(has_same_v<container<Original_T>,
                             typename container<Args>::value_type...>,
                  "There's no match type inside the container");
    return get<container<Original_T>>().end();
  }

private:
  Storage ensemble_;
};

}  // namespace ecs::ensemble