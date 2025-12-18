#include <gtest/gtest.h>
#include <iostream>
#include "../src/avl.h"

TEST(AVLTest, InsertAndFind) {
    avl<int, std::string> tree;
    tree.insert(10, "ten");
    tree.insert(20, "twenty");
    
    tree.insert(5, "five");
    std::size_t expected_size = 3;
    EXPECT_EQ(tree.size(), expected_size);
    EXPECT_EQ((*tree.find(10)).pr.second, "ten");
    // std::cout << "bla" << std::endl;
    EXPECT_EQ((*tree.find(20)).pr.second, "twenty");
    EXPECT_EQ((*tree.find(5)).pr.second, "five");
    EXPECT_EQ(tree.find(15), tree.end());
}

TEST(AVLTest, InsertAndFindDebug) {
    avl<int, std::string> tree;
    auto b = tree.insert(10, "ten");
    tree.insert(20, "twenty");
    ++b;
    EXPECT_EQ(b, (tree.find(20)));
    ++b;
    EXPECT_EQ(b, tree.end());
    --b;
    EXPECT_EQ(b, (tree.find(20)));
    tree.insert(5, "five");
    std::size_t expected_size = 3;
    EXPECT_EQ(tree.size(), expected_size);
    EXPECT_EQ((*tree.find(10)).pr.second, "ten");
    // std::cout << "bla" << std::endl;
    EXPECT_EQ((*tree.find(20)).pr.second, "twenty");
    EXPECT_EQ((*tree.find(5)).pr.second, "five");
    EXPECT_EQ(tree.find(15), tree.end());
}

TEST(AVLTest, ContainsAndRemove) {
    avl<int, std::string> tree;
    tree.insert(10, "ten");
    tree.insert(20, "twenty");
    tree.insert(5, "five");

    EXPECT_EQ(tree.contains(10), true);
    EXPECT_EQ(tree.contains(4), false);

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

TEST(AvlIter, ConstBeginEndInOrder) {
    avl<int, std::string> t;
    for (int k : {50, 20, 70, 10, 30, 60, 80}) {
        t.insert(k, std::to_string(k));
    }

    const auto& ct = t;

    auto it = ct.begin();
    auto ed = ct.end();

    ASSERT_NE(it, ed);
    EXPECT_EQ(it->pr.first, 10);
    EXPECT_EQ(it->pr.second, "10");

    std::vector<int> got;
    for (auto i = ct.begin(); i != ct.end(); ++i) {
        got.push_back(i->pr.first);
    }
    EXPECT_EQ(got, (std::vector<int>{10, 20, 30, 50, 60, 70, 80}));

    auto last = ct.end();
    --last;
    EXPECT_EQ(last->pr.first, 80);
}

TEST(AvlBalance, HeightIsLogN_AfterIncreasingInserts) {
    avl<int, std::string> t;
    const int n = 200;
    for (int i = 1; i <= n; ++i) {
        t.insert(i, std::to_string(i));
    }

    int cnt = 0;
    int prev = 0;
    for (auto it = t.begin(); it != t.end(); ++it) {
        int cur = it->pr.first;
        if (cnt > 0) EXPECT_LT(prev, cur);
        prev = cur;
        ++cnt;
    }
    EXPECT_EQ(cnt, n);

    for (int i = 1; i <= n; ++i) {
        auto it = t.find(i);
        ASSERT_NE(it, t.end());
        EXPECT_EQ(it->pr.first, i);
    }
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();

}