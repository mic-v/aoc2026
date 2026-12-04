
#include <bitset>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>
#include <fmt/base.h>
#include <vector>
#include <print>
#include <iostream>


void displayGrid(const std::vector<uint8_t>& grid, size_t length) {
    for(size_t r = 0; r < length; r++)
    {
        for(size_t c = 0; c < length; c++) {
            uint8_t value = grid[r * length + c];
            std::cout << (value ? "#" : ".") << "";
        }
        std::cout << "\n";
    }
}

/// Find a valid square in a grid of trees
/// If a tree is found, check if there's another tree that makes a valid square
///
/// #...# 
/// .....
/// .....
/// .....
/// #...#
/// There is one square in this grid
///

/**
 * Logic: We find a tree at row/col, a valid square is equal lengths.
 * So we find the next tree, get the length from the original tree.
 * Check the coords opposite of the trees; bottom left and right.
 * If both coords contain a tree, we found a valid square.
 */ 
uint32_t checkSquares(const std::vector<uint8_t>& grid, size_t row, size_t col, size_t gridLength) {
    auto squareFound = 0;
    // we're only checking the first row of the grid
    for(size_t r = row; r < row + 1; r++) {
        for(size_t c = col + 1; c < gridLength; c++) {
            // go to next grid spot and check if there is a square
            // get length of potential square
            auto length = c - col; 
            if(grid[r * gridLength+ c] == 1) { // we found the neighbour tree to its right
                // check the other squares bottom left and right
                auto bottomLeftCoord = ((r + length) * gridLength) + c - length;
                auto bottomRightCoord = ((r +  length) * gridLength) + c;
                if(c - length >= 0 && grid[bottomLeftCoord] == 1 &&   // check bounds
                    r + length < gridLength &&  grid[bottomRightCoord] == 1)
                {
                    squareFound++;
                }
            }
        }
    }
    return squareFound;
}

// Look for rotated Squares like below
//
// .#...
// ....#
// .....
// #....
// ...#.
// 
// Logic: Ok rotated square is always going to be below the top tree,
// Lets look for #'s after, then the slope of it should find the bottom trees
// If there's trees on both of them, we found a valid square
//
uint32_t checkRotatedSquares(const std::vector<uint8_t>& grid, size_t row, size_t col, size_t gridLength) {
    auto squareFound = 0;

    for(size_t r = row + 1; r < gridLength; r++) {
        for(size_t c = col + 1; c < gridLength; c++) {
            if(grid[r * gridLength + c] == 1) {
                //we found the right most tree
                auto x = c - col;
                auto y = r - row;
                //bottm right coords
                size_t bx = r + x;
                size_t by = c - y;
                auto bottomRightCoord = (bx * gridLength) + by;
                //bottom left coords
                int ax = row + x;
                int ay = col - y;
                auto bottomLeftCoord = (ax * gridLength) + ay;

                if(ax < gridLength &&  ay < gridLength && grid[bottomLeftCoord] == 1 &&
                    bx < gridLength && by < gridLength && grid[bottomRightCoord] == 1)
                {
                    std::println("check coords: \n top:{} right:{} left:{} bottom:{}", 
                        row * gridLength + col,
                        r * gridLength + c,
                        bottomLeftCoord,
                        bottomRightCoord
                        );
                    squareFound++;
                }
            }
        }
    }
    

    return squareFound;
}

/**
 * Logic: 
 * Go through each square, check its neighbour trees in that row
 * Go to next row until all valid squares are found
 */

uint32_t calculateSquares(const std::vector<uint8_t>& grid, size_t length) {
    auto gridLength = length;
    uint32_t totalSquares = 0;
    for(size_t r = 0; r < gridLength; r++) {
        for(size_t c = 0; c < gridLength; c++) {
            uint8_t value = grid[r * gridLength + c];
            if(value == 1) {
                std::println("Check square at R:{} C:{}", r, c);
                totalSquares += checkSquares(grid, r, c, length);
                totalSquares += checkRotatedSquares(grid, r, c, length);
            }
        }
    }
    return totalSquares;
}

int main()
{
    std::ifstream file("input.txt");
    std::string line;
    std::string content;

    std::size_t length{};
    while(std::getline(file, line))
    {
        length = line.length();
        break;
    }    
    file.close();

    std::vector<uint8_t> grid(length * length, 0);

    file.open("input.txt");

    auto i = 0;
    while(std::getline(file, line))
    {
        for(char c: line) {
            if(c == '#') {
                grid[i] = 1;
            } else {
                grid[i] = 0;
            }
            i++;
       }
    }    

    std::println("Total squares of in this grid is: {}", calculateSquares(grid, length));
    return 0;
}
