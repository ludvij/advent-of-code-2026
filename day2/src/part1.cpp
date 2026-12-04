// https://adventofcode.com/2026/day/2
// Advent of code : 2026
// day            : 2
// part           : 1

#include <array>
#include <print>

#include <ludutils/lud_assert.hpp>
#include <ludutils/lud_misc.hpp>
#include <ludutils/lud_parse.hpp>

#define INPUT_PATH "inputs/day2/"

u64 do_program(const char* path)
{
    constexpr static std::string_view SEQUENCE = "roygbv";

    constexpr static auto INDICES = [&]() constexpr {
        std::array<size_t, 127> res{};
        for (size_t i = 0; i < SEQUENCE.size(); i++)
        {
            res[SEQUENCE[i]] = i;
        }
        return res;
    }();

    constexpr std::array<std::array<size_t, 6>, 6> DISTANCES{
        {{6, 1, 2, 3, 4, 5},
         {5, 6, 1, 2, 3, 4},
         {4, 5, 6, 1, 2, 3},
         {3, 4, 5, 6, 1, 2},
         {2, 3, 4, 5, 6, 1},
         {1, 2, 3, 4, 5, 6}}
    };
    size_t ptr = 0;
    const auto file = Lud::Slurp(path);
    const auto line = Lud::StripView(file);
    for (char c : line)
    {
        auto i = INDICES[c];
        auto n = INDICES[SEQUENCE[ptr % SEQUENCE.length()]];

        ptr += DISTANCES[n][i];
    }

    return ptr;
}

int main(int argc, char** argv)
{
    Lud::assert::eq(do_program(INPUT_PATH "test11.txt"), 11U);
    Lud::assert::eq(do_program(INPUT_PATH "test12.txt"), 30U);
    Lud::assert::eq(do_program(INPUT_PATH "test13.txt"), 35U);

    u64 result = do_program(INPUT_PATH "input.txt");

    std::println("[RESULT]: {}", result);
    return 0;
}
