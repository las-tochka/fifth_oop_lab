#include <gtest/gtest.h>
#include <memory_resource>
#include <vector>
#include "../fixed_block_memory_resource.hpp"
#include "../pmr_stack.hpp"

struct Person {
    std::string name;
    int age;
    double height;
    Person(std::string n, int a, double h)
        : name(std::move(n)), age(a), height(h) {}
};

TEST(FixedBlockMemoryResourceTest, BasicAllocateDeallocate) {
    FixedBlockMemoryResource mem(64, 3);
    std::pmr::polymorphic_allocator<int> alloc(&mem);

    int* a = alloc.allocate(1);
    int* b = alloc.allocate(1);
    EXPECT_NE(a, nullptr);
    EXPECT_NE(b, nullptr);
    EXPECT_NE(a, b);

    alloc.deallocate(a, 1);
    alloc.deallocate(b, 1);
}

TEST(FixedBlockMemoryResourceTest, ReuseAfterDeallocate) {
    FixedBlockMemoryResource mem(64, 3);
    std::pmr::polymorphic_allocator<int> alloc(&mem);
    int* a = alloc.allocate(1);
    alloc.deallocate(a, 1);
    int* b = alloc.allocate(1);
    EXPECT_EQ(a, b);
}


TEST(FixedBlockMemoryResourceTest, AllocationLimit) {
    FixedBlockMemoryResource mem(32, 2);
    std::pmr::polymorphic_allocator<int> alloc(&mem);

    (void)alloc.allocate(1);
    (void)alloc.allocate(1);

    EXPECT_THROW({
        auto* ptr = alloc.allocate(1);
        (void)ptr;
    }, std::bad_alloc);
}

TEST(PmrStackTest, PushPopInt) {
    FixedBlockMemoryResource mem(32, 20);
    pmr_stack<int> st(&mem);

    EXPECT_TRUE(st.empty());

    st.push(10);
    st.push(20);
    st.push(30);
    EXPECT_EQ(st.top(), 30);
    st.pop();
    EXPECT_EQ(st.top(), 20);
    st.pop();
    EXPECT_EQ(st.top(), 10);
    st.pop();
    EXPECT_TRUE(st.empty());
}

TEST(PmrStackTest, IteratorTraversalInt) {
    FixedBlockMemoryResource mem(32, 20);
    pmr_stack<int> st(&mem);
    st.push(1);
    st.push(2);
    st.push(3);

    std::vector<int> result;
    for (int x : st)
        result.push_back(x);

    ASSERT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 3);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 1);
}

TEST(PmrStackTest, PushPopPerson) {
    FixedBlockMemoryResource mem(128, 10);
    pmr_stack<Person> st(&mem);

    st.push(Person{"Alice",20,1.60});
    st.push(Person{"Bob",30,1.75});

    EXPECT_EQ(st.top().name, "Bob");
    EXPECT_EQ(st.top().age, 30);
    st.pop();

    EXPECT_EQ(st.top().name, "Alice");
    EXPECT_EQ(st.top().age, 20);
}

TEST(PmrStackTest, IteratorTraversalPerson) {
    FixedBlockMemoryResource mem(128, 10);
    pmr_stack<Person> st(&mem);

    st.push(Person{"A",10,1.3});
    st.push(Person{"B",20,1.7});
    std::vector<std::string> names;

    for (auto& x : st)
        names.push_back(x.name);

    ASSERT_EQ(names.size(), 2);
    EXPECT_EQ(names[0], "B");
    EXPECT_EQ(names[1], "A");
}


TEST(IteratorTest, ForwardIterator) {
    using It = pmr_stack<int>::iterator;
    using Cat = std::iterator_traits<It>::iterator_category;

    bool is_forward = std::is_same_v<Cat, std::forward_iterator_tag>;
    EXPECT_TRUE(is_forward);
}
