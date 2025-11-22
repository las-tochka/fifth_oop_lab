#pragma once
#include <memory_resource>
#include <utility>
#include <iterator>

template<typename T>
class pmr_stack {
private:
    struct Node {
        T value;
        Node* next = nullptr;
    };

    using allocator_type = std::pmr::polymorphic_allocator<Node>;
    Node* top_ = nullptr;
    allocator_type alloc_;

public:
    explicit pmr_stack(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : alloc_(mr)
    {}

    ~pmr_stack() {
        while (!empty()) pop();
    }

    void push(const T& value) {
        Node* n = alloc_.template allocate_object<Node>();
        alloc_.template construct(&n->value, value);
        n->next = top_;
        top_ = n;
    }

    void push(T&& value) {
        Node* n = alloc_.template allocate_object<Node>();

        alloc_.template construct(&n->value, std::move(value));
        n->next = top_;
        top_ = n;
    }

    void pop() {
        if (!top_) return;
        Node* old = top_;
        top_ = old->next;
        std::allocator_traits<allocator_type>::destroy(alloc_, &old->value);
        alloc_.deallocate_object(old);
    }

    T& top() { return top_->value; }
    const T& top() const { return top_->value; }

    bool empty() const { return top_ == nullptr; }

    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = T&;
        using pointer = T*;

        iterator(Node* ptr) : node_(ptr) {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &node_->value; }

        iterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp(*this);
            node_ = node_->next;
            return tmp;
        }

        bool operator==(const iterator& other) const { return node_ == other.node_; }
        bool operator!=(const iterator& other) const { return node_ != other.node_; }

    private:
        Node* node_;
    };

    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = const T&;
        using pointer = const T*;

        const_iterator(const Node* ptr) : node_(ptr) {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &node_->value; }

        const_iterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp(*this);
            node_ = node_->next;
            return tmp;
        }

        bool operator==(const const_iterator& other) const { return node_ ==other.node_; }
        bool operator!=(const const_iterator& other) const { return node_ != other.node_; }

    private:
        const Node* node_;
    };
    iterator begin() {return iterator(top_); }
    iterator end() { return iterator(nullptr); }

    const_iterator begin() const {  return const_iterator(top_); }
    const_iterator end() const { return const_iterator(nullptr); }
    const_iterator cbegin() const { return const_iterator(top_); }
    const_iterator cend() const { return const_iterator(nullptr); }
};
