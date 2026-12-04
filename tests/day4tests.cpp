#include <catch2/catch_test_macros.hpp>
#include "../day4/day4.h"
#include <print>
#include <string>
#include <vector>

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
