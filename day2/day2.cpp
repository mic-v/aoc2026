#include <fstream>
#include <print>
#include <iostream>
#include <array>



std::size_t calculate_waypoint_distance(char &currWP, char &nextWP)
{
    //base case, needs to return around
   if(currWP == nextWP) return 6; 
   else {
   }
}


/// Go through each character, 
uint32_t calculate_robot_distance(std::string program)
{
    auto distance = 0;

    auto currWP = 'r';

    for(char& c: program)
    {
        distance+= calculate_waypoint_distance(currWP, c);
    }

    return distance;
}


int main() 
{
    std::string program1{"roygbv"};
    auto distance = calculate_robot_distance(program1);

    std::println("{}", distance);

    return 0;
}
