#ifndef SRC_COMPONENTS_S21_SET_H
#define SRC_COMPONENTS_S21_SET_H

#include "components/s21_sorted_container.h"

namespace s21 {
template <typename Key>
class set : public BinaryTree<Key, Key> {
 private:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using const_iterator =
      typename BinaryTree<key_type, value_type>::const_iterator;
  using size_type = size_t;

 public:
  set();
  set(std::initializer_list<value_type> const &items);
  set(const set &s);
  set(set &&s) noexcept;
  ~set();

  set &operator=(const set &s);
  set &operator=(set &&s) noexcept;

  const_iterator begin() const;
  const_iterator end() const;

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  std::pair<const_iterator, bool> insert(const value_type &value);
  void erase(const_iterator pos);
  void swap(set &other);
  void merge(set &other);

  const_iterator find(const key_type &key);
  bool contains(const key_type &key);

  template <typename... Args>
  vector<std::pair<const_iterator, bool>> insert_many(Args &&...args) {
    s21::vector<std::pair<const_iterator, bool>> results;
    (results.push_back(this->AddNode(args, args, false)), ...);
    return results;
  }
};  // end class set

template <typename key_type>
set<key_type>::set() : BinaryTree<key_type, value_type>(){};

template <typename key_type>
set<key_type>::set(std::initializer_list<value_type> const &items)
    : BinaryTree<key_type, value_type>() {
  for (auto num : items) {
    this->AddNode(num, num, false);
  }
}

template <typename key_type>
set<key_type>::set(const set &s) : BinaryTree<key_type, value_type>() {
  this->DestroyTree(this->root_);
  this->root_ = this->CopyTree(s.root_, nullptr);
};

template <typename key_type>
set<key_type>::set(set &&s) noexcept : BinaryTree<key_type, value_type>() {
  this->root_ = s.root_;
  s.root_ = nullptr;
}

template <typename key_type>
set<key_type>::~set() {
  this->DestroyTree(this->root_);
  this->root_ = nullptr;
}

template <typename key_type>
set<key_type> &set<key_type>::operator=(const set<key_type> &s) {
  if (this != &s) {
    this->DestroyTree(this->root_);
    this->root_ = this->CopyTree(s.root_, nullptr);
  }
  return *this;
}

template <typename key_type>
set<key_type> &set<key_type>::operator=(set<key_type> &&s) noexcept {
  if (this != &s) {
    this->DestroyTree(this->root_);
    this->root_ = s.root_;
    s.root_ = nullptr;
  }
  return *this;
}

template <typename key_type>
typename set<key_type>::const_iterator set<key_type>::begin() const {
  return BinaryTree<key_type, value_type>::Begin();
}

template <typename key_type>
typename set<key_type>::const_iterator set<key_type>::end() const {
  return BinaryTree<key_type, value_type>::End();
}

template <typename key_type>
bool set<key_type>::empty() {
  return this->TreeEmpty();
}

template <typename key_type>
size_t set<key_type>::size() {
  this->counter_ = 0;
  this->CountNodes(this->root_);
  return this->counter_;
}

template <typename key_type>
size_t set<key_type>::max_size() {
  return this->MaxSize();
}

template <typename key_type>
void set<key_type>::clear() {
  this->DestroyTree(this->root_);
  this->root_ = nullptr;
}

template <typename key_type>
std::pair<typename set<key_type>::const_iterator, bool> set<key_type>::insert(
    const value_type &value) {
  return this->AddNode(value, value, false);
}

template <typename key_type>
void set<key_type>::erase(const_iterator pos) {
  this->Erase(pos, this->root_);
}

template <typename key_type>
void set<key_type>::swap(set &other) {
  std::swap(this->root_, other.root_);
}

template <typename key_type>
void set<key_type>::merge(set &other) {
  this->Merge(other.root_, false);
}

template <typename key_type>
typename set<key_type>::const_iterator set<key_type>::find(
    const key_type &key) {
  return this->FindNode(this->root_, key);
}

template <typename key_type>
bool set<key_type>::contains(const key_type &key) {
  return this->Contains(this->root_, key);
}

}  // end namespace s21

#endif