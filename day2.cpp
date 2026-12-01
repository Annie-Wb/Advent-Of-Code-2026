#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string path = "input/day2_sample.txt";
    //const std::string path = "input/day2_puzzle.txt";
    std::ifstream in(path);

    std::vector<std::string> lines;
    for (std::string line; std::getline(in, line);) {
        lines.push_back(line);
    }


    // Print solution for part 1
    std::cout << "part 1: " << lines[1] << '\n';
    
    // Print solution for part 2
    std::cout << "part 2: " << 0 << '\n';
    
    
    return 0;
}
