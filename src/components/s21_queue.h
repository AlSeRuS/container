#ifndef CPP2_S21_CONTAINERS_COMPONENTS_S21_QUEUE_H_
#define CPP2_S21_CONTAINERS_COMPONENTS_S21_QUEUE_H_

#include "components/s21_stack_queue.h"

namespace s21 {
/**
 * @brief Queue is a specialization of ContainerAdaptor.
 * It inherits all the member functions from the base class ContainerAdaptor.
 * It's a container that stores elements in a first-in-first-out (FIFO) order.
 *
 * @tparam T
 *
 */
template <typename T>
class Queue : public ContainerAdaptor<T> {
 public:
  using ContainerAdaptor<T>::ContainerAdaptor;
  using const_reference_ = typename ContainerAdaptor<T>::const_reference_;
  using size_type_ = typename ContainerAdaptor<T>::size_type_;

  void push(const_reference_ value) override;
  void pop() override;

  // access the first element
  const_reference_ front() {
    if (this->empty()) throw std::out_of_range("Queue is empty");
    return this->data_[0];
  }
  const_reference_ back() {
    if (this->empty()) throw std::out_of_range("Queue is empty");
    return this->data_[this->actual_size_ - 1];
  }
};  // class Queue

template <typename T>
void Queue<T>::push(const_reference_ value) {
  if (this->actual_size_ == this->capacity_) {
    this->GrowCapacity(this->capacity_ + this->capacity_ / 2);
  }
  this->data_[this->actual_size_++] = value;
}

template <typename T>
void Queue<T>::pop() {
  if (this->empty()) return;
  for (size_type_ i = 1; i < this->actual_size_; ++i) {
    this->data_[i - 1] = std::move(this->data_[i]);
  }
  this->actual_size_--;
}
}  // namespace s21

#endif  // CPP2_S21_CONTAINERS_COMPONENTS_S21_QUEUE_H_