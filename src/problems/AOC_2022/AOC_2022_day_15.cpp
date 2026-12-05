#include <AOC_2022.h>
#include <algorithm>
#include <incom_commons.hpp>
#include <ranges>
#include <string>
#include <tuple>

namespace AOC2022 {

namespace {
struct Pos {
    long long y{};
    long long x{};

    constexpr long long
    manhDist(Pos const &other) const {
        return std::abs(other.x - this->x) + std::abs(other.y - this->y);
    }

    friend constexpr long long
    manhDist(Pos const &first, Pos const &second) {
        return first.manhDist(second);
    }
    friend constexpr auto
    operator<=>(Pos const &, Pos const &) = default;
};
} // namespace

auto
day15_0(std::string dataFile) {
    auto d_ctre = ctre::search<R"(-?\d+)">;
    return std::views::transform(incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, d_ctre),
                                 [](auto const &line) { return std::views::chunk(line, 2uz); }) |
           std::views::transform([](auto const &chunkView) {
               return std::make_pair(Pos{std::stoll(chunkView.front().back()), std::stoll(chunkView.front().front())},
                                     Pos{std::stoll(chunkView.back().back()), std::stoll(chunkView.back().front())});
           }) |
           std::views::transform([](auto const &pr) {
               return std::make_tuple(std::get<0>(pr), std::get<1>(pr), manhDist(std::get<0>(pr), std::get<1>(pr)));
           }) |
           std::ranges::to<std::vector>();
}

std::size_t
day15_1(std::string dataFile) {
    auto            input   = day15_0(dataFile);
    long long const tarLine = 2'000'000ll;
    // long long const tarLine = 10ll;

    auto beacs =
        std::views::transform(input, [](auto const &tpl) { return std::get<1>(tpl); }) | std::ranges::to<std::vector>();
    std::ranges::sort(beacs);
    const auto [first, last] = std::ranges::unique(beacs);
    beacs.erase(first, last);

    auto                                         v = std::views::transform(input, [&](auto const &tpl) {
        auto const &[sens, _, dist] = tpl;
        std::optional<std::pair<long long, long long>> res;

        if (sens.y <= tarLine && (sens.y + dist) >= tarLine) {
            long long const remainingDist = (sens.y + dist) - tarLine;
            res                           = {sens.x - remainingDist, sens.x + remainingDist + 1};
        }
        else if (sens.y > tarLine && (sens.y - dist) <= tarLine) {
            long long const remainingDist = tarLine - (sens.y - dist);
            res                           = {sens.x - remainingDist, sens.x + remainingDist + 1};
        }
        return res;
    });
    std::vector<std::pair<long long, long long>> sensTarLine_ranges(
        std::from_range, v | std::views::filter([](auto const &opt) { return opt.has_value(); }) |
                             std::views::transform([](auto const &opt2) { return opt2.value(); }));

    std::ranges::sort(sensTarLine_ranges);
    std::vector<std::pair<long long, long long>> merged;
    for (auto const &[start, end] : sensTarLine_ranges) {
        if (merged.empty() || start > merged.back().second) { merged.emplace_back(start, end); }
        else { merged.back().second = std::max(merged.back().second, end); }
    }

    return std::ranges::fold_left(std::views::transform(merged, [](auto const &pr) { return pr.second - pr.first; }),
                                  0uz, std::plus{}) -
           std::ranges::count_if(beacs, [&](auto const &beacon) { return beacon.y == tarLine; });
}

std::size_t
day15_2(std::string dataFile) {
    auto const      input        = day15_0(dataFile);
    long long const maxLine      = 4'000'000ll;
    long long const x_multiplier = 4'000'000ll;

    auto lineRanges = std::views::iota(0ll, maxLine + 1ll) | std::views::transform([&](auto const rowID) {
                          auto res =
                              std::views::transform(input,
                                                    [&](auto const &tpl) {
                                                        auto const &[sens, _, dist] = tpl;
                                                        std::optional<std::pair<long long, long long>> res;

                                                        if (sens.y <= rowID && (sens.y + dist) >= rowID) {
                                                            long long const remainingDist = (sens.y + dist) - rowID;
                                                            res = {sens.x - remainingDist, sens.x + remainingDist + 1};
                                                        }
                                                        else if (sens.y > rowID && (sens.y - dist) <= rowID) {
                                                            long long const remainingDist = rowID - (sens.y - dist);
                                                            res = {sens.x - remainingDist, sens.x + remainingDist + 1};
                                                        }
                                                        return res;
                                                    }) |
                              std::views::filter([](auto const &tplOpt) { return tplOpt.has_value(); }) |
                              std::views::transform([](auto const &tplOpt2) { return tplOpt2.value(); }) |
                              std::ranges::to<std::vector>();

                          std::ranges::sort(res);
                          return std::make_pair(rowID, std::move(res));
                      });

    auto foundIter = std::ranges::find_if(lineRanges, [](auto const &pr) {
        auto const &[rowID, ranges] = pr;
        auto first                  = ranges.front();

        for (auto const &[start, end] : std::views::drop(ranges, 1)) {
            if (start > first.second) { return true; }
            first.second = std::max(first.second, end);
        }

        return false;
    });


    if (foundIter == lineRanges.end()) { assert(false); }

    auto const [rowID, ranges] = *foundIter;
    auto      first            = ranges.front();
    long long res{};

    for (auto const &[start, end] : std::views::drop(ranges, 1)) {
        if (start > first.second) {
            res = rowID + first.second * x_multiplier;
            break;
        }
        first.second = std::max(first.second, end);
    }
    return res;
}
} // namespace AOC2022