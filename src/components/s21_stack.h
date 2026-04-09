#ifndef CPP2_S21_CONTAINERS_COMPONENTS_S21_STACK_H_
#define CPP2_S21_CONTAINERS_COMPONENTS_S21_STACK_H_

#include "components/s21_stack_queue.h"

namespace s21 {
/**
 * @note ContainerAdaptor<T>::ContainerAdaptor tells the
 * compiler to inherit the constructors of the base class. This means if you
 * create a Stack<int> object, it will call the appropriate ContainerAdaptor
 * constructor to initialize its members (e.g., allocating memory for the
 * container). If you don't use this mechanism, you'll need to define your own
 * constructors in Stack which explicitly call the base class constructor in
 * the initializer list.
 *
 * Why const typename ContainerAdaptor<T>::const_reference_ and not simply
 * const T&?
 * The name const_reference_ is defined in the base class. If you were to
 * write const T& directly, you would be bypassing the abstraction provided by
 * ContainerAdaptor. In other words, you might be assuming that the constant
 * reference type is always exactly const T&, which may not necessarily be
 * true as the base class’s typedef could change its definition later.
 * This leaves room for the possibility that the implementation of
 * ContainerAdaptor might change the underlying type without requiring
 * changes in the derived Stack class.
 *
 * In a template class, names that depend on a template parameter (like
 * ContainerAdaptor<T>::const_reference_) aren’t automatically assumed to be
 * types. Adding typename tells the compiler explicitly, “This dependent name
 * represents a type.” Without typename, the compiler would flag an error
 * while parsing the template.
 */
template <typename T>
class Stack : public ContainerAdaptor<T> {
 public:
  using ContainerAdaptor<T>::ContainerAdaptor;
  using const_reference_ = typename ContainerAdaptor<T>::const_reference_;

  void push(const_reference_ value) override;
  void pop() override;

  const_reference_ top() {
    if (this->empty()) throw std::out_of_range("Stack is empty");
    return this->data_[this->actual_size_ - 1];
  }
};  // class Stack

template <typename T>
void Stack<T>::push(const_reference_ value) {
  if (this->actual_size_ == this->capacity_) {
    this->GrowCapacity(this->capacity_ + this->capacity_ / 2);
  }
  this->data_[this->actual_size_++] = value;
}

template <typename T>
void Stack<T>::pop() {
  if (!this->empty()) this->actual_size_--;
}
}  // namespace s21

#endif  // CPP2_S21_CONTAINERS_COMPONENTS_S21_STACK_H_