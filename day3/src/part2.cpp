// https://adventofcode.com/2026/day/3
// Advent of code : 2026
// day            : 3
// part           : 2

#include <print>

#include <ludutils/lud_assert.hpp>
#include <ludutils/lud_misc.hpp>
#include <ludutils/lud_parse.hpp>

#define INPUT_PATH "inputs/day3/"

u64 do_program(const char* path)
{
    const auto file = Lud::Slurp(path);

    const auto forest = Lud::SplitView(file, '\n');

    const s64 w = static_cast<s64>(forest[0].size());
    const s64 h = static_cast<s64>(forest.size());
    u64 res = 0;

    for (s64 y = 0; y < h; y++)
    {
        for (s64 x = 0; x < w; x++)
        {
            if (forest[y][x] != '#')
            {
                continue;
            }
            const s64 max = h - y;
            for (s64 sz = 1; sz < max; sz++)
            {
                for (s64 slide = 0; slide < sz; slide++)
                {
                    const s64 tr_x = x + sz - slide;
                    const s64 tr_y = y + slide;

                    const s64 br_x = x + sz - slide * 2;
                    const s64 br_y = y + sz;

                    const s64 bl_x = x - slide;
                    const s64 bl_y = y + sz - slide;

                    if (
                        tr_x < 0 || tr_x >= w ||
                        tr_y < 0 || tr_y >= h ||

                        br_x < 0 || br_x >= w ||
                        br_y < 0 || br_y >= h ||

                        bl_x < 0 || bl_x >= w ||
                        bl_y < 0 || bl_y >= h
                    )
                    {
                        continue;
                    }

                    if (
                        forest[tr_y][tr_x] == '#' &&
                        forest[bl_y][bl_x] == '#' &&
                        forest[br_y][br_x] == '#'
                    )
                    {
                        res++;
                    }
                }
            }
        }
    }

    return res;
}

int main(int argc, char** argv)
{
    Lud::assert::eq(do_program(INPUT_PATH "test24.txt"), 2U);
    Lud::assert::eq(do_program(INPUT_PATH "test22.txt"), 5U);
    Lud::assert::eq(do_program(INPUT_PATH "test23.txt"), 6U);
    Lud::assert::eq(do_program(INPUT_PATH "test21.txt"), 196U);

    u64 result = do_program(INPUT_PATH "input.txt");

    std::println("[RESULT]: {}", result);
}
