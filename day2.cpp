#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main()
{
    const std::string path = "input/day2_sample1.txt";
    // const std::string path = "input/day2_puzzle.txt";
    std::ifstream in(path);

    std::string line;
    std::getline(in, line);
    int n = line.length();
    std::vector<char> colors(line.begin(), line.end());
    std::vector<char> order = {'o', 'y', 'g', 'b', 'v', 'r'};
    std::sort(colors.begin(), colors.end(),
              [&order](const auto &a, const auto &b)
              {
                  return std::find(order.begin(), order.end(), a) > std::find(order.begin(), order.end(), b);
              });
    for (auto elem : colors)
    {
        std::cout << elem;
    }

    int pos = 5;
    int dist = 0;
    for (int i = 0; i < n; i++)
    {

        if (colors[i] == order[pos])
        {
            dist += 6;
        }
        else
        {
            while (colors[i] != order[pos])
            {
                dist++;
                pos = (pos + 1) % 6;
            }
        }
    }

    // Print solution for part 1
    std::cout << "part 1: " << dist << '\n';

    // Print solution for part 2
    // std::cout << "part 2: " << 0 << '\n';

    return 0;
}
