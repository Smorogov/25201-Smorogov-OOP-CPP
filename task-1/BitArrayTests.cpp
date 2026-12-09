#include <stdexcept>
#include <gtest/gtest.h>
#include "BitArray.h"

using std::invalid_argument;
using std::out_of_range;

TEST(BitArrayTest, Constructors) {
    BitArray emptyArr;
    ASSERT_TRUE(emptyArr.empty());
    ASSERT_EQ(0, emptyArr.size());
    ASSERT_EQ("", emptyArr.toString());

    BitArray zeroArr(0, 123);
    ASSERT_TRUE(zeroArr.empty());
    ASSERT_EQ(0, zeroArr.size());

    BitArray small(4, 255);
    ASSERT_EQ(4, small.size());
    ASSERT_EQ("1111", small.toString());
    ASSERT_EQ(4, small.count());

    BitArray eight(8, 5);
    ASSERT_EQ("00000101", eight.toString());
    ASSERT_TRUE(eight[0]);
    ASSERT_FALSE(eight[1]);
    ASSERT_TRUE(eight[2]);
    ASSERT_EQ(2, eight.count());

    BitArray large(70, 5);
    ASSERT_EQ(70, large.size());
    ASSERT_TRUE(large[0]);
    ASSERT_TRUE(large[2]);
    ASSERT_FALSE(large[69]);
}

TEST(BitArrayTest, CopySwapAndAssign) {
    BitArray original(10, 22);
    BitArray copy(original);
    ASSERT_TRUE(copy == original);

    BitArray emptyOrig;
    BitArray emptyCopy(emptyOrig);
    ASSERT_TRUE(emptyCopy.empty());

    BitArray assigned;
    assigned = original;
    ASSERT_TRUE(assigned == original);

    assigned = assigned;
    ASSERT_TRUE(assigned == original);

    BitArray other(4, 3);
    original.swap(other);
    ASSERT_EQ(4, original.size());
    ASSERT_EQ("0011", original.toString());
    ASSERT_EQ(10, other.size());
    ASSERT_EQ("0000010110", other.toString());
}

TEST(BitArrayTest, ResizeAndClear) {
    BitArray arr;

    arr.resize(5, true);
    ASSERT_EQ(5, arr.size());
    ASSERT_EQ("11111", arr.toString());

    arr.resize(10, false);
    ASSERT_EQ("0000011111", arr.toString());

    arr.resize(3);
    ASSERT_EQ("111", arr.toString());
    ASSERT_EQ(3, arr.count());

    arr.resize(40, true);
    ASSERT_EQ(40, arr.size());
    ASSERT_EQ(40, arr.count());

    arr.resize(10);
    ASSERT_EQ(10, arr.size());
    ASSERT_EQ(10, arr.count());

    arr.clear();
    ASSERT_TRUE(arr.empty());
    ASSERT_EQ(0, arr.size());
}

TEST(BitArrayTest, PushBack) {
    BitArray arr;
    for (int i = 0; i < 65; i++) {
        arr.pushBack(i % 2 == 0);
    }

    ASSERT_EQ(65, arr.size());
    ASSERT_TRUE(arr[0]);
    ASSERT_FALSE(arr[1]);
    ASSERT_FALSE(arr[31]);
    ASSERT_TRUE(arr[32]);
    ASSERT_FALSE(arr[63]);
    ASSERT_TRUE(arr[64]);
}

TEST(BitArrayTest, BitAccess) {
    BitArray arr(40);

    ASSERT_FALSE(arr[0]);

    arr[0] = true;
    ASSERT_TRUE(arr[0]);

    arr[31] = true;
    arr[32] = true;
    arr[39] = true;

    ASSERT_TRUE(arr[31]);
    ASSERT_TRUE(arr[32]);
    ASSERT_TRUE(arr[39]);
    ASSERT_EQ(4, arr.count());

    arr[31] = false;
    arr[39] = false;

    ASSERT_FALSE(arr[31]);
    ASSERT_FALSE(arr[39]);
    ASSERT_EQ(2, arr.count());

    ASSERT_THROW(arr[-1] = true, std::out_of_range);
    ASSERT_THROW(arr[40] = true, std::out_of_range);
}

TEST(BitArrayTest, SetResetAnyNoneCount) {
    BitArray arr(40);
    ASSERT_FALSE(arr.any());
    ASSERT_TRUE(arr.none());
    ASSERT_EQ(0, arr.count());

    arr.set(0);
    arr.set(39, true);
    ASSERT_TRUE(arr.any());
    ASSERT_FALSE(arr.none());
    ASSERT_EQ(2, arr.count());

    arr.set(0, false);
    ASSERT_FALSE(arr[0]);
    arr.reset(39);
    ASSERT_TRUE(arr.none());

    arr.set();
    ASSERT_EQ(40, arr.count());

    arr.reset();
    ASSERT_EQ(0, arr.count());
}

TEST(BitArrayTest, BitwiseOperators) {
    BitArray a(4, 12);
    BitArray b(4, 10);

    ASSERT_EQ("1000", (a & b).toString());
    ASSERT_EQ("1110", (a | b).toString());
    ASSERT_EQ("0110", (a ^ b).toString());
    ASSERT_EQ("0011", (~a).toString());

    BitArray c(a);
    ASSERT_TRUE(c == a);
    ASSERT_FALSE(c != a);
    ASSERT_TRUE(a != b);

    BitArray diffSize(5, 12);
    ASSERT_FALSE(a == diffSize);
    ASSERT_TRUE(a != diffSize);

    BitArray largeA(40);
    largeA.set(0);
    largeA.set(31);
    largeA.set(32);
    largeA.set(39);

    BitArray largeB(40);
    largeB.set(1);
    largeB.set(31);
    largeB.set(33);
    largeB.set(39);

    BitArray andResult = largeA & largeB;
    ASSERT_EQ(2, andResult.count());
    ASSERT_TRUE(andResult[31]);
    ASSERT_TRUE(andResult[39]);
    ASSERT_FALSE(andResult[0]);
    ASSERT_FALSE(andResult[32]);

    BitArray orResult = largeA | largeB;
    ASSERT_EQ(6, orResult.count());
    ASSERT_TRUE(orResult[0]);
    ASSERT_TRUE(orResult[1]);
    ASSERT_TRUE(orResult[31]);
    ASSERT_TRUE(orResult[32]);
    ASSERT_TRUE(orResult[33]);
    ASSERT_TRUE(orResult[39]);

    BitArray xorResult = largeA ^ largeB;
    ASSERT_EQ(4, xorResult.count());
    ASSERT_TRUE(xorResult[0]);
    ASSERT_TRUE(xorResult[1]);
    ASSERT_FALSE(xorResult[31]);
    ASSERT_TRUE(xorResult[32]);
    ASSERT_TRUE(xorResult[33]);
    ASSERT_FALSE(xorResult[39]);

    ASSERT_TRUE(largeA[0]);
    ASSERT_TRUE(largeA[31]);
    ASSERT_TRUE(largeA[32]);
    ASSERT_TRUE(largeA[39]);
    ASSERT_TRUE(largeB[1]);
    ASSERT_TRUE(largeB[31]);
    ASSERT_TRUE(largeB[33]);
    ASSERT_TRUE(largeB[39]);
}

TEST(BitArrayTest, Shifts) {
    BitArray emptyArr;
    ASSERT_EQ(0, (emptyArr << 3).size());
    ASSERT_EQ(0, (emptyArr >> 3).size());

    BitArray a(40);
    a.set(0);
    a.set(31);

    ASSERT_TRUE((a << 0) == a);
    ASSERT_TRUE((a >> 0) == a);

    BitArray left1 = a << 1;
    ASSERT_FALSE(left1[0]);
    ASSERT_TRUE(left1[1]);
    ASSERT_FALSE(left1[31]);
    ASSERT_TRUE(left1[32]);
    ASSERT_EQ(2, left1.count());

    BitArray left32 = a << 32;
    ASSERT_TRUE(left32[32]);
    ASSERT_EQ(1, left32.count());

    BitArray leftAll = a << 40;
    ASSERT_TRUE(leftAll.none());

    BitArray leftAssign(a);
    leftAssign <<= 1;
    ASSERT_FALSE(leftAssign[0]);
    ASSERT_TRUE(leftAssign[1]);
    ASSERT_FALSE(leftAssign[31]);
    ASSERT_TRUE(leftAssign[32]);
    ASSERT_EQ(2, leftAssign.count());
    ASSERT_TRUE(a[0]);
    ASSERT_TRUE(a[31]);

    BitArray b(40);
    b.set(32);
    b.set(39);

    BitArray right1 = b >> 1;
    ASSERT_TRUE(right1[31]);
    ASSERT_TRUE(right1[38]);
    ASSERT_EQ(2, right1.count());

    BitArray right32 = b >> 32;
    ASSERT_TRUE(right32[0]);
    ASSERT_TRUE(right32[7]);
    ASSERT_EQ(2, right32.count());

    BitArray right35 = b >> 35;
    ASSERT_TRUE(right35[4]);
    ASSERT_EQ(1, right35.count());

    BitArray rightAll = b >> 45;
    ASSERT_TRUE(rightAll.none());

    BitArray rightAssign(b);
    rightAssign >>= 1;
    ASSERT_TRUE(rightAssign[31]);
    ASSERT_TRUE(rightAssign[38]);
    ASSERT_EQ(2, rightAssign.count());
    ASSERT_TRUE(b[32]);
    ASSERT_TRUE(b[39]);
}

TEST(BitArrayTest, Exceptions) {
    ASSERT_THROW(BitArray(-1), invalid_argument);

    BitArray arr(10);
    ASSERT_THROW(arr.resize(-5), invalid_argument);

    ASSERT_THROW(arr.set(-1), out_of_range);
    ASSERT_THROW(arr.set(10), out_of_range);
    ASSERT_THROW(arr.reset(-1), out_of_range);
    ASSERT_THROW(arr.reset(10), out_of_range);
    ASSERT_THROW(arr[-1], out_of_range);
    ASSERT_THROW(arr[10], out_of_range);

    BitArray other(5);
    ASSERT_THROW(arr &= other, invalid_argument);
    ASSERT_THROW(arr |= other, invalid_argument);
    ASSERT_THROW(arr ^= other, invalid_argument);
    ASSERT_THROW(arr & other, invalid_argument);
    ASSERT_THROW(arr | other, invalid_argument);
    ASSERT_THROW(arr ^ other, invalid_argument);

    ASSERT_THROW(arr <<= -1, invalid_argument);
    ASSERT_THROW(arr >>= -1, invalid_argument);
    ASSERT_THROW(arr << -1, invalid_argument);
    ASSERT_THROW(arr >> -1, invalid_argument);
}
