#include "UniverseLoader.h"
#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>
#include <stdexcept>
#include <limits>
#include <string>
#include <vector>
#include <utility>

using std::ofstream;
using std::remove;
using std::runtime_error;
using std::numeric_limits;
using std::to_string;
using std::string;
using std::vector;
using std::pair;

class UniverseLoaderTest : public testing::Test {
protected:
    UniverseLoader loader;
    vector<string> warnings;
    string filename;

    void SetUp() override {
        filename = "test_universe_" +
                   string(testing::UnitTest::GetInstance()
                          ->current_test_info()->name()) +
                   ".life";
    }

    void TearDown() override {
        remove(filename.c_str());
    }

    void writeFile(const string& content) {
        ofstream file(filename);

        if (!file.is_open()) {
            throw runtime_error("Cannot create test file");
        }

        file << content;
        file.close();

        if (!file) {
            throw runtime_error("Cannot write test file");
        }
    }
};

TEST_F(UniverseLoaderTest, ValidFile) {
    writeFile(
        "#Life 1.06\n"
        "#N Test universe\n"
        "#R B36/S125\n"
        "-3 50\n"
        "-2 50\n"
        "-1 51\n"
    );

    Universe universe = loader.load(filename, warnings);

    EXPECT_EQ(universe.name, "Test universe");
    EXPECT_EQ(universe.birthRules, vector<int>({3, 6}));
    EXPECT_EQ(universe.survivalRules, vector<int>({1, 2, 5}));

    EXPECT_EQ(universe.width, 7);
    EXPECT_EQ(universe.height, 6);
    EXPECT_EQ(universe.offsetX, 5);
    EXPECT_EQ(universe.offsetY, -48);

    vector<pair<int, int>> expectedCells = {
        {-3, 50}, {-2, 50}, {-1, 51}
    };

    EXPECT_EQ(universe.aliveCells, expectedCells);
    EXPECT_TRUE(warnings.empty());
}

TEST_F(UniverseLoaderTest, EmptyUniverse) {
    writeFile("#Life 1.06\n#N Empty\n#R B3/S23\n");

    Universe universe = loader.load(filename, warnings);

    EXPECT_EQ(universe.width, 10);
    EXPECT_EQ(universe.height, 10);
    EXPECT_EQ(universe.offsetX, 0);
    EXPECT_EQ(universe.offsetY, 0);
    EXPECT_TRUE(universe.aliveCells.empty());
    EXPECT_TRUE(warnings.empty());
}

TEST_F(UniverseLoaderTest, DuplicateCells) {
    writeFile("#Life 1.06\n#N Test\n#R B3/S23\n"
              "1 2\n3 4\n1 2\n");

    Universe universe = loader.load(filename, warnings);

    vector<pair<int, int>> expectedCells = {{1, 2}, {3, 4}};

    EXPECT_EQ(universe.aliveCells, expectedCells);
    ASSERT_EQ(warnings.size(), 1u);
    EXPECT_EQ(warnings[0], "Duplicate cell coordinates: 1 2");
}

TEST_F(UniverseLoaderTest, MissingMetadata) {
    writeFile("#Life 1.06\n0 0\n");

    Universe universe = loader.load(filename, warnings);

    EXPECT_EQ(universe.name, "Unnamed universe");
    EXPECT_EQ(universe.birthRules, vector<int>({3}));
    EXPECT_EQ(universe.survivalRules, vector<int>({2, 3}));
    EXPECT_EQ(warnings.size(), 2u);
}

TEST_F(UniverseLoaderTest, MissingFile) {
    remove(filename.c_str());

    EXPECT_THROW(loader.load(filename, warnings), runtime_error);
}

TEST_F(UniverseLoaderTest, InvalidHeader) {
    writeFile("#Life 1.05\n#N Test\n#R B3/S23\n0 0\n");

    EXPECT_THROW(loader.load(filename, warnings), runtime_error);
}

TEST_F(UniverseLoaderTest, InvalidRules) {
    vector<string> invalidRules = {"B9/S23", "B33/S23", "B3/23"};

    for (const string& rules : invalidRules) {
        writeFile("#Life 1.06\n#N Test\n#R " + rules + "\n0 0\n");

        EXPECT_THROW(loader.load(filename, warnings), runtime_error)
            << rules;
    }
}

TEST_F(UniverseLoaderTest, InvalidCoordinates) {
    vector<string> invalidCells = {"abc 5", "1 2 3", "1"};

    for (const string& coordinates : invalidCells) {
        writeFile("#Life 1.06\n#N Test\n#R B3/S23\n"
                  + coordinates + "\n");

        EXPECT_THROW(loader.load(filename, warnings), runtime_error)
            << coordinates;
    }
}

TEST_F(UniverseLoaderTest, Overflow) {
    string minValue = to_string(numeric_limits<int>::min());
    string maxValue = to_string(numeric_limits<int>::max());

    vector<string> invalidCells = {
        minValue + " 0\n" + maxValue + " 0\n",
        "0 " + minValue + "\n0 " + maxValue + "\n",
        minValue + " 0\n"
    };

    for (const string& coordinates : invalidCells) {
        writeFile("#Life 1.06\n#N Test\n#R B3/S23\n"
                  + coordinates);

        EXPECT_THROW(loader.load(filename, warnings), runtime_error)
            << coordinates;
    }
}