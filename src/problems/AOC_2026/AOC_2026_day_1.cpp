#include <AOC_2026.h>
#include <algorithm>
#include <functional>
#include <incom_commons.hpp>
#include <ranges>
#include <string>
#include <vector>

namespace AOC2026 {

auto
day1_0(std::string dataFile) {

    auto d_ctre = ctre::search<R"(\d+)">;
    auto input  = incom::aoc::parseInputUsingCTRE::processFile(dataFile, d_ctre).front();
    return std::views::transform(input, [](auto const &inpStr) { return std::stoull(inpStr); }) |
           std::ranges::to<std::vector>();
}

std::size_t
day1_1(std::string dataFile) {
    auto const  input = day1_0(dataFile);
    std::vector track(*std::ranges::max_element(input, std::less{}) + 1, 0uz);
    std::vector indices(std::from_range, std::views::iota(0uz) | std::views::take(track.size()));

    for (auto const &inpItem : input) { track[inpItem]++; }
    std::ranges::sort(indices, std::greater{}, [&](std::size_t i) { return track[i]; });

    return std::ranges::fold_left(std::views::take(indices, 3), 1uz, std::multiplies{});
}

std::size_t
day1_2(std::string dataFile) {
    auto const  input = day1_0(dataFile);
    std::vector track(*std::ranges::max_element(input, std::less{}) + 1, 0uz);
    std::vector indices(std::from_range, std::views::iota(0uz) | std::views::take(track.size()));

    for (auto const &inpItem : input) { track[inpItem]++; }
    std::ranges::sort(indices, std::less{}, [&](std::size_t i) { return track[i]; });

    return std::ranges::fold_left(std::views::filter(indices, [&](auto const &ind) { return track[ind] != 0uz; }) |
                                      std::views::take(3),
                                  1uz, std::multiplies{});

    return 0uz;
}

} // namespace AOC2026