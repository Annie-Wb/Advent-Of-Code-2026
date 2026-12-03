#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    const std::string path = "input/day3.txt";
    const int fd = open(path.c_str(), O_RDONLY);

    struct stat st;
    fstat(fd, &st);

    const char *p =
        static_cast<const char *>(mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0));
    const char *end = p + st.st_size;

    bool foundLength = false;
    int length = 0;
    int i = 0;
    bool matrix[st.st_size + 1];
    while (p < end) {
        if (*p == '#') {
            matrix[i] = true;
            i++;
        } else if (*p == '.') {
            matrix[i] = false;
            i++;
        } else if (*p == '\n' || *p == '\0') {
            if (!foundLength) {
                length = i;
                foundLength = true;
            }
        }
        p++;
    }

    int squares = 0;
    for (int col = 0; col < length - 1; col++) {
        for (int row = 0; row < length - 1; row++) {
            int pos = row * length + col;
            bool tree = matrix[pos];
            if (!tree) continue;
            // std::cout << "(x,y)= " << i << "," << j << ": " << ((tree) ? "#" : ".") << '\n';
            for (int k = 1; k < length - col && k < length - row; k++) {
                // std::cout << "(x+k,y) = " << i+k << "," << j << ": " << ((tree) ? "#" : ".")
                // << '\n';
                if (matrix[pos + k] && matrix[pos + k * length] &&
                    matrix[pos + (k * length) + k])
                    squares++;
            }
        }
        // std::cout << '\n';
    }

    // for (int i = 0; i <= st.st_size; i++) {
    //     std::cout << ((matrix[i]) ? "#" : ".");
    //     if (i % width == width - 1) std::cout << '\n';
    // }
    // std::cout << "width: " << width << " height: " << height;

    // Print solution for part 1
    std::cout << "part 1: " << squares << '\n';

    // Print solution for part 2
    // std::cout << "part 2: " << 0 << '\n';

    return 0;
}
