#ifndef LIST_HPP
#define LIST_HPP

#include <cassert>
#include <cstddef>
#include <iterator>

namespace sc {
template <typename T>
class list {
private:
  //=== the data node.
  struct Node {
    T data;
    Node* prev;
    Node* next;
  };

public:
  class const_iterator {
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;
  };

  class iterator {
    //=== Some aliases to help writing a clearer code.
  public:
    using value_type = T;              //!< The type of the value stored in the list.
    using pointer = T*;                //!< Pointer to the value.
    using reference = T&;              //!< reference to the value.
    using const_reference = const T&;  //!< const reference to the value.
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    // We need friendship so the list<T> class may access the private fields of the iterator.
    friend class list<T>;
  };

  //=== Private members.
private:
  size_t m_len;  // comprimento da lista.
  Node* m_head;  // nó cabeça.
  Node* m_tail;  // nó calda.

public:
  //=== Public interface

  //=== [I] Special members
  list() {
    /*  Head & tail nodes.
     *     +---+    +---+
     *     |   |--->|   |--+
     *     | H |    | T |  |
     *  +--|   |<---|   |  |
     *  |  +---+    +---+  |
     *  |                  |
     * ===                ===
     *  =                  =
     */
  }

  explicit list(size_t count) { /* TODO */ }
  template <typename InputIt>
  list(InputIt first, InputIt last) { /* TODO */ }
  list(const list& clone_) { /* TODO */ }
  list(std::initializer_list<T> ilist_) { /* TODO */ }
  ~list() { /* TODO */ }
  list& operator=(const list& rhs) { /* TODO */ return *this; }
  list& operator=(std::initializer_list<T> ilist_) { /* TODO */ return *this; }
  //=== [II] ITERATORS
  iterator begin() { /* TODO */ return iterator{}; }
  const_iterator cbegin() const { /* TODO */ return const_iterator{}; }
  iterator end() { /* TODO */ return iterator{}; }
  const_iterator cend() const { /* TODO */ return const_iterator{}; }
  //=== [III] Capacity/Status
  [[nodiscard]] bool empty() const { /* TODO */ return true; }
  [[nodiscard]] size_t size() const { /* TODO */ return 0; }
  //=== [IV] Modifiers
  void clear() { /* TODO */ }
  T front() { /* TODO */ return T{}; }
  T front() const { /* TODO */ return T{}; }
  T back() { /* TODO */ return T{}; }
  T back() const { /* TODO */ return T{}; }

  void push_front(const T& value_) { /* TODO */ }
  void push_back(const T& value_) { /* TODO */ }
  void pop_front() { /* TODO */ }
  void pop_back() { /* TODO */ }

  //=== [IV-a] MODIFIERS W/ ITERATORS
  template <class InItr>
  void assign(InItr first_, InItr last_) { /* TODO */ }
  void assign(std::initializer_list<T> ilist_) { /* TODO */ }

  iterator insert(iterator pos_, const T& value_) { /* TODO */ return iterator{}; }
  template <typename InItr>
  iterator insert(iterator pos_, InItr first_, InItr last_) { /* TODO */
    return iterator{};
  }
  iterator insert(iterator cpos_, std::initializer_list<T> ilist_) { /* TODO */ return iterator{}; }

  iterator erase(iterator it_) { /* TODO */ return iterator{}; }
  iterator erase(iterator start, iterator end) { /* TODO */ return iterator{}; }

  //=== [V] UTILITY METHODS
  void merge(list& other) {}
  void splice(const_iterator pos, list& other) {}
  void reverse() {}
  void unique() {}
  void sort() {}
};

//=== [VI] OPETARORS
template <typename T>
inline bool operator==(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  /* TODO */ return true;
}

template <typename T>
inline bool operator!=(const sc::list<T>& l1_, const sc::list<T>& l2_) {
  /* TODO */ return true;
}
}  // namespace sc
#endif
