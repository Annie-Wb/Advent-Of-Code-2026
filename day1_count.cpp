#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>

/* Counting sort variant */
int main()
{
    // const std::string path = "input/day1_part1_sample.txt";
    const std::string path = "input/day1_part1_puzzle.txt";
    std::ifstream in(path);

    int counts[1000] = {0};
    for (std::string line; std::getline(in, line);)
    {
        int key = std::stoi(line);
        counts[key]++;
    }

    std::vector<std::pair<int, int>> crates;
    crates.reserve(1000);
    for (int i = 0; i < 1000; i++)
    {
        if (counts[i] > 0)
        {
            crates.emplace_back(i, counts[i]);
        }
    }
    std::sort(crates.begin(), crates.end(), [](const auto &a, const auto &b)
              { return a.second > b.second; });
    int acc = 1;
    for (int i = 0; i < 3; i++)
    {
        acc *= crates[i].first;
    }
    // Print solution for part 1
    std::cout << "part 1: " << acc << '\n';

    int n = crates.size();
    acc = 1;
    for (int i = n - 1; i >= n - 3; i--)
    {
        acc *= crates[i].first;
    }
    // Print solution for part 2
    std::cout << "part 2: " << acc << '\n';
    return 0;
}
