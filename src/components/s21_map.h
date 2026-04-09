#ifndef SRC_COMPONENTS_S21_MAP_H
#define SRC_COMPONENTS_S21_MAP_H

#include "components/s21_sorted_container.h"

namespace s21 {
template <typename Key, typename Value>
class map : public BinaryTree<Key, Value> {
 private:
  using key_type = Key;
  using mapped_type = Value;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type &;
  using const_reference = const value_type &;
  using const_iterator =
      typename BinaryTree<key_type, mapped_type>::const_iterator;
  using size_type = size_t;

 public:
  map();
  map(std::initializer_list<value_type> const &items);
  map(const map &s);
  map(map &&s) noexcept;
  ~map();

  map &operator=(const map &s);
  map &operator=(map &&s) noexcept;

  mapped_type &at(const key_type &key) { return this->At(key); }
  mapped_type &operator[](const key_type &key) { return this->EditValue(key); }

  const_iterator begin() const;
  const_iterator end() const;

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  std::pair<const_iterator, bool> insert(const value_type &kvp);
  std::pair<const_iterator, bool> insert(const key_type &key,
                                         const mapped_type &value);
  std::pair<const_iterator, bool> insert_or_assign(const key_type &key,
                                                   const mapped_type &value);
  void erase(const_iterator pos);
  void swap(map &other);
  void merge(map &other);

  bool contains(const key_type &key);
  const_iterator find(const key_type &key);

  template <typename... Args>
  vector<std::pair<const_iterator, bool>> insert_many(Args &&...args) {
    s21::vector<std::pair<const_iterator, bool>> results;
    (results.push_back(this->insert(std::forward<Args>(args))), ...);
    return results;
  }
};  // end class map

template <typename key_type, typename value_type>
map<key_type, value_type>::map() : BinaryTree<key_type, mapped_type>(){};

template <typename key_type, typename value_type>
map<key_type, value_type>::map(std::initializer_list<value_type> const &items) {
  for (const auto &kvp : items) this->insert(kvp);
}

template <typename key_type, typename value_type>
map<key_type, value_type>::map(const map &s)
    : BinaryTree<key_type, mapped_type>() {
  this->DestroyTree(this->root_);
  this->root_ = this->CopyTree(s.root_, nullptr);
};

template <typename key_type, typename value_type>
map<key_type, value_type>::map(map &&s) noexcept
    : BinaryTree<key_type, mapped_type>() {
  this->root_ = s.root_;
  s.root_ = nullptr;
}

template <typename key_type, typename value_type>
map<key_type, value_type>::~map() {
  this->DestroyTree(this->root_);
  this->root_ = nullptr;
}

template <typename key_type, typename value_type>
map<key_type, value_type> &map<key_type, value_type>::operator=(const map &s) {
  if (this != &s) {
    this->DestroyTree(this->root_);
    this->root_ = this->CopyTree(s.root_, nullptr);
  }
  return *this;
}

template <typename key_type, typename value_type>
map<key_type, value_type> &map<key_type, value_type>::operator=(
    map &&s) noexcept {
  if (this != &s) {
    this->DestroyTree(this->root_);
    this->root_ = s.root_;
    s.root_ = nullptr;
  }
  return *this;
}

template <typename key_type, typename value_type>
typename map<key_type, value_type>::const_iterator
map<key_type, value_type>::begin() const {
  return BinaryTree<key_type, mapped_type>::Begin();
}

template <typename key_type, typename value_type>
typename map<key_type, value_type>::const_iterator
map<key_type, value_type>::end() const {
  return BinaryTree<key_type, mapped_type>::End();
}

template <typename key_type, typename value_type>
bool map<key_type, value_type>::empty() {
  return this->TreeEmpty();
}

template <typename key_type, typename value_type>
size_t map<key_type, value_type>::size() {
  this->counter_ = 0;
  this->CountNodes(this->root_);
  return this->counter_;
}

template <typename key_type, typename value_type>
size_t map<key_type, value_type>::max_size() {
  return this->MaxSize();
}

template <typename key_type, typename value_type>
void map<key_type, value_type>::clear() {
  this->DestroyTree(this->root_);
  this->root_ = nullptr;
}

template <typename key_type, typename value_type>
std::pair<typename map<key_type, value_type>::const_iterator, bool>
map<key_type, value_type>::insert(const value_type &kvp) {
  return this->AddNode(kvp.first, kvp.second, false);
}

template <typename key_type, typename value_type>
std::pair<typename map<key_type, value_type>::const_iterator, bool>
map<key_type, value_type>::insert(const key_type &key,
                                  const mapped_type &value) {
  return this->AddNode(key, value, false);
}

template <typename key_type, typename value_type>
std::pair<typename map<key_type, value_type>::const_iterator, bool>
map<key_type, value_type>::insert_or_assign(const key_type &key,
                                            const mapped_type &value) {
  bool added = false;
  if (!contains(key)) {
    added = true;
  }
  this->EditValue(key) = value;
  return {this->FindNode(this->root_, key), added};
}

template <typename key_type, typename value_type>
void map<key_type, value_type>::erase(const_iterator pos) {
  this->Erase(pos, this->root_);
}

template <typename key_type, typename value_type>
void map<key_type, value_type>::swap(map &other) {
  std::swap(this->root_, other.root_);
}

template <typename key_type, typename value_type>
void map<key_type, value_type>::merge(map &other) {
  this->Merge(other.root_, false);
}

template <typename key_type, typename value_type>
typename map<key_type, value_type>::const_iterator
map<key_type, value_type>::find(const key_type &key) {
  return this->FindNode(this->root_, key);
}

template <typename key_type, typename value_type>
bool map<key_type, value_type>::contains(const key_type &key) {
  return this->Contains(this->root_, key);
}

}  // end namespace s21

#endif