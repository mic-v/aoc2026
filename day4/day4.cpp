#include "day4.h"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <print>
#include <set>
#include <string>
#include <sys/types.h>


uint32_t fixInstruction(std::string str) {


    uint32_t total = 0;
    auto length = str.length();
    size_t left = 0;
    for(size_t right = 1; right < length; right++) {
        std::string substr = str.substr(left, right); 
        auto subLength = substr.length(); 
        auto subStrLeft = subLength;
        auto subStrRight = subLength;
        std::string nextSub = right == 1 ? str.substr(1,1) : str.substr(subStrLeft, subStrRight);
        std::println("current substring: {} and its length: {}", substr, subLength);
        std::println("next substring: {} at {} {}", nextSub, subStrLeft, subStrRight);

        if(substr == nextSub || (substr.substr(0,1) == nextSub.substr(0,1))) {
            total = subLength;
        }
    }


    return total;

}

uint32_t findRequiredInstructions(std::string str) 
{
    uint32_t total = 0;
    auto length = str.length();
    size_t left = 0;

    for(size_t right = 1; right < length / 2; right++) {
        std::string substr = str.substr(left, right); 
        auto subLength = substr.length(); 

        auto subStrLeft = subLength;
        auto subStrRight = subLength;
        std::string nextSub = right == 1 ? str.substr(1,1) : str.substr(subStrLeft, subStrRight);
        std::println("current substring: {} and its length: {}", substr, subLength);
        std::println("next substring: {} at {} {}", nextSub, subStrLeft, subStrRight);
        if(substr == nextSub || (substr.substr(0,1) == nextSub.substr(0,1))) {
            total = subLength;
        }
    }
    return total;
}

uint32_t findTotalRequiredInstructions(const std::vector<std::string>& instructions)
{
    uint32_t total = 0;
    for(std::string str: instructions) { 
        std::cout << "\n Current str: " << str << "\n";
        if(std::count(str.begin(), str.end(), '?') == 0) { // no occurences of ?
            total+= findRequiredInstructions(str);
        } else {
            total+= fixInstruction(str);
        }
    }
    return total;
}




#ifndef AOC_TESTING
int main()
{
    return 0;
}
#endif
