#pragma once
#include <memory_resource>
#include <list>
#include <cstddef>
#include <cassert>

class FixedBlockMemoryResource : public std::pmr::memory_resource {
public:
    explicit FixedBlockMemoryResource(size_t block_size, size_t block_count)
        : block_size_(block_size), block_count_(block_count)
    {
        total_size_ = block_size_ * block_count_;
        buffer_ = ::operator new(total_size_);

        char* p = static_cast<char*>(buffer_);
        for (size_t i = 0; i < block_count_; ++i) {
            free_blocks_.push_back(p + i * block_size_);
        }
    }
    ~FixedBlockMemoryResource() override {
        ::operator delete(buffer_);
    }

protected:
    void* do_allocate(size_t bytes, size_t alignment) override {
        assert(bytes <= block_size_ && "Request exceeds block size!");
        if (free_blocks_.empty())
            throw std::bad_alloc();
        void* ptr = free_blocks_.front();
        free_blocks_.pop_front();
        allocated_blocks_.push_back(ptr);
        return ptr;
    }

    void do_deallocate(void* p, size_t, size_t) override {
        free_blocks_.push_front(p);
    }

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

private:
    size_t block_size_;
    size_t block_count_;
    size_t total_size_;
    void* buffer_;
    std::list<void*> free_blocks_;
    std::list<void*> allocated_blocks_;
};
