#include <AOC_2022.h>
#include <cassert>
#include <incom_commons.hpp>
#include <incom_omni.hpp>
#include <incstd/solvers/directions.hpp>
#include <optional>
#include <ranges>


namespace AOC2022 {

namespace {
struct Pos {
    long long y{};
    long long x{};
};

std::optional<Pos>
catchupMove(Pos const &curDif) {
    std::optional<Pos> res   = std::nullopt;
    long long const    orred = std::abs(curDif.y) | std::abs(curDif.x);

    if (orred == 3ll) { res = Pos{(curDif.y / 2) + (curDif.y % 2), (curDif.x / 2) + (curDif.x % 2)}; }
    else if (orred == 2ll) { res = Pos{curDif.y / 2, curDif.x / 2}; }
    else if (orred > 3ll) { assert(false); }
    else {} // Nothing, it is alrady nullopt if distance is 0ll or 1ll
    return res;
};

} // namespace

auto
day9_0(std::string dataFile) {
    auto any_ctre = ctre::search<R"(\w+)">;
    auto d_ctre   = ctre::search<R"(\d+)">;
    auto inp      = incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, any_ctre, d_ctre);

    using DR = incsolv::directions::Dir;
    auto get_dir = [](char c) {
        DR res{};
        switch (c) {
            case 'D': res = DR::Down; break;
            case 'R': res = DR::Right; break;
            case 'U': res = DR::Up; break;
            case 'L': res = DR::Left; break;
        }
        return res;
    };

    return std::views::transform(inp,
                                 [&](auto const &pairVec) {
                                     return std::make_pair(get_dir(pairVec.front().front()), std::stoi(pairVec.back()));
                                 }) |
           std::ranges::to<std::vector>();
}

std::size_t
day9_1(std::string dataFile) {

    incom::omni::MD_Vector<unsigned char, 2> area{};
    area.expand_ifNecessary(0ll, 0ll);
    area[0ll, 0ll] = '#';

    Pos head{};
    Pos tail{};
    Pos curDif{};
    size_t tailPossCount = 1uz;
    
    auto input = day9_0(dataFile);
    for (auto const &instr : input) {
        long long const rowChng = incsolv::directions::row_step(instr.first);
        long long const colChng = incsolv::directions::col_step(instr.first);
        for (size_t step{}; step < instr.second; ++step) {
            head.y   += rowChng;
            head.x   += colChng;
            curDif.y  = head.y - tail.y;
            curDif.x  = head.x - tail.x;

            if (auto cuMove = catchupMove(curDif)) {
                tail.y += cuMove.value().y;
                tail.x += cuMove.value().x;
                area.expand_ifNecessary(tail.y, tail.x);
                if (area[tail.y, tail.x] != '#') {
                    tailPossCount++;
                    area[tail.y, tail.x] = '#';
                }
            }
        }
    }

    return tailPossCount;
}
std::size_t
day9_2(std::string dataFile) {

    incom::omni::MD_Vector<unsigned char, 2> area{};
    area.expand_ifNecessary(0ll, 0ll);
    area[0ll, 0ll] = '#';

    std::array<Pos, 10uz> knots{};
    size_t tailPossCount = 1uz;

    auto input       = day9_0(dataFile);
    auto knotPV_view = std::views::pairwise(knots);

    for (auto const &instr : input) {
        long long const rowHeadChng = incsolv::directions::row_step(instr.first);
        long long const colHeadChng = incsolv::directions::col_step(instr.first);
        for (size_t step{}; step < instr.second; ++step) {
            knots.front().y += rowHeadChng;
            knots.front().x += colHeadChng;

            for (auto &&[kn1, kn2] : knotPV_view) {
                if (auto cuMove = catchupMove(Pos{kn1.y - kn2.y, kn1.x - kn2.x})) {
                    kn2.y += cuMove.value().y;
                    kn2.x += cuMove.value().x;
                }
            }

            area.expand_ifNecessary(knots.back().y, knots.back().x);
            if (area[knots.back().y, knots.back().x] != '#') {
                tailPossCount++;
                area[knots.back().y, knots.back().x] = '#';
            }
        }
    }

    return tailPossCount;
}
} // namespace AOC2022