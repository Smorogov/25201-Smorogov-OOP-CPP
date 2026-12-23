#include <exception>
#include <fstream>
#include <iostream>
#include <string>
#include <tuple>

#include "csv_parser.h"
#include "tuple_print.h"

using std::cerr;
using std::cout;
using std::exception;
using std::ifstream;
using std::string;
using std::tuple;

int main() {
    ifstream file("test.csv");

    if (!file.is_open()) {
        cerr << "Cannot open test.csv\n";
        return 1;
    }

    try {
        CSVParser<int, string> parser(file, 1);

        for (tuple<int, string> row : parser) {
            cout << row << '\n';
        }
    } catch (const exception& error) {
        cerr << "CSV parsing error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
