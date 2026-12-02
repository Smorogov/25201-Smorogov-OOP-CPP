#include <iostream>
#include "BitArray.h"

using std::cout;
using std::endl;

int main() {
    BitArray arr(8, 5);
    cout << arr.toString() << endl;
    arr.set(1, true);
    arr.set(5, true);
    cout << arr.toString() << endl;
    return 0;
}
