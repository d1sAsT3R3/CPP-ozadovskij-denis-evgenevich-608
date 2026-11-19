#pragma once
#include <ostream>

#include "Error.hpp"

template <typename Container, size_t Capacity>
class Registry {
 public:
  using value_type = typename Container::value_type;
  Registry() {
    if (Capacity == 0) throw InvalidCapacity();
  }
  size_t size() const { return data_.size(); }

  void add(const value_type& element) {
    if (size() >= Capacity) throw RegistryOverflow(static_cast<int>(Capacity));
    data_.push_back(element);
  }
  const value_type& operator[](size_t i) const {
    if (i >= size()) throw OutOfRange();
    return data_[i];
  }
  auto begin() const { return data_.begin(); }
  auto end() const { return data_.end(); }
 private:
  Container data_;
};

template <typename Container, size_t Capacity>
std::ostream& operator<<(std::ostream& os,
                         const Registry<Container, Capacity>& items) {
  for (const typename Registry<Container, Capacity>::value_type& element :
       items) {
    os << element << '\n';
  }
  return os;
}