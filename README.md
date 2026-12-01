# WARNING, SPOILERS FOR AOC 2026

These are my solutions for AOC 2026, written in C++. This is my first time writing in C++, i have only written C before.

Both fun and learning :)

## DAY 1 OPTIMIZATION

So I couldn't help but try optimizing this. My first idea was using counting sort, so I just implemented that, keeping the same array sorting, and just taking the first and last 3.

One thing that I tried but did not pay off: replacing the std::sort with a single pass that tracks the top three and bottom three labels (22.0 ms vs 21.4 ms at 10M lines). Props to the c++ devs for making a good sorting algorithm.

I also tried to use `in >> key` to get the ints directly but that was worse (24.8 ms), so it got me thinking about applying some C tricks (from_chars, stream buffer, seek), and ended up discovering mmap which lets me use the memory from the read file directly.

Anyway, here is a table of the results from different tests. Makefile flags (`-std=c++20 -O2`), pinned to one P-core (i have i7 12th gen) and timed with `hyperfine` (warm cache). Larger inputs were generated within same range (100-999) as the puzzle.

| input lines | day1     | day1_count | day1_count_mmap | count speedup | mmap speedup |
| ----------: | -------: | ---------: | --------------: | ------------: | -----------: |
| 2,022       | 796 µs   | 793 µs     | 701 µs          | 1.0x          | 1.1x         |
| 100,000     | 3.3 ms   | 2.6 ms     | 0.9 ms          | 1.3x          | 3.7x         |
| 1,000,000   | 26.8 ms  | 21.2 ms    | 2.8 ms          | 1.3x          | 9.6x         |
| 10,000,000  | 258.9 ms | 210.7 ms   | 23.2 ms         | 1.2x          | 11.2x        |

Input parsing on 10,000,000 input lines, on day1_count:

| read/parse approach                       | time     | speedup |
| ----------------------------------------- | -------: | ------: |
| `std::getline` + `std::stoi`              | 210.7 ms | 1.0x    |
| `std::getline` + `std::from_chars`        | 135.0 ms | 1.6x    |
| `std::istreambuf_iterator` + `from_chars` | 76.4 ms  | 2.8x    |
| `seekg`/`read` + manual parsing           | 30.7 ms  | 6.9x    |
| `mmap` + manual parsing                   | 23.2 ms  | 9.1x    |

So, in conclusion, mmap is the best way to read a file, and counting sort + included std::sort is best for this problem. The end.


