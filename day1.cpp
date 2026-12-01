#include <map>
#include <array>
#include <iostream>
#include <fstream>
#include <tuple>
#include <vector>
#include <string>
#include <print> 
#include <utility>

int main()
{
    std::vector<int> testIds;
    //std::array<int, 21> testIds{57,57,55,57,76,78,57,45,43,78,43,76,43, 78,57,45,57, 76,43,43,76};
    std::map<int, int> containerIds{};
    std::tuple<int,int,int> mostCommonIds = std::make_tuple(0,0,0);

    std::string text;
    std::ifstream readInput("day1input.txt");
    /// Go through each id and add into map of container Ids
    /// Lets also continue checking the most common Ids each iteration
    while(getline(readInput, text))
    {
        auto id = std::stoi(text);
        testIds.push_back(id);
        
        containerIds[id] = ++containerIds[id];

        if(containerIds[id] > containerIds[std::get<0>(mostCommonIds)])
        {
            std::swap(std::get<1>(mostCommonIds), std::get<2>(mostCommonIds));
            std::swap(std::get<0>(mostCommonIds), std::get<1>(mostCommonIds));
            std::get<0>(mostCommonIds) = id;
        } else if(containerIds[id] > containerIds[std::get<1>(mostCommonIds)]) {
            std::swap(std::get<1>(mostCommonIds), std::get<2>(mostCommonIds));
            std::get<1>(mostCommonIds) = id;
        } else if(containerIds[id] > containerIds[std::get<2>(mostCommonIds)]) {
            std::get<2>(mostCommonIds) = id;
        }

    }

    std::println("{}", mostCommonIds);
 
    std::cout << "First common id: " << std::get<0>(mostCommonIds) << "\n"
        << "Second common id: " << std::get<1>(mostCommonIds) << "\n"
       << "Third common id: " <<  std::get<2>(mostCommonIds) << "\n";


    /*
    for(const auto& [id, amount] : containerIds)
    {
        std::cout << "Container id: " << id << " - Amount: " << amount  << "\n";

    }
    */
    return 0;
}
