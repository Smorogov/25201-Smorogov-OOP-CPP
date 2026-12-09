#include <iostream>
#include "BitArray.h"

int main() {
    BitArray arr(8, 5);
    std::cout << arr.toString() << std::endl;
    arr.set(1, true);
    std::cout <<  arr.toString() << std::endl;
    arr[3] = true;
    std::cout << arr.toString() << std::endl;
    arr[1] = false;
    std::cout << arr.toString() << std::endl;
    bool bit = arr[3];
    std::cout << std::boolalpha << bit << std::endl;

    return 0;
}

