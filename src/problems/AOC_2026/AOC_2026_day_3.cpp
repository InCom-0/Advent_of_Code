#include <AOC_2026.h>
#include <incom_commons.hpp>
#include <incstd/core/views.hpp>
#include <ranges>
#include <string>
#include <vector>

namespace AOC2026 {

auto
day3_0(std::string dataFile) {
    auto any_ctre = ctre::search<R"(.+)">;
    auto input    = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();

    return std::vector(std::from_range, std::views::transform(input, [](auto const &inpLine) {
                           return std::views::enumerate(inpLine) |
                                  std::views::filter([](auto const &pr) { return std::get<1>(pr) == '#'; }) |
                                  std::views::transform(
                                      [](auto const &pr2) { return static_cast<size_t>(std::get<0>(pr2)); }) |
                                  std::ranges::to<std::vector>();
                       }));
}

std::size_t
day3_1(std::string dataFile) {
    auto const input = day3_0(dataFile);

    size_t accu{};
    for (size_t row{}; auto const &inpLine : input) {
        for (auto const &[leftT, rightT] : incstd::views::combinations_k<2>(inpLine)) {
            size_t const tarRowID = row + (rightT - leftT);

            if (tarRowID < input.size()) {
                if (std::ranges::find(input.at(tarRowID), leftT) != input.at(tarRowID).end() &&
                    std::ranges::find(input.at(tarRowID), rightT) != input.at(tarRowID).end()) {
                    accu++;
                }
            }
        }
        row++;
    }

    return accu;
}

std::size_t
day3_2(std::string dataFile) {
    auto const input = day3_0(dataFile);

    size_t accu{};
    for (size_t firstRow{}; auto const &inpLine : input) {
        for (auto const firstCol : inpLine) {
            for (size_t secondRow = firstRow; auto const &rowToCheck : std::views::drop(input, firstRow)) {
                for (auto const secondCol :
                     std::views::filter(rowToCheck, [&](auto const &colID) { return colID > firstCol; })) {
                    size_t const rDif = secondRow - firstRow;
                    size_t const cDif = secondCol - firstCol;

                    if (firstCol >= rDif && (cDif + firstRow) < input.size()) {
                        if (secondCol >= rDif && (cDif + secondRow) < input.size()) {
                            if (std::ranges::find(input.at(cDif + firstRow), firstCol - rDif) !=
                                    input.at(cDif + firstRow).end() &&
                                std::ranges::find(input.at(cDif + secondRow), secondCol - rDif) !=
                                    input.at(cDif + secondRow).end()) {
                                accu++;
                            }
                        }
                    }
                }
                secondRow++;
            }
        }

        firstRow++;
    }

    return accu;
}

} // namespace AOC2026