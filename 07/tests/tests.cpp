#include <gtest/gtest.h>
#include "../src/avl.h"

TEST(AVLTest, InsertAndFind) {
    avl<int, std::string> tree;
    tree.insert(10, "ten");
    tree.insert(20, "twenty");

    tree.insert(5, "five");
    std::size_t expected_size = 3;
    EXPECT_EQ(tree.size(), expected_size);
    EXPECT_EQ((*tree.find(10)).pr.second, "ten");
    EXPECT_EQ((*tree.find(20)).pr.second, "twenty");
    EXPECT_EQ((*tree.find(5)).pr.second, "five");
    EXPECT_EQ(tree.find(15), tree.end());
}

TEST(AVLTest, ContainsAndRemove) {
    avl<int, std::string> tree;
    tree.insert(10, "ten");
    tree.insert(20, "twenty");
    tree.insert(5, "five");

    EXPECT_EQ(tree.contains(10, "ten"), true);
    EXPECT_EQ(tree.contains(10, "tenten"), false);
    EXPECT_EQ(tree.contains(4, "bla"), false);

    tree.erase(5);
    std::size_t expected_size = 2;
    EXPECT_EQ(tree.size(), expected_size);
    EXPECT_EQ(tree.at(10), "ten");
    try {
        tree.at(9);
    } 
    catch (std::out_of_range& e) {
        EXPECT_STREQ(e.what(), "Key not found");
    }
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();

}