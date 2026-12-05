
#ifndef TASK_1_BITARRAY_H
#define TASK_1_BITARRAY_H

#include <cstdint>
#include <string>

class BitArray {
public:
    /// Class for accessing and changing a single bit.
    class BitAccess {
    public:
        /// Creates access to a bit at the given index.
        BitAccess(BitArray& array, int index);
        /// Sets the bit to the given value.
        BitAccess& operator=(bool value);
        /// Returns the current value of the bit.
        operator bool() const;
    private:
        /// Pointer to the original BitArray.
        BitArray* array;
        /// Index of the bit.
        int index;
    };
    /// Creates an empty bit array.
    BitArray();

    /// Frees the memory.
    ~BitArray();

    /// Creates an array with numBits bits.
    /// The first bits are initialized using value.
    /// @param numBits Number of bits.
    /// @param value Initial value.
    /// @throw std::invalid_argument If numBits is negative.
    explicit BitArray(int numBits, unsigned long value = 0);

    /// Creates a copy of another array.
    BitArray(const BitArray& b);

    /// Swaps two bit arrays.
    void swap(BitArray& b);

    /// Copies another array.
    BitArray& operator=(const BitArray& b);

    /// Changes the array size.
    /// New bits are set to value.
    /// @throw std::invalid_argument If numBits is negative.
    void resize(int numBits, bool value = false);

    /// Removes all bits.
    void clear();

    /// Adds a new bit to the end of the array.
    void pushBack(bool bit);

    /// Performs bitwise AND.
    /// Both arrays must have the same size.
    /// @throw std::invalid_argument If sizes are different.
    BitArray& operator&=(const BitArray& b);

    /// Performs bitwise OR.
    /// Both arrays must have the same size.
    /// @throw std::invalid_argument If sizes are different.
    BitArray& operator|=(const BitArray& b);

    /// Performs bitwise XOR.
    /// Both arrays must have the same size.
    /// @throw std::invalid_argument If sizes are different.
    BitArray& operator^=(const BitArray& b);

    /// Shifts bits to the left.
    /// New bits are filled with zeros.
    /// @throw std::invalid_argument If n is negative.
    BitArray& operator<<=(int n);

    /// Shifts bits to the right.
    /// New bits are filled with zeros.
    /// @throw std::invalid_argument If n is negative.
    BitArray& operator>>=(int n);

    /// Returns a copy shifted to the left.
    /// @throw std::invalid_argument If n is negative.
    BitArray operator<<(int n) const;

    /// Returns a copy shifted to the right.
    ///     @throw std::invalid_argument If n is negative.
    BitArray operator>>(int n) const;

    /// Sets the bit at index n.
    /// @throw std::out_of_range If the index is invalid.
    BitArray& set(int n, bool val = true);

    /// Sets all bits to true.
    BitArray& set();

    /// Sets the bit at index n to false.
    /// @throw std::out_of_range If the index is invalid.
    BitArray& reset(int n);

    /// Sets all bits to false.
    BitArray& reset();

    /// Returns true if at least one bit is true.
    bool any() const;

    /// Returns true if all bits are false.
    bool none() const;

    /// Returns a copy with all bits inverted.
    BitArray operator~() const;

    /// Returns the number of true bits.
    int count() const;

    /// Returns access to a bit at the given index.
    BitAccess operator[](int i);

    /// Returns the value of a bit at the given index.
    bool operator[](int i) const;

    /// Returns the number of bits.
    int size() const;

    /// Returns true if the array is empty.
    bool empty() const;

    /// Returns the array as a string.
    std::string toString() const;

private:
    uint32_t* arr;  // Stores bits in 32-bit blocks
    int length;     // Current number of bits
    int capacity;   // Maximum number of bits without allocation

    /// Returns the number of blocks needed.
    static int blocksCount(int bits);

    /// Clears unused bits in the last block.
    void trimUnusedBits();

    /// Allocates more memory if needed.
    void reserve(int minCapacity);
};

/// Compares two bit arrays.
bool operator==(const BitArray& a, const BitArray& b);

/// Checks if two bit arrays are different.
bool operator!=(const BitArray& a, const BitArray& b);

/// Returns the bitwise AND of two arrays.
BitArray operator&(const BitArray& b1, const BitArray& b2);

/// Returns the bitwise OR of two arrays.
BitArray operator|(const BitArray& b1, const BitArray& b2);

/// Returns the bitwise XOR of two arrays.
BitArray operator^(const BitArray& b1, const BitArray& b2);

#endif // TASK_1_BITARRAY_H

