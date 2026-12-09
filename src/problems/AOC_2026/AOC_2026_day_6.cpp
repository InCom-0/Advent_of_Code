#include <AOC_2026.h>
#include <algorithm>
#include <ankerl/unordered_dense.h>
#include <concepts>
#include <incom_commons.hpp>
#include <incstd/core/matrix.hpp>
#include <iterator>
#include <optional>
#include <string>


namespace AOC2026 {

namespace {

template <std::ranges::input_range Range, typename Projection = std::identity,
          typename ReverseProjection = std::identity>
requires std::invocable<Projection &, std::ranges::range_reference_t<Range>> &&
         std::ranges::input_range<std::invoke_result_t<Projection &, std::ranges::range_reference_t<Range>>> &&
         std::integral<
             std::ranges::range_value_t<std::invoke_result_t<Projection &, std::ranges::range_reference_t<Range>>>> &&
         std::invocable<ReverseProjection &, std::vector<std::size_t>>
auto
remapIntegralValues(Range &&input, Projection projection = {}, ReverseProjection reverseProjection = {}) {
    using ProjectedRange = std::invoke_result_t<Projection &, std::ranges::range_reference_t<Range>>;
    using Value          = std::ranges::range_value_t<ProjectedRange>;
    using Result         = std::remove_cvref_t<std::invoke_result_t<ReverseProjection &, std::vector<std::size_t>>>;

    std::vector<std::vector<Value>>                  projected;
    ankerl::unordered_dense::map<Value, std::size_t> remap;
    std::vector<Value>                               keys;
    for (auto &&element : input) {
        auto &&values = std::invoke(projection, std::forward<decltype(element)>(element));
        auto  &row    = projected.emplace_back();
        for (Value value : values) {
            row.push_back(value);
            if (remap.try_emplace(value, 0).second) { keys.push_back(value); }
        }
    }

    std::ranges::sort(keys);
    for (std::size_t index{}; index < keys.size(); ++index) { remap.at(keys[index]) = index; }

    return std::vector(std::from_range, std::views::transform(projected, [&](auto const &row) {
                           return std::invoke(
                               reverseProjection,
                               std::vector(std::from_range,
                                           std::views::transform(row, [&](auto const &ind) { return remap.at(ind); })));
                       }));
}
} // namespace

auto
day6_0(std::string dataFile) {

    auto d_ctre = ctre::search<R"(\d+)">;
    auto input  = incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, d_ctre);


    auto remappedIndices = remapIntegralValues(input, [](std::vector<std::string> const &orig) {
        return orig | std::views::transform([](auto const &str) { return std::stoull(str); });
    });

    size_t maxID{};
    for (auto const &oneVal : remappedIndices | std::views::join) { maxID = std::max(maxID, oneVal); }

    std::vector res{std::from_range, std::views::iota(0uz, maxID + 1) | std::views::transform([](auto const &id) {
                                         return std::make_pair(id, std::vector<size_t>{});
                                     })};

    for (auto const &remapLine : remappedIndices) {
        res.at(remapLine.front()).second.append_range(std::views::drop(remapLine, 1));
        for (auto const &revsrc : std::views::drop(remapLine, 1)) {
            res.at(revsrc).second.push_back(remapLine.front());
        }
    }

    return res;
}

std::size_t
day6_1(std::string dataFile) {

    auto inp     = day6_0(dataFile);
    auto corners = std::views::filter(inp, [](auto const &onePr) { return onePr.second.size() == 2uz; }) |
                   std::ranges::to<std::vector>();

    auto bfs = [&](size_t const &startID) {
        std::vector<int> explored(inp.size(), 0);
        size_t           explCount{1uz};
        explored.at(startID) = 1;

        incstd::buffers::DoubleBuffer<std::vector<size_t>> db{};
        db.getCurrent().push_back(startID);

        std::vector res{1uz, std::vector{db.getCurrent()}};

        while (explCount < inp.size()) {
            for (auto const &src : db.getCurrent()) {
                for (auto const &possibleTar : inp.at(src).second) {
                    if (explored.at(possibleTar) == 0) {
                        explored.at(possibleTar) = 1;
                        explCount++;
                        db.getNext().push_back(possibleTar);
                    }
                }
            }
            res.push_back(db.getNext());
            db.swap_buffers();
            db.getNext().clear();
        }

        return res;
    };

    std::vector<std::vector<std::vector<size_t>>> track;
    auto                                          res1 = bfs(corners.front().first);

    auto find = [&]() {
        std::optional<size_t> res;
        auto                  res1_midLine = res1.at(res1.size() / 2);
        for (auto const &corner : std::views::drop(corners, 1)) {
            if (std::ranges::find(res1_midLine, corner.first) != res1_midLine.end()) {
                auto res2 = bfs(corner.first);

                for (auto const &idInOther : res2.at(res2.size() / 2)) {
                    if (std::ranges::find(res1.at(res1.size() / 2), idInOther) != res1.at(res1.size() / 2).end()) {
                        res = idInOther;
                        goto RET;
                    }
                }
            }
        }
    RET:
        return res;
    };
    auto res = find();

    if (not res.has_value()) { assert(false); }
    return res.value() + 1;
}

std::string
day6_2(std::string dataFile) {
    auto inp     = day6_0(dataFile);
    auto corners = std::views::filter(inp, [](auto const &onePr) { return onePr.second.size() == 2uz; }) |
                   std::ranges::to<std::vector>();

    auto bfs = [&](size_t const &startID, auto &&posTars) {
        std::vector<std::optional<std::vector<size_t>>> explored(inp.size(), std::nullopt);
        size_t                                          explCount{1uz};
        explored.at(startID) = std::vector<size_t>{startID};

        incstd::buffers::DoubleBuffer<std::vector<size_t>> db{};
        db.getCurrent().push_back(startID);

        std::vector<size_t> res;
        while (explCount < inp.size()) {
            for (auto const &src : db.getCurrent()) {
                for (auto const &possibleTar : inp.at(src).second) {
                    if (explored.at(possibleTar) == std::nullopt) {
                        explored.at(possibleTar) = explored.at(src);
                        explored.at(possibleTar)->push_back(possibleTar);
                        if (std::ranges::find_if(posTars, [&](auto const &tar) { return tar == possibleTar; }) !=
                            posTars.end()) {
                            res = explored.at(possibleTar).value();
                            goto RET;
                        }
                        explCount++;
                        db.getNext().push_back(possibleTar);
                    }
                }
            }
            db.swap_buffers();
            db.getNext().clear();
        }
    RET:
        return res;
    };

    std::vector<std::vector<size_t>> map{
        bfs(corners.front().first, std::views::transform(corners, [](auto const &pr) { return pr.first; }))};
    auto joinedVisi = std::views::join(map);

    while (std::ranges::distance(joinedVisi) < inp.size()) {
        auto const &lastLeft  = map.back().front();
        auto const &lastRight = map.back().back();

        auto findSeed = [&](size_t const &last) {
            size_t res;
            for (auto const &tar : inp.at(last).second) {
                if (std::ranges::find(joinedVisi, tar) == joinedVisi.end()) {
                    res = tar;
                    goto RET;
                }
            }
            assert(false);
        RET:
            return res;
        };

        size_t newLeft{findSeed(lastLeft)};
        size_t newRight{findSeed(lastRight)};

        map.push_back(bfs(newLeft, std::views::single(newRight)));
    }

    std::array<std::pair<size_t, size_t>, 3uz> toVerify{{{47, 30}, {29, 59}, {56, 35}}};

    auto isSameDist = [](std::pair<size_t, size_t> const &oneLeft, std::pair<size_t, size_t> const &oneRight,
                         std::pair<size_t, size_t> const &otherLeft, std::pair<size_t, size_t> const &otherRight) {
        auto test = otherRight.first - otherLeft.first;
        return (oneRight.first - oneLeft.first == otherRight.first - otherLeft.first) &&
               (oneRight.first - oneLeft.first == otherRight.first - otherLeft.first);
    };

    auto getLoc = [&](size_t const &toFind) -> std::optional<std::pair<size_t, size_t>> {
        std::optional<std::pair<size_t, size_t>> res{};
        for (size_t r{}; r < map.size(); ++r) {
            for (size_t c{}; c < map.at(r).size(); ++c) {
                if (map[r].at(c) == toFind) {
                    res = {r, c};
                    goto RET;
                }
            }
        }
    RET:
        return res;
    };

    auto const locToFind = *std::ranges::max_element(joinedVisi, std::less{});

    auto verify = [&]() {
        std::optional<std::pair<size_t, size_t>> res{};

        auto loc_0 = getLoc(0uz);
        auto loc_1 = getLoc(1uz);
        auto loc_2 = getLoc(2uz);

        if (isSameDist(loc_0.value(), loc_1.value(), toVerify[0], toVerify[1]) &&
            isSameDist(loc_1.value(), loc_2.value(), toVerify[1], toVerify[2])) {
            res = getLoc(locToFind);

            res->first  += toVerify[0].first - loc_0.value().first;
            res->second += toVerify[0].second - loc_0.value().second;
        }

        return res;
    };

    auto execVersionVerify = [&]() {
        std::optional<std::pair<size_t, size_t>> res{};

        if (res = verify(); res.has_value()) { goto RET; }
        for (size_t i{}; i < 3uz; ++i) {
            incstd::matrix::matrixRotateLeft(map);
            if (res = verify(); res.has_value()) { goto RET; }
        }
        for (auto &mapLine : map) { std::ranges::reverse(mapLine); }

        if (res = verify(); res.has_value()) { goto RET; }
        for (size_t i{}; i < 3uz; ++i) {
            if (res = verify(); res.has_value()) { goto RET; }
        }
    RET:
        return res;
    };

    auto res = execVersionVerify();
    if (not res) { assert(false); }

    std::string stringified{std::to_string(res.value().first)};
    stringified.push_back(',');
    stringified.append(std::to_string(res.value().second));
    return stringified;
}

} // namespace AOC2026