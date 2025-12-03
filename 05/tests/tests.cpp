#include <gtest/gtest.h>
#include "../src/Deserializer.h"
#include "../src/Serializer.h"



struct Data 
{
    uint64_t a;
    bool b;
    uint64_t c;

    template <class Serializer>
    Error serialize(Serializer &serializer)
    {
        return serializer(a, b, c);
    }

    template <class Deserializer>
    Error deserialize(Deserializer &deserializer)
    {
        return deserializer(a, b, c);
    }
};

TEST(DataTest, Test)
{
    Data x{1, true, 2};
    Data y{0, false, 0};

    std::stringstream stream;
    Serializer serializer(stream);
    serializer.save(x);
    Deserializer deserializer(stream);
    deserializer.load(y);
    EXPECT_EQ(x.a == y.a, true);
    EXPECT_EQ(x.b == y.b, true);
    EXPECT_EQ(x.c == y.c, true);

}

TEST(DataTest, TestMagomed)
{
    std::stringstream stream("1b true 2");
    Deserializer d(stream);
    Data y{0, false, 0};
    EXPECT_EQ(d.load(y), Error::CorruptedArchive);

}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();

}