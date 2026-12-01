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
    std::println("Most Commond Ids: {}", mostCommonIds);

    /*
    for(const auto& [id, amount] : containerIds)
    {
        std::cout << "Container id: " << id << " - Amount: " << amount  << "\n";

    }
    */
    return 0;
}
