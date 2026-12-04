#include <AOC_2026.h>
#include <algorithm>
#include <incom_commons.hpp>
#include <incstd/core/views.hpp>
#include <ranges>
#include <string>
#include <vector>

namespace AOC2026 {

auto
day4_0(std::string dataFile) {
    auto any_ctre = ctre::search<R"(.+)">;
    return incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();
}

std::size_t
day4_1(std::string dataFile) {
    auto         input   = day4_0(dataFile);
    size_t const maxSize = std::ranges::fold_left(
        input, 0uz, [](auto const &init, auto const &line) { return std::max(init, line.size()); });


    auto v2 = std::views::transform(input, [](auto const &inpLine) {
        auto chunksSzToTry = std::views::iota(1uz, inpLine.size() + 1);

        auto iter = std::ranges::find_if(chunksSzToTry, [&](auto const &chunkToVer) {
            auto const io = std::views::iota(0uz, chunkToVer) | std::views::transform([&](auto const &skip) {
                                char   lastChar = '?';
                                size_t difCount{};
                                for (auto const &c : std::views::drop(inpLine, skip) | std::views::stride(chunkToVer)) {
                                    if (c != '?') {
                                        if (c != lastChar) {
                                            difCount++;
                                            lastChar = c;
                                        }
                                    }
                                }
                                if (difCount > 1) { return false; }
                                return true;
                            });

            return std::ranges::all_of(io, [](auto const &item) { return item == true; });
        });

        if (iter == chunksSzToTry.end()) { assert(false); }
        return *iter;
    });

    return std::ranges::fold_left(v2, 0uz, std::plus{});
}

std::size_t
day4_2(std::string dataFile) {
    auto const input = std::views::join(day4_0(dataFile)) | std::ranges::to<std::vector>();
    
    auto chunksSzToTry = std::views::iota(1uz, input.size() + 1);

    auto iter = std::ranges::find_if(chunksSzToTry, [&](auto const &chunkToVer) {
        auto const io = std::views::iota(0uz, chunkToVer) | std::views::transform([&](auto const &skip) {
                            char   lastChar = '?';
                            size_t difCount{};
                            for (auto const &c : std::views::drop(input, skip) | std::views::stride(chunkToVer)) {
                                if (c != '?') {
                                    if (c != lastChar) {
                                        difCount++;
                                        lastChar = c;
                                    }
                                }
                            }
                            if (difCount > 1) { return false; }
                            return true;
                        });

        return std::ranges::all_of(io, [](auto const &item) { return item == true; });
    });

    if (iter == chunksSzToTry.end()) { assert(false); }
    return *iter;
}

} // namespace AOC2026