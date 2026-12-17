// Copyright 2026 xqzsed

#ifndef LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_
#define LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_

#include <iostream>
#include <stdexcept>
#include <utility>

template <class T>
struct TNode {
    T data;
    TNode* next;
    TNode* prev;

    explicit TNode(const T& val, TNode<T>* next_node = nullptr,
        TNode<T>* prev_node = nullptr);
};

template <class T>
TNode<T>::TNode(const T& val, TNode<T>* next_node, TNode<T>* prev_node)
    : data(val), next(next_node), prev(prev_node) {
}

template <class T>
class DoubleList {
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t _size;

public:
    DoubleList();
    DoubleList(std::initializer_list<T>);
    DoubleList(const DoubleList&);
    DoubleList(DoubleList&&) noexcept;
    ~DoubleList();

    inline size_t size() const noexcept;
    inline TNode<T>* head() const noexcept;
    inline TNode<T>* tail() const noexcept;
    inline bool is_empty() const noexcept;

    TNode<T>* push_front(const T&);
    TNode<T>* push_back(const T&);
    TNode<T>* insert(const T&, size_t);

    T pop_front();
    T pop_back();
    T erase(size_t);

    DoubleList& operator=(const DoubleList&);
    DoubleList& operator=(DoubleList&&) noexcept;

    bool operator==(const DoubleList&) const noexcept;
    bool operator!=(const DoubleList&) const noexcept;

    // Iterator:
    template <typename Type, typename NodeType>
    class Iterator {
    private:
        NodeType* _current;

    public:
        explicit Iterator(NodeType* current = nullptr) : _current(current) {}
        Iterator(const Iterator& other) : _current(other._current) {}

        Iterator& operator++() {  // prefix
            if (_current) {
                _current = _current->next;
            }
            return *this;
        }
        Iterator operator++(int) {  // postfix
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        Iterator& operator--() {  // prefix
            if (_current) {
                _current = _current->prev;
            }
            return *this;
        }
        Iterator operator--(int) {  // postfix
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }
        Type& operator*() const { return _current->data; }
        NodeType* operator->() const { return _current; }
        Iterator& operator=(const Iterator& other) {
            _current = other._current;
            return *this;
        }
        Iterator& operator+=(size_t offset) {
            for (size_t i = 0; i < offset && _current; ++i) {
                _current = _current->next;
            }
            return *this;
        }
        Iterator operator+(size_t offset) const {
            Iterator tmp(_current);
            tmp += offset;
            return tmp;
        }
        Iterator& operator-=(size_t offset) {
            for (size_t i = 0; i < offset && _current; ++i) {
                _current = _current->prev;
            }
            return *this;
        }
        Iterator operator-(size_t offset) const {
            Iterator tmp(_current);
            tmp -= offset;
            return tmp;
        }

        bool operator==(const Iterator& it) const noexcept {
            return _current == it._current;
        }
        bool operator!=(const Iterator& it) const noexcept {
            return !(*this == it);
        }
    };

    typedef Iterator<T, TNode<T>> iterator;
    typedef Iterator<const T, const TNode<T>> const_iterator;

    iterator begin() noexcept;
    iterator end() noexcept;
    const_iterator begin() const noexcept;
    const_iterator end() const noexcept;
    const_iterator cbegin() const noexcept;
    const_iterator cend() const noexcept;
    iterator rbegin() noexcept;
    iterator rend() noexcept;
    const_iterator rbegin() const noexcept;
    const_iterator rend() const noexcept;
    const_iterator crbegin() const noexcept;
    const_iterator crend() const noexcept;

private:
    bool is_containing_node(TNode<T>*) const noexcept;
};

template <typename T>
DoubleList<T>::DoubleList()
    : _head(nullptr), _tail(nullptr), _size(0) {
}
template <typename T>
DoubleList<T>::DoubleList(std::initializer_list<T> list)
    : _head(nullptr), _tail(nullptr), _size(0) {
    for (const auto& item : list) {
        push_back(item);
    }
}
template <typename T>
DoubleList<T>::DoubleList(const DoubleList& other)
    : _head(nullptr), _tail(nullptr), _size(0) {
    TNode<T>* current = other._head;
    while (current != nullptr) {
        push_back(current->data);
        current = current->next;
    }
}
template <typename T>
DoubleList<T>::DoubleList(DoubleList&& other) noexcept
    : _head(other._head), _tail(other._tail), _size(other._size) {
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
}
template <typename T>
DoubleList<T>::~DoubleList() {
    TNode<T>* current = _head;
    while (current != nullptr) {
        TNode<T>* next = current->next;
        delete current;
        current = next;
    }
}

template <class T>
inline size_t DoubleList<T>::size() const noexcept {
    return _size;
}
template <class T>
inline TNode<T>* DoubleList<T>::head() const noexcept {
    return _head;
}
template <class T>
inline TNode<T>* DoubleList<T>::tail() const noexcept {
    return _tail;
}
template <class T>
inline bool DoubleList<T>::is_empty() const noexcept {
    return _size == 0;
}

template <typename T>
TNode<T>* DoubleList<T>::push_front(const T& data) {
    TNode<T>* tmp = new TNode<T>(data, _head, nullptr);
    if (is_empty()) {
        _tail = tmp;
    }
    else {
        _head->prev = tmp;
    }
    _head = tmp;
    ++_size;
    return _head;
}
template <typename T>
TNode<T>* DoubleList<T>::push_back(const T& data) {
    TNode<T>* tmp = new TNode<T>(data, nullptr, _tail);
    if (is_empty()) {
        _head = tmp;
    }
    else {
        _tail->next = tmp;
    }
    _tail = tmp;
    ++_size;
    return _tail;
}

template <typename T>
TNode<T>* DoubleList<T>::insert(const T& value, size_t pos) {
    if (pos > _size) {
        throw std::out_of_range("ERROR: Position out of range!");
    }
    if (pos == 0) {
        return push_front(value);
    }
    if (pos == _size) {
        return push_back(value);
    }
    TNode<T>* searcher;
    if (pos < _size / 2) {
        searcher = _head;
        for (size_t i = 0; i < pos; ++i) {
            searcher = searcher->next;
        }
    }
    else {
        searcher = _tail;
        for (size_t i = _size - 1; i > pos; --i) {
            searcher = searcher->prev;
        }
    }
    TNode<T>* new_node = new TNode<T>(value, searcher, searcher->prev);
    (searcher->prev)->next = new_node;
    searcher->prev = new_node;
    ++_size;
    return new_node;
}

template <typename T>
T DoubleList<T>::pop_front() {
    if (is_empty()) {
        throw std::underflow_error("ERROR: TDLList is empty. Can't pop_front!");
    }
    TNode<T>* tmp_to_del = _head;
    T val = tmp_to_del->data;
    _head = _head->next;
    if (_head == nullptr) {
        _tail = nullptr;
    }
    else {
        _head->prev = nullptr;
    }
    delete tmp_to_del;
    --_size;
    return val;
}

template <typename T>
T DoubleList<T>::pop_back() {
    if (is_empty()) {
        throw std::underflow_error("ERROR: TDLList is empty. Can't pop_back!");
    }
    TNode<T>* tmp_to_del = _tail;
    T res = tmp_to_del->data;
    _tail = _tail->prev;
    if (_tail == nullptr) {
        _head = nullptr;
    }
    else {
        _tail->next = nullptr;
    }
    delete tmp_to_del;
    --_size;
    return res;
}
template <typename T>
T DoubleList<T>::erase(size_t pos) {
    if (pos >= _size || is_empty()) {
        throw std::out_of_range("ERROR: Position out of range!");
    }
    if (pos == 0) {
        return pop_front();
    }
    if (pos == _size - 1) {
        return pop_back();
    }
    TNode<T>* tmp_to_del;
    if (pos < _size / 2) {
        tmp_to_del = _head;
        for (size_t i = 0; i < pos; ++i) {
            tmp_to_del = tmp_to_del->next;
        }
    }
    else {
        tmp_to_del = _tail;
        for (size_t i = _size - 1; i > pos; --i) {
            tmp_to_del = tmp_to_del->prev;
        }
    }
    T val = tmp_to_del->data;
    (tmp_to_del->prev)->next = tmp_to_del->next;
    (tmp_to_del->next)->prev = tmp_to_del->prev;
    delete tmp_to_del;
    --_size;
    return val;
}

template <typename T>
DoubleList<T>& DoubleList<T>::operator=(const DoubleList& other) {
    if (this != &other) {
        while (!is_empty()) {
            pop_front();
        }
        TNode<T>* current = other._head;
        while (current != nullptr) {
            push_back(current->data);
            current = current->next;
        }
    }
    return *this;
}
template <typename T>
DoubleList<T>& DoubleList<T>::operator=(DoubleList&& other) noexcept {
    if (this != &other) {
        while (!is_empty()) {
            pop_front();
        }
        _head = other._head;
        _tail = other._tail;
        _size = other._size;
        other._head = nullptr;
        other._tail = nullptr;
        other._size = 0;
    }
    return *this;
}

template <class T>
bool DoubleList<T>::operator==(const DoubleList& other) const noexcept {
    if (_size != other._size) {
        return false;
    }
    TNode<T>* curr1 = _head;
    TNode<T>* curr2 = other._head;
    while (curr1 != nullptr) {
        if (curr1->data != curr2->data) return false;
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    return true;
}
template <class T>
bool DoubleList<T>::operator!=(const DoubleList<T>& other) const noexcept {
    return !(*this == other);
}

template <class T>
bool DoubleList<T>::is_containing_node(TNode<T>* node) const noexcept {
    if (is_empty() || node == nullptr) {
        return false;
    }
    TNode<T>* tmp = _head;
    while (tmp != nullptr) {
        if (tmp == node) {
            return true;
        }
        tmp = tmp->next;
    }
    return false;
}

template <class T>
typename DoubleList<T>::iterator DoubleList<T>::begin() noexcept {
    return iterator(_head);
}

template <class T>
typename DoubleList<T>::iterator DoubleList<T>::end() noexcept {
    return iterator(nullptr);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::begin() const noexcept {
    return const_iterator(_head);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::end() const noexcept {
    return const_iterator(nullptr);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::cbegin() const noexcept {
    return const_iterator(_head);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::cend() const noexcept {
    return const_iterator(nullptr);
}

template <class T>
typename DoubleList<T>::iterator DoubleList<T>::rbegin() noexcept {
    return iterator(_tail);
}

template <class T>
typename DoubleList<T>::iterator DoubleList<T>::rend() noexcept {
    return iterator(nullptr);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::rbegin() const noexcept {
    return const_iterator(_tail);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::rend() const noexcept {
    return const_iterator(nullptr);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::crbegin() const noexcept {
    return const_iterator(_tail);
}

template <class T>
typename DoubleList<T>::const_iterator DoubleList<T>::crend() const noexcept {
    return const_iterator(nullptr);
}


#endif  // LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_