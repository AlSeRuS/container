#ifndef CPP2_S21_CONTAINERS_COMPONENTS_S21_STACK_QUEUE_H_
#define CPP2_S21_CONTAINERS_COMPONENTS_S21_STACK_QUEUE_H_

// 1) Related header
// 2) C system headers
// 3) C++ standard library headers
#include <initializer_list>
#include <iostream>
#include <utility>
// 4) other libraries' headers
// 5) project's headers.

namespace s21 {
template <typename T>
class ContainerAdaptor {
 public:
  using value_type_ = T;
  using reference_ = T &;
  using const_reference_ = const T &;
  using size_type_ = unsigned long long;

  // Main funcs
  ContainerAdaptor();
  ~ContainerAdaptor() { delete[] data_; }

  ContainerAdaptor(std::initializer_list<value_type_> const &items);
  ContainerAdaptor(const ContainerAdaptor &other);
  ContainerAdaptor(ContainerAdaptor &&s);
  ContainerAdaptor &operator=(ContainerAdaptor &&s);

  // Other funcs
  virtual void push(const_reference_ value) = 0;
  virtual void pop() = 0;

  void swap(ContainerAdaptor &other);

  bool empty() const { return actual_size_ == 0; }
  size_type_ size() const { return actual_size_; }
  void PrintContainer() const;

  // in C there are ... and va_list for a variable number of parameters, but C++
  // provides a variadic templates.
  // The notation <typename... Args> declares a set of types (“type parameter
  // pack”) that can hold zero or more types. When insert_many_back is called,
  // the compiler determines types for each argument in that parameter pack.
  // Args &&...args are universal (forwarding) references.

  // If T reference is used, the function will not compile with variable
  // number of arguments:
  // void insert_many_back(value_type_ &&...args); expansion
  // pattern ‘s21::ContainerAdaptor<T>::value_type_ contains no parameter packs
  template <typename... Args>
  void insert_many_back(Args &&...args);

  // in this case `protected` keyword is crucial to make the class
  // inheritable and prevent direct access to members
 protected:
  const size_type_ kDefaultCapacity = 16;
  value_type_ *data_;
  size_type_ capacity_;
  size_type_ actual_size_;

  void GrowCapacity(size_type_ new_capacity);
};  // class ContainerAdaptor

template <typename T>
ContainerAdaptor<T>::ContainerAdaptor()
    : data_(new value_type_[kDefaultCapacity]()),
      capacity_(kDefaultCapacity),
      actual_size_(0){};

template <typename T>
ContainerAdaptor<T>::ContainerAdaptor(
    std::initializer_list<value_type_> const &items) {
  data_ = new value_type_[items.size()]();
  int i = 0;
  for (auto it = items.begin(); it != items.end(); it++) {
    data_[i] = *it;
    i++;
  }
  actual_size_ = items.size();
  capacity_ = items.size();
}

template <typename T>
ContainerAdaptor<T>::ContainerAdaptor(const ContainerAdaptor &other)
    : data_(new value_type_[other.capacity_]()),
      capacity_(other.capacity_),
      actual_size_(other.actual_size_) {
  for (size_type_ i = 0; i < actual_size_; ++i) {
    data_[i] = other.data_[i];
  }
}

template <typename T>
ContainerAdaptor<T>::ContainerAdaptor(ContainerAdaptor &&other)
    : capacity_(other.capacity_), actual_size_(other.actual_size_) {
  if (this == &other) return;
  // no delete[] data bc it's constructor, so no memory alloc'd
  data_ = other.data_;
  other.data_ = nullptr;
  other.capacity_ = 0;
  other.actual_size_ = 0;
}

template <typename T>
ContainerAdaptor<T> &ContainerAdaptor<T>::operator=(ContainerAdaptor &&other) {
  if (this == &other) return *this;
  delete[] data_;
  data_ = other.data_;
  capacity_ = other.capacity_;
  actual_size_ = other.actual_size_;
  other.data_ = nullptr;
  other.capacity_ = 0;
  other.actual_size_ = 0;
  return *this;
}

template <typename T>
void ContainerAdaptor<T>::swap(ContainerAdaptor &other) {
  std::swap(data_, other.data_);
  std::swap(capacity_, other.capacity_);
  std::swap(actual_size_, other.actual_size_);
}

template <typename T>
void ContainerAdaptor<T>::PrintContainer() const {
  for (size_type_ i = 0; i < actual_size_; ++i) {
    std::cout << data_[i] << " ";
  }
  std::cout << std::endl;
}

template <typename T>
template <typename... Args>
void ContainerAdaptor<T>::insert_many_back(Args &&...args) {
  // For example args == {a, b, c}
  // The fold expression (push(args), ...) expands to
  // (push(a), push(b), push(c));
  // using the comma operator to evaluate each call in sequence.
  (push(args), ...);
}

template <typename T>
void ContainerAdaptor<T>::GrowCapacity(size_type_ new_capacity) {
  if (new_capacity <= capacity_) return;

  value_type_ *buffer = new value_type_[new_capacity]();

  for (size_type_ i = 0; i < actual_size_; ++i) buffer[i] = std::move(data_[i]);

  delete[] data_;
  data_ = buffer;
  capacity_ = new_capacity;
}
}  // namespace s21

#endif  // CPP2_S21CONTAINERS_COMPONENTS_S21_STACK_H_