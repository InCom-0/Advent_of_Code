#include <AOC_2022.h>
#include <algorithm>
#include <incom_commons.hpp>
#include <incstd/polyfills/mdspan.hpp>
#include <ranges>
#include <string>
#include <tuple>
#include <utility>

namespace AOC2022 {
auto
day14_0(std::string dataFile) {
    auto       any_ctre = ctre::search<R"(\d+)">;
    auto const parsedInput =
        std::views::transform(incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, any_ctre, any_ctre),
                              [](auto const &line) {
                                  return std::views::chunk(line, 2) | std::views::transform([](auto const &pairV) {
                                             return std::make_pair(std::stoi(pairV.front()) + 10'000,
                                                                   std::stoi(pairV.back()));
                                         }) |
                                         std::ranges::to<std::vector>();
                              }) |
        std::ranges::to<std::vector>();

    auto const [maxC, maxR] =
        std::ranges::fold_left(std::views::join(parsedInput), {0, 0}, [](auto &&init, auto const &pr) {
            init.first  = std::max(init.first, pr.first);
            init.second = std::max(init.second, pr.second);
            return init;
        });

    auto res = std::make_tuple(maxR + 2, maxC + 10'000, std::vector<char>((maxC + 10'000) * (maxR + 2), '.'));
    incstd::polyfills::mdspan spnView(std::get<2>(res).data(), maxR + 1, maxC + 10'000);

    for (auto const &piLine : parsedInput) {
        for (auto const &[start, end] : std::views::pairwise(piLine)) {

            if (start.first == end.first) {
                int const mult = end.second > start.second ? 1 : -1;
                for (int chng{}; chng <= std::abs(end.second - start.second); ++chng) {
                    spnView[start.second + (chng * mult), start.first] = '#';
                }
            }
            else if (start.second == end.second) {
                int const mult = end.first > start.first ? 1 : -1;
                for (int chng{}; chng <= std::abs(end.first - start.first); ++chng) {
                    spnView[start.second, start.first + (chng * mult)] = '#';
                }
            }
            else { assert(false); }
        }
    }

    return res;
}


std::size_t
day14_1(std::string dataFile) {
    auto [rows, cols, map] = day14_0(dataFile);
    incstd::polyfills::mdspan spnView(map.data(), rows, cols);

    auto simulateOneGrain = [&](std::pair<int, int> sandGrain) -> bool {
        spnView[sandGrain.first, sandGrain.second] = 'o';

        while (true) {
            auto const [row, col] = sandGrain;
            if (row == rows - 1 || col == cols - 1) { return false; }

            bool const down = spnView[row + 1, col] == '.';

            // Moving left from column zero would leave the grid.
            if (col == 0 && ! down) { return false; }

            bool const left  = spnView[row + 1, col - (col > 0)] == '.';
            bool const right = spnView[row + 1, col + 1] == '.';

            int const goLeft  = ! down & left;
            int const goRight = ! down & ! left & right;

            if (! (down | goLeft | goRight)) { return true; }

            int const nextCol = col + goRight - goLeft;
            std::swap(spnView[row, col], spnView[row + 1, nextCol]);
            sandGrain = {row + 1, nextCol};
        }
        std::unreachable();
    };

    constexpr auto startPos = std::make_pair(0, 500 + 10'000);
    size_t         accu{};
    while (simulateOneGrain(startPos)) { accu++; }

RET:
    return accu;
}


std::size_t
day14_2(std::string dataFile) {
    auto [rows, cols, map] = day14_0(dataFile);
    incstd::polyfills::mdspan spnView(map.data(), rows, cols);

    auto simulateOneGrain = [&](std::pair<int, int> sandGrain) -> bool {
        spnView[sandGrain.first, sandGrain.second] = 'o';

        while (true) {
            auto const &[row, col] = sandGrain;
            if (row == rows - 1) { return true; }

            bool const down = spnView[row + 1, col] == '.';

            // Moving left from column zero would leave the grid.
            if (col == 0 && ! down) { return false; }

            bool const left  = spnView[row + 1, col - (col > 0)] == '.';
            bool const right = spnView[row + 1, col + 1] == '.';

            int const goLeft  = ! down & left;
            int const goRight = ! down & ! left & right;

            if (! (down | goLeft | goRight)) {
                if (row == 0 && col == 500 + 10'000) { return false; }
                else { return true; }
            }

            int const nextCol = col + goRight - goLeft;
            std::swap(spnView[row, col], spnView[row + 1, nextCol]);
            sandGrain = {row + 1, nextCol};
        }
        std::unreachable();
    };

    constexpr auto startPos = std::make_pair(0, 500 + 10'000);
    size_t         accu{1uz};
    while (simulateOneGrain(startPos)) { accu++; }

RET:
    return accu;
}
} // namespace AOC2022