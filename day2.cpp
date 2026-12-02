#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    const std::string path = "input/day2_sample1.txt";
    // const std::string path = "input/day2_puzzle.txt";
    std::ifstream in(path);

    std::string line;
    std::getline(in, line);
    int n = line.length();
    std::vector<char> colors(line.begin(), line.end());

    std::vector<char> order = {'r', 'o', 'y', 'g', 'b', 'v'};
    int pos = 0;
    int dist = 0;
    for (int i = 0; i < n; i++)
    {
        std::cout << "color: " << colors[i] << '\n';

        if (colors[i] == order[(pos + 1) % 6])
        {
            dist++;
            std::cout << "pos+1: " << dist << '\n';
            pos = (pos + 1) % 6;
            continue;
        }

        while (colors[i] != order[(pos + 1) % 6])
        {
            dist++;
            std::cout << "whiledist: " << dist << '\n';
            pos = (pos + 1) % 6;
        }
    }

    // Print solution for part 1
    std::cout << "part 1: " << dist << '\n';

    // Print solution for part 2
    // std::cout << "part 2: " << 0 << '\n';

    return 0;
}
