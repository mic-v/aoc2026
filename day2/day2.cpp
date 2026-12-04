/**
 * Done on 2026/12/03
 */


#include <cstdint>
#include <fstream>
#include <print>
#include <iostream>
#include <map>
#include <vector>
#include <sstream>

const std::map<char, int> waypoints{
    {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
};

std::vector<char> wayPointOrder{'r','o','y','g','b','v'};

/// Go through each character, 
int calculate_robot_distance(std::string program)
{
    auto distance = 0;

    std::size_t i = 0;
    char orderWP = wayPointOrder[i]; //first one should be r
    char currWP = orderWP;

    // go through the waypoints we have to go to
    for(std::size_t j = 0; j < program.length(); j++)
    {
        std::println("CURRWP: {} NEXTWP: {}", currWP, program[j]);
        // next point is further ahead than curr wp
        if(currWP == program[j])  {
            distance+= 6;
        }        
        else if(waypoints.at(program[j]) > waypoints.at(currWP)) {
            distance += waypoints.at(program[j]) - waypoints.at(currWP);
        } 
        else
        { // the next wp is lesser than the curr wp, which means its the next order
          distance += 6 - (waypoints.at(currWP) - waypoints.at(program[j]));
        }
        //set old waypoint as this
        currWP = program[j];
    }
    return distance;
}
int main() 
{
    std::string program{"roygbv"};
    std::string program1{"vbgyor"};
    std::string program2{"vvvvvv"};

    auto distance = calculate_robot_distance(program);
    auto distance1 = calculate_robot_distance(program1);
    auto distance2 = calculate_robot_distance(program2);


    std::println("Test distances");
    std::println("{} {} {}", distance, distance1, distance2);

    std::stringstream buffer;
    std::ifstream file("day2input.txt");
    std::string content;
    std::string line;
    while(getline(file, line)) {
        content+= line;
    }
    std::println("Distance of final input: {}", calculate_robot_distance(content));

    return 0;
}
