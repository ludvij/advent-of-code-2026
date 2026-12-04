// https://adventofcode.com/2026/day/2
// Advent of code : 2026
// day            : 2
// part           : 2

#include <algorithm>
#include <iterator>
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

    std::array<size_t, SEQUENCE.size()> count{};

    std::array<std::array<size_t, 6>, 6> distances{
        {{6, 1, 2, 3, 4, 5},
         {5, 6, 1, 2, 3, 4},
         {4, 5, 6, 1, 2, 3},
         {3, 4, 5, 6, 1, 2},
         {2, 3, 4, 5, 6, 1},
         {1, 2, 3, 4, 5, 6}}
    };
    const auto file = Lud::Slurp(path);
    const auto line = Lud::StripView(file);

    for (char c : line)
    {
        count[INDICES[c]]++;
    }

    const auto clear_empty = [&]() {
        for (size_t i = 0; i < SEQUENCE.size(); i++)
        {
            if (count[i] != 0)
            {
                continue;
            }
            for (size_t j = 0; j < SEQUENCE.size(); j++)
            {
                distances[j][i] = 0;
            }
        }
    };

    size_t ptr = 0;
    for (const auto& _ : line)
    {
        clear_empty();
        const size_t idx_c = ptr % SEQUENCE.length();

        const auto it = std::ranges::max_element(distances[idx_c]);
        const size_t max_idx = std::distance(distances[idx_c].begin(), it);

        const size_t max_avail = *it;

        count[max_idx]--;
        ptr += max_avail;
    }

    return ptr;
}

int main(int argc, char** argv)
{
    Lud::assert::eq(do_program(INPUT_PATH "test21.txt"), 33U);
    Lud::assert::eq(do_program(INPUT_PATH "test22.txt"), 55U);
    Lud::assert::eq(do_program(INPUT_PATH "test23.txt"), 103U);

    u64 result = do_program(INPUT_PATH "input.txt");

    std::println("[RESULT]: {}", result);
    return 0;
}
