#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

/* Counting sort variant, this time with mmap + manual parsing */
int main()
{
    const std::string path = "input/day1_part1_puzzle.txt";

    const int fd = open(path.c_str(), O_RDONLY); // convert path to char*

    struct stat st;
    fstat(fd, &st); // find size.

    // We get the actual pointer into the memory where the file is read.
    const char *p = static_cast<const char *>(
        mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0));
    const char *end = p + st.st_size;

    int counts[1000] = {0};
    while (p < end)
    {
        if (*p < '0' || *p > '9') 
        {
            p++;
            continue; // need to skip until we get the actual numbers.
        }
        int key = 0;
        while (p < end && *p >= '0' && *p <= '9')
            key = key * 10 + (*p++ - '0');
        counts[key]++;
    }
    munmap(const_cast<char *>(p), st.st_size); // if you love it let it go.
    close(fd);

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
