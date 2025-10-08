#include "../src/Allocator.h"

#include <gtest/gtest.h>

TEST(AllocatorTest, IsBadLength)
{
    MyAllocator<char> mock;
    EXPECT_THROW(
        {try
        {
            mock.makeAllocator(std::numeric_limits<std::size_t>::max());
        }
        catch(const std::bad_array_new_length& e)
        {
            throw;
        }}, std::bad_array_new_length);

}

TEST(AllocatorTest, IsEnoughPlace)
{
    MyAllocator<char> mock;
    mock.makeAllocator(8);
    EXPECT_EQ(nullptr, mock.alloc(9));
    EXPECT_NE(nullptr, mock.alloc(8));
}

TEST(AllocatorTest, IsResetWorks)
{
    MyAllocator<char> a;
    a.makeAllocator(10);
    char* ptr1 = a.alloc(4);
    EXPECT_NE(ptr1, nullptr);

    char* ptr2 = a.alloc(6);
    EXPECT_NE(ptr2, nullptr);

    a.reset();
    char* ptr3 = a.alloc(3);
    EXPECT_NE(ptr3, nullptr);
    EXPECT_EQ(ptr3, ptr1);
}

TEST(AllocatorTest, IsFullCapacity)
{
    MyAllocator<char> a;
    a.makeAllocator(10);
    char* ptr1 = a.alloc(4);
    EXPECT_NE(ptr1, nullptr);

    char* ptr2 = a.alloc(7);
    EXPECT_EQ(ptr2, nullptr);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}