// https://adventofcode.com/2026/day/3
// Advent of code : 2026
// day            : 3
// part           : 1

#include <print>

#include <ludutils/lud_assert.hpp>
#include <ludutils/lud_misc.hpp>
#include <ludutils/lud_parse.hpp>
#include <ludutils/lud_timer.hpp>

#define INPUT_PATH "inputs/day3/"

u64 do_program(const char* path)
{
    const auto file = Lud::Slurp(path);

    const auto forest = Lud::SplitView(file, '\n');

    const size_t w = forest[0].size();
    const size_t h = forest.size();
    u64 res = 0;

    for (size_t y = 0; y < h; y++)
    {
        for (size_t x = 0; x < w; x++)
        {
            if (forest[y][x] != '#')
            {
                continue;
            }
            const size_t max = std::min(w - x, h - y);
            for (size_t i = 1; i < max; i++)
            {
                if (
                    forest[y][x + i] == '#' &&
                    forest[y + i][x] == '#' &&
                    forest[y + i][x + i] == '#'
                )
                {
                    res++;
                }
            }
        }
    }

    return res;
}

int main(int argc, char** argv)
{
    Lud::assert::eq(do_program(INPUT_PATH "test11.txt"), 30U);
    Lud::assert::eq(do_program(INPUT_PATH "test12.txt"), 5U);
    Lud::assert::eq(do_program(INPUT_PATH "test13.txt"), 2U);

    auto result = do_program(INPUT_PATH "input.txt");
    std::println("[RESULT]: {}", result);
    return 0;
}
