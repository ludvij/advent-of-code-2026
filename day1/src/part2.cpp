// https://adventofcode.com/2026/day/1
// Advent of code : 2026
// day            : 1
// part           : 2

#include <ludutils/lud_assert.hpp>
#include <ludutils/lud_misc.hpp>
#include <ludutils/lud_parse.hpp>

#include <algorithm>
#include <array>
#include <print>
#include <ranges>

#define INPUT_PATH "inputs/day1/"

struct frequency
{
    u16 number;
    u32 freq;
};

struct frequency_comparator
{
    bool operator()(const frequency& lhs, const frequency& rhs) const
    {
        return lhs.freq < rhs.freq;
    }
};

u64 do_program(const char* path)
{
    const auto file = Lud::Slurp(path);

    constexpr size_t MAX = 1024;
    std::array<frequency, MAX> freqs;

    for (u16 i = 0; i < MAX; i++)
    {
        freqs[i] = {.number = i, .freq = 0};
    }

    for (const auto& line : Lud::Split(file, '\n'))
    {
        auto number = *Lud::is_num<u16>(line);

        freqs[number].freq++;
    }
    std::ranges::sort(freqs, frequency_comparator());

    return std::ranges::fold_left(
        freqs |
            std::views::drop_while([](auto& f) { return f.freq == 0; }) |
            std::views::take(3),
        1UL,
        [](unsigned long res, const frequency& f) {
            return res * f.number;
        }
    );
}

int main(int argc, char** argv)
{
    Lud::assert::eq(do_program(INPUT_PATH "test.txt"), 193'050U);

    u64 result = do_program(INPUT_PATH "input.txt");

    std::println("[RESULT]: {}", result);
    return 0;
}
