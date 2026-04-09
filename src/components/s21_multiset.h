#ifndef SRC_COMPONENTS_S21_MULTISET_H
#define SRC_COMPONENTS_S21_MULTISET_H

#include "components/s21_sorted_container.h"

namespace s21 {
template <typename Key>
class multiset : public BinaryTree<Key, Key> {
 private:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type &;
  using const_reference = const value_type &;
  using const_iterator =
      typename BinaryTree<key_type, value_type>::const_iterator;
  using size_type = size_t;

 public:
  multiset();
  multiset(std::initializer_list<value_type> const &items);
  multiset(const multiset &s);
  multiset(multiset &&s) noexcept;
  ~multiset();

  multiset &operator=(const multiset &s);
  multiset &operator=(multiset &&s) noexcept;

  const_iterator begin() const;
  const_iterator end() const;

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  std::pair<const_iterator, bool> insert(const value_type &value);
  void erase(const_iterator pos);
  void swap(multiset &other);
  void merge(multiset &other);

  size_type count(const key_type &key);
  const_iterator find(const key_type &key);
  bool contains(const key_type &key);

  std::pair<const_iterator, const_iterator> equal_range(const key_type &key);
  const_iterator lower_bound(const key_type &key);
  const_iterator upper_bound(const key_type &key);

  template <typename... Args>
  vector<std::pair<const_iterator, bool>> insert_many(Args &&...args) {
    s21::vector<std::pair<const_iterator, bool>> results;
    (results.push_back(this->AddNode(args, args, true)), ...);
    return results;
  }
};  // end class multiset

template <typename key_type>
multiset<key_type>::multiset() : BinaryTree<key_type, value_type>(){};

template <typename key_type>
multiset<key_type>::multiset(std::initializer_list<value_type> const &items)
    : BinaryTree<key_type, value_type>() {
  for (auto num : items) {
    this->AddNode(num, num, true);
  }
}

template <typename key_type>
multiset<key_type>::multiset(const multiset &s)
    : BinaryTree<key_type, value_type>() {
  this->DestroyTree(this->root_);
  this->root_ = this->CopyTree(s.root_, nullptr);
};

template <typename key_type>
multiset<key_type>::multiset(multiset &&s) noexcept
    : BinaryTree<key_type, value_type>() {
  this->root_ = s.root_;
  s.root_ = nullptr;
}

template <typename key_type>
multiset<key_type>::~multiset() {
  this->DestroyTree(this->root_);
  this->root_ = nullptr;
}

template <typename key_type>
multiset<key_type> &multiset<key_type>::operator=(const multiset &s) {
  if (this != &s) {
    this->DestroyTree(this->root_);
    this->root_ = this->CopyTree(s.root_, nullptr);
  }
  return *this;
}

template <typename key_type>
multiset<key_type> &multiset<key_type>::operator=(multiset &&s) noexcept {
  if (this != &s) {
    this->DestroyTree(this->root_);
    this->root_ = s.root_;
    s.root_ = nullptr;
  }
  return *this;
}

template <typename key_type>
typename multiset<key_type>::const_iterator multiset<key_type>::begin() const {
  return BinaryTree<key_type, value_type>::Begin();
}

template <typename key_type>
typename multiset<key_type>::const_iterator multiset<key_type>::end() const {
  return BinaryTree<key_type, value_type>::End();
}

template <typename key_type>
bool multiset<key_type>::empty() {
  return this->TreeEmpty();
}

template <typename key_type>
size_t multiset<key_type>::size() {
  this->counter_ = 0;
  this->CountNodes(this->root_);
  return this->counter_;
}

template <typename key_type>
size_t multiset<key_type>::max_size() {
  return this->MaxSize();
}

template <typename key_type>
void multiset<key_type>::clear() {
  this->DestroyTree(this->root_);
  this->root_ = nullptr;
}

template <typename key_type>
std::pair<typename multiset<key_type>::const_iterator, bool>
multiset<key_type>::insert(const value_type &value) {
  return this->AddNode(value, value, true);
}

template <typename key_type>
void multiset<key_type>::erase(const_iterator pos) {
  this->Erase(pos, this->root_);
}

template <typename key_type>
void multiset<key_type>::swap(multiset &other) {
  std::swap(this->root_, other.root_);
}

template <typename key_type>
void multiset<key_type>::merge(multiset &other) {
  this->Merge(other.root_, true);
}

template <typename key_type>
size_t multiset<key_type>::count(const key_type &key) {
  this->counter_ = 0;
  this->CountEqualNodes(key, this->root_);
  return this->counter_;
}

template <typename key_type>
typename multiset<key_type>::const_iterator multiset<key_type>::find(
    const key_type &key) {
  return this->FindNode(this->root_, key);
}

template <typename key_type>
bool multiset<key_type>::contains(const key_type &key) {
  return this->Contains(this->root_, key);
}

template <typename key_type>
std::pair<typename multiset<key_type>::const_iterator,
          typename multiset<key_type>::const_iterator>
multiset<key_type>::equal_range(const key_type &key) {
  return {lower_bound(key), upper_bound(key)};
}

template <typename key_type>
typename multiset<key_type>::const_iterator multiset<key_type>::lower_bound(
    const key_type &key) {
  return this->FindNode(this->root_, key);
}

template <typename key_type>
typename multiset<key_type>::const_iterator multiset<key_type>::upper_bound(
    const key_type &key) {
  return this->UpperEqualRange(key);
}

}  // namespace s21

#endif