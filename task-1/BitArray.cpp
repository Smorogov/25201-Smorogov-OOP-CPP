//
// Created by smoro on 26.10.2026.
//

#include "BitArray.h"
#include <stdexcept>

using std::string;
using std::invalid_argument;
using std::out_of_range;

int BitArray::blocksCount(int bits) {
    return (bits + 31) / 32;
}

void BitArray::trimUnusedBits() {
    int rem = length % 32;

    if (rem != 0) {
        uint32_t mask = (1u << rem) - 1u;
        arr[length / 32] &= mask;
    }
}

void BitArray::reserve(int minCapacity) {
    if (minCapacity <= capacity) {
        return;
    }
    int newBlocks = blocksCount(minCapacity);
    int newCapacity = newBlocks * 32;
    uint32_t* newArr = new uint32_t[newBlocks]();
    int oldBlocks = blocksCount(length);
    for (int i = 0; i < oldBlocks; i++) {
        newArr[i] = arr[i];
    }
    delete[] arr;

    arr = newArr;
    capacity = newCapacity;
}

BitArray::BitArray() {
    arr = nullptr;
    length = 0;
    capacity = 0;
}

BitArray::~BitArray() {
    delete[] arr;
}

BitArray::BitArray(int numBits, unsigned long value) {
    arr = nullptr;
    length = 0;
    capacity = 0;

    if (numBits < 0) {
        throw invalid_argument("Negative size");
    }
    if (numBits == 0) {
        return;
    }

    length = numBits;
    int blocks = blocksCount(numBits);
    capacity = blocks * 32;
    arr = new uint32_t[blocks]();
    int valueBits = (int)sizeof(unsigned long) * 8;
    int bitsToCopy = numBits;
    if (bitsToCopy > valueBits) {
        bitsToCopy = valueBits;
    }

    for (int i = 0; i < bitsToCopy; i++) {
        if ((value >> i) & 1UL) {
            arr[i / 32] |= (1u << (i % 32));
        }
    }
}
BitArray::BitArray(const BitArray& b) {
    arr = nullptr;
    length = b.length;
    capacity = 0;
    if (length == 0) {
        return;
    }
    int blocks = blocksCount(length);
    capacity = blocks * 32;
    arr = new uint32_t[blocks];
    for (int i = 0; i < blocks; i++) {
        arr[i] = b.arr[i];
    }
}

void BitArray::swap(BitArray& b) {
    uint32_t* tempArr = arr;
    arr = b.arr;
    b.arr = tempArr;

    int tempLength = length;
    length = b.length;
    b.length = tempLength;

    int tempCapacity = capacity;
    capacity = b.capacity;
    b.capacity = tempCapacity;
}

BitArray& BitArray::operator=(const BitArray& b) {
    BitArray temp(b);
    swap(temp);
    return *this;
}

void BitArray::resize(int numBits, bool value) {
    if (numBits < 0) {
        throw invalid_argument("Negative size");
    }
    int oldLength = length;
    reserve(numBits);
    length = numBits;
    if (numBits > oldLength && value) {
        for (int i = oldLength; i < numBits; i++) {
            set(i, true);
        }
    }else if (numBits < oldLength) {
        int newBlocks = blocksCount(numBits);
        int oldBlocks = blocksCount(oldLength);
        for (int i = newBlocks; i < oldBlocks; i++) {
            arr[i] = 0u;
        }
        trimUnusedBits();
    }
}

void BitArray::clear() {
    int blocks = blocksCount(length);

    for (int i = 0; i < blocks; i++) {
        arr[i] = 0u;
    }

    length = 0;
}

void BitArray::pushBack(bool bit) {
    if (length == capacity) {
        int newCapacity;
        if (capacity == 0) {
            newCapacity = 32;
        }else {
            newCapacity = capacity * 2;
        }
        reserve(newCapacity);
    }
    length++;
    set(length - 1, bit);
}

BitArray& BitArray::operator&=(const BitArray& b) {
    if (length != b.length) {
        throw invalid_argument("Different array sizes");
    }
    int blocks = blocksCount(length);
    for (int i = 0; i < blocks; i++) {
        arr[i] &= b.arr[i];
    }
    return *this;
}

BitArray& BitArray::operator|=(const BitArray& b) {
    if (length != b.length) {
        throw invalid_argument("Different array sizes");
    }
    int blocks = blocksCount(length);
    for (int i = 0; i < blocks; i++) {
        arr[i] |= b.arr[i];
    }
    return *this;
}

BitArray& BitArray::operator^=(const BitArray& b) {
    if (length != b.length) {
        throw invalid_argument("Different array sizes");
    }
    int blocks = blocksCount(length);
    for (int i = 0; i < blocks; i++) {
        arr[i] ^= b.arr[i];
    }
    return *this;
}

BitArray& BitArray::operator<<=(int n) {
    if (n < 0) {
        throw invalid_argument("Negative shift");
    }
    if (n == 0 || length == 0) {
        return *this;
    }
    if (n >= length) {
        return reset();
    }
    int blocks = blocksCount(length);
    int blockShift = n / 32;
    int bitShift = n % 32;
    if (bitShift == 0) {
        for (int i = blocks - 1; i >= blockShift; i--) {
            arr[i] = arr[i - blockShift];
        }
    }else {
        for (int i = blocks - 1; i > blockShift; i--) {
            arr[i] = (arr[i - blockShift] << bitShift) |
                (arr[i - blockShift - 1] >> (32 - bitShift));
        }
        arr[blockShift] = arr[0] << bitShift;
    }
    for (int i = 0; i < blockShift; i++) {
        arr[i] = 0u;
    }
    trimUnusedBits();
    return *this;
}

BitArray& BitArray::operator>>=(int n) {
    if (n < 0) {
        throw invalid_argument("Negative shift");
    }
    if (n == 0 || length == 0) {
        return *this;
    }
    if (n >= length) {
        return reset();
    }
    int blocks = blocksCount(length);
    int blockShift = n / 32;
    int bitShift = n % 32;
    int last = blocks - 1 - blockShift;
    if (bitShift == 0) {
        for (int i = 0; i <= last; i++) {
            arr[i] = arr[i + blockShift];
        }
    }else {
        for (int i = 0; i < last; i++) {
            arr[i] = (arr[i + blockShift] >> bitShift) |
                     (arr[i + blockShift + 1] << (32 - bitShift));
        }
        arr[last] = arr[blocks - 1] >> bitShift;
    }
    for (int i = last + 1; i < blocks; i++) {
        arr[i] = 0u;
    }
    return *this;
}

BitArray BitArray::operator<<(int n) const {
    BitArray res(*this);
    res <<= n;
    return res;
}

BitArray BitArray::operator>>(int n) const {
    BitArray res(*this);
    res >>= n;
    return res;
}

BitArray& BitArray::set(int n, bool val) {
    if (n < 0 || n >= length) {
        throw out_of_range("Index out of range");
    }
    uint32_t mask = 1u << (n % 32);
    if (val) {
        arr[n / 32] |= mask;
    }else {
        arr[n / 32] &= ~mask;
    }
    return *this;
}

BitArray& BitArray::set() {
    int blocks = blocksCount(length);
    for (int i = 0; i < blocks; i++) {
        arr[i] = ~0u;
    }
    trimUnusedBits();
    return *this;
}

BitArray& BitArray::reset(int n) {
    return set(n, false);
}

BitArray& BitArray::reset() {
    int blocks = blocksCount(length);
    for (int i = 0; i < blocks; i++) {
        arr[i] = 0u;
    }
    return *this;
}

bool BitArray::any() const {
    int blocks = blocksCount(length);
    for (int i = 0; i < blocks; i++) {
        if (arr[i] != 0u) {
            return true;
        }
    }
    return false;
}

bool BitArray::none() const {
    return !any();
}

BitArray BitArray::operator~() const {
    BitArray res(*this);
    int blocks = blocksCount(res.length);
    for (int i = 0; i < blocks; i++) {
        res.arr[i] = ~res.arr[i];
    }
    res.trimUnusedBits();
    return res;
}

int BitArray::count() const {
    int res = 0;
    for (int i = 0; i < length; i++) {
        if (operator[](i)) {
            res++;
        }
    }
    return res;
}

BitArray::BitAccess::BitAccess(BitArray& array, int index) :array(&array), index(index) {
}

BitArray::BitAccess& BitArray::BitAccess::operator=(bool value) {
    array->set(index, value);
    return *this;
}
BitArray::BitAccess::operator bool() const {
    const BitArray& constArray = *array;
    return constArray[index];
}

BitArray::BitAccess BitArray::operator[](int i) {
    if (i < 0 || i >= length) {
        throw out_of_range("Index out of range");
    }
    return BitAccess(*this, i);
}

bool BitArray::operator[](int i) const {
    if (i < 0 || i >= length) {
        throw out_of_range("Index out of range");
    }
    return ((arr[i / 32] >> (i % 32)) & 1u) != 0u;
}

int BitArray::size() const {
    return length;
}

bool BitArray::empty() const {
    return length == 0;
}

string BitArray::toString() const {
    string res = "";
    for (int i = length - 1; i >= 0; i--) {
        if (operator[](i)) {
            res += '1';
        }else {
            res += '0';
        }
    }
    return res;
}

bool operator==(const BitArray& a, const BitArray& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (int i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const BitArray& a, const BitArray& b) {
    return !(a == b);
}

BitArray operator&(const BitArray& b1, const BitArray& b2) {
    BitArray res(b1);
    res &= b2;
    return res;
}

BitArray operator|(const BitArray& b1, const BitArray& b2) {
    BitArray res(b1);
    res |= b2;
    return res;
}

BitArray operator^(const BitArray& b1, const BitArray& b2) {
    BitArray res(b1);
    res ^= b2;
    return res;
}
