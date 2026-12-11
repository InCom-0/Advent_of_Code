#include <AOC_2026.h>
#include <cstddef>
#include <incom_commons.hpp>
#include <ranges>
#include <string>


namespace AOC2026 {

namespace {} // namespace

auto
day8_0(std::string dataFile) {

    auto word_ctre = ctre::search<R"(\w+)">;
    auto d_ctre    = ctre::search<R"(\d+)">;
    auto input     = incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, word_ctre, word_ctre, d_ctre);
    return std::make_tuple(input.at(0).at(1), std::stoull(input.at(1).at(2)), std::stoull(input.at(2).at(2)));
}

std::string
day8_1(std::string dataFile) {
    auto [seed, passStart, passLength] = day8_0(dataFile);
    passStart--;

    std::string res{};
    for (size_t round{1uz}; true; ++round) {
        auto vToAppend = std::views::drop(seed, round - 1) | std::views::take(round) | std::views::reverse;
        seed.append_range(vToAppend);
        if (seed.size() >= (passStart + passLength)) {
            res = std::string(seed.begin() + passStart, seed.begin() + passStart + passLength);
            goto RET;
        }
    }
RET:
    return res;
}

std::string
day8_2(std::string dataFile) {
    auto [seed, passStart, passLength]  = day8_0(dataFile);
    passStart                          += 100'000'000'000'000;

    auto get_step = [](size_t seed_sz, size_t pos) -> size_t {
        return static_cast<size_t>(1 + (std::floor(std::sqrt(1 + 8 * (pos - seed_sz - 1))) - 1) / 2);
    };

    auto find_char_at = [&](std::string_view seed, size_t pos) -> char {
        while (pos > seed.size()) {
            size_t step  = get_step(seed.size(), pos);
            size_t lower = ((step * (step - 1)) / 2) + seed.size();
            pos          = step + step + lower - pos;
        }
        return seed.at(pos - 1);
    };

    return std::views::iota(passStart, passStart + passLength) |
           std::views::transform([&](auto const &resPos) { return find_char_at(seed, resPos); }) |
           std::ranges::to<std::string>();
}

} // namespace AOC2026