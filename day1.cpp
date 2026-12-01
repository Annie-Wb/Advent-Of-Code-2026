#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    const std::string path = argc > 1 ? argv[1] : "input/day1.txt";
    
    std::ifstream in(path);
    if (!in) {
        std::cerr << "cannot open " << path << '\n';
        return 1;
    }

    std::vector<std::string> lines;
    for (std::string line; std::getline(in, line);) {
        lines.push_back(line);
    }

    // Print solution for part 1
    for (const auto& line : lines) {
        std::cout << line << '\n';
    }
    //std::cout << "part 1: " << lines[1] << '\n';
    
    // Print solution for part 2
    // std::cout << "part 2: " << 0 << '\n';
    return 0;
}
