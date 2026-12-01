#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

// void solution1(const std::vector<std::string>& lines) {
//     if (lines.empty()) return;
//     std::unordered_map<int, int>

//     for (const auto& line : lines){

//     }
// }

int main()
{
    //const std::string path = "input/day1_part1_sample.txt";
    const std::string path = "input/day1_part1_puzzle.txt";
    std::ifstream in(path);

    std::unordered_map<int, int> crates;
    for (std::string line; std::getline(in, line);)
    {
        int key = std::stoi(line);
        crates[key]++;
        // std::cout << "After: " << crates.find(key)->second << '\n';
    }
    std::vector<std::pair<int, int>> sorted_crates(crates.begin(), crates.end());
    std::sort(sorted_crates.begin(), sorted_crates.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });

    int acc = 1;
    for (int i = 0; i < 3; i++)
    {
        acc *= sorted_crates[i].first;
    }
    // Print solution for part 1
    std::cout << "part 1: " << acc << '\n';
    
    acc = 1;
    std::sort(sorted_crates.begin(), sorted_crates.end(), [](const auto &a, const auto &b)
              { return a.second < b.second; });
    for (int i = 0; i < 3; i++)
    {
        acc *= sorted_crates[i].first;
    }
    
    // Print solution for part 2
    std::cout << "part 2: " << acc << '\n';
    return 0;
}
