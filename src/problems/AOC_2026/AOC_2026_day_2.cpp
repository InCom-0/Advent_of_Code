#include <AOC_2026.h>
#include <algorithm>
#include <functional>
#include <incom_commons.hpp>
#include <ranges>
#include <string>
#include <vector>

namespace AOC2026 {

auto
day2_0(std::string dataFile) {
    auto any_ctre = ctre::search<R"(.+)">;
    auto input    = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front().front();

    return input;
}

std::size_t
day2_1(std::string dataFile) {
    auto const input = day2_0(dataFile);

    std::string const      colors{"roygbv"};
    std::array<int, 256uz> posLookup;
    for (int i{}; auto const &c : colors) { posLookup[c] = i++; }

    char   cur = colors.front();
    size_t dist{};

    for (char const instr : input) {
        if (posLookup[instr] > posLookup[cur]) { dist += posLookup[instr] - posLookup[cur]; }
        else { dist += (colors.size() - (posLookup[cur] - posLookup[instr])); }
        cur = instr;
    }

    return dist;
}

std::size_t
day2_2(std::string dataFile) {
    auto const input = day2_0(dataFile);

    std::string const   colors{"roygbv"};
    std::vector<size_t> existingIDs;

    for (size_t i = 1uz; char const c : std::views::drop(colors, 1)) {
        if (std::ranges::find(input, c) != input.end()) { existingIDs.push_back(i); }
        i++;
    }
    existingIDs.push_back(colors.size());

    auto skips = std::views::pairwise(existingIDs) |
                 std::views::transform([](auto const &pr) { return std::get<1>(pr) - std::get<0>(pr); });

    return (input.size() * colors.size()) - std::ranges::fold_left(skips, 0uz, std::plus{});
}

} // namespace AOC2026