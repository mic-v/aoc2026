#include <catch2/catch_test_macros.hpp>
#include "../day4/day4.h"
#include <print>
#include <string>
#include <vector>
#include <fstream>

TEST_CASE("Base instructions") {
    std::vector<std::string> instructions{
        "rgbrgbrgbr",
            "?rv",
            "o??v???y",
            "??bg?v??",
            "??b?????",
            "???",
    };

    auto totalAmountOfInstructions = findTotalRequiredInstructions(instructions);
    std::println("Total amount of instructions: {}", totalAmountOfInstructions);

    REQUIRE( totalAmountOfInstructions == 16);
}

TEST_CASE("Day 4 inputs") {
    std::ifstream inputStream("inputs/day4input.txt");

    CHECK(inputStream.is_open());

    std::vector<std::string> instructions;
    std::string line;
    while(getline(inputStream, line)) {
        instructions.push_back(line);
    }


    auto total = findTotalRequiredInstructions(instructions);
    CHECK(total > 0);
    std::println("Total amount of instructions: {}", total);
}

TEST_CASE("Part 2 base instructions") {
    std::string instructions = "rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r";

    auto total = findMinimumInstructions(instructions);
    std::println("Total amount of instructions: {}", total);
    REQUIRE(total == 16);
}

TEST_CASE("Part 2 final base instructions") {
    std::ifstream inputStream("inputs/day4input.txt");

    CHECK(inputStream.is_open());

    std::vector<std::string> instructions;
    std::string line;
    while(getline(inputStream, line)) {
        instructions.push_back(line);
    }
    std::string result;
    for(const auto& str: instructions) {
        result+= str;
    }
    auto total = findMinimumInstructions(result);
    CHECK(total > 0);
    std::println("Total amount of instructions: {}", total);
}

