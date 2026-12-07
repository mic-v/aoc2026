#include "day4.h"
#include <cstdint>
#include <print>
#include <string>
#include <string_view>
#include <sys/types.h>


/** 
 * Find minimum instructions in a line
 * Minimum instructions is either 1 or the length of the string
 * Lets check each substring from 1 to length:
 * then check if each position in the pattern matches in the string
 * Ignore question marks, if base substr has ?, replace it with current index from str
 * If a candidate is found, it has to be the shortest
 */
size_t findMinimumInstructions(std::string line)
{
    auto N = line.length();
    size_t L = 1;
    for(size_t i = L; i <= N; i++) {
        bool candidate = true;
        std::string base{line};
        base = base.substr(0, i);
        for(size_t j = L; j < N; j++) {
            if(line[j] == '?') continue; 
            if(base[j%i] == '?') {
                base[j%i] = line[j];
                continue;
            }
            if(base[j%i] != line[j]) {
                candidate = false;
                break;
            }
        }
        if(candidate) {
            return i;
        }
    }
    return N;
}

uint32_t findTotalRequiredInstructions(const std::vector<std::string>& instructions)
{
    uint32_t total = 0;
    for(std::string str: instructions) { 
        auto amount = findMinimumInstructions(str);
        std::println("Amount: {}", amount);
        total += amount;
    }
    return total;
}

#ifndef AOC_TESTING
int main()
{
    return 0;
}
#endif
