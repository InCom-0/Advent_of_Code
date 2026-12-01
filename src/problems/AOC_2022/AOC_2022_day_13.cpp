#include <AOC_2022.h>
#include <algorithm>
#include <incom_commons.hpp>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <variant>

namespace AOC2022 {

namespace {
struct List {
    std::vector<std::variant<List, size_t>> vals;

    List(std::string_view str) {
        std::optional<size_t> curVal{};
        for (size_t id = 1uz; id < str.size(); ++id) {
            if (str[id] == '[') {
                size_t idOfEnd = id + 1;
                size_t nested{};
                while (str[idOfEnd] != ']' || nested != 0) {
                    if (str[idOfEnd] == '[') { nested++; }
                    else if (str[idOfEnd] == ']') { nested--; }
                    idOfEnd++;
                }
                vals.push_back(List(std::string_view(str.begin() + id, str.begin() + idOfEnd + 1)));
                id     = idOfEnd;
                curVal = std::nullopt;
            }
            else if (str[id] == ',' || str[id] == ']') {
                if (curVal) {
                    vals.push_back(curVal.value());
                    curVal = std::nullopt;
                }
            }
            else {
                if (not curVal) { curVal = 0uz; }
                curVal.value() *= 10;
                curVal.value() += (str[id] - '0');
            }
        }
    }

    List(size_t const &v)
        : vals{v} {}


    std::weak_ordering
    operator<=>(List const &other) const {
        auto result = comp(*this, other);
        if (! result) { return std::weak_ordering::equivalent; }
        return *result ? std::weak_ordering::less : std::weak_ordering::greater;
    }

    bool
    operator==(List const &other) const {
        return ! comp(*this, other).has_value();
    }

    static constexpr std::optional<bool>
    comp(List const &left, List const &right) {
        for (auto const &[itemL, itemR] : std::views::zip(left.vals, right.vals)) {
            if (itemL.index() == itemR.index()) {
                if (itemL.index() == 0) {
                    if (auto r = List::comp(std::get<0>(itemL), std::get<0>(itemR))) { return r; }
                }
                else {
                    // Both are values
                    if (std::get<1>(itemL) < std::get<1>(itemR)) { return true; }
                    else if (std::get<1>(itemL) > std::get<1>(itemR)) { return false; }
                }
            }
            else {
                if (itemL.index() == 0) {
                    // itemL is a List
                    if (auto r = List::comp(std::get<0>(itemL), List(std::get<1>(itemR)))) { return r; }
                }
                else {
                    // itemR is a List
                    if (auto r = List::comp(List(std::get<1>(itemL)), std::get<0>(itemR))) { return r; }
                }
            }
        }
        if (left.vals.size() != right.vals.size()) { return left.vals.size() < right.vals.size(); }
        return std::nullopt;
    }
    
    static constexpr bool
    compRAW(List const &left, List const &right) {
        if (auto res = comp(left, right)) { return res.value(); }
        else { assert(false); }
        std::unreachable();
    }


    constexpr std::optional<bool>
    comp(List const &other) {
        return List::comp(*this, other);
    }
};


} // namespace


auto
day13_0(std::string dataFile) {
    auto any_ctre = ctre::search<R"(.+)">;
    auto inp      = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();

    std::vector<std::pair<List, List>> res;
    for (auto const &oneChunk : std::views::chunk(inp, 2)) {
        res.push_back({List(oneChunk.front()), List(oneChunk.back())});
    }

    return res;
}
auto
day13_00(std::string dataFile) {
    auto any_ctre = ctre::search<R"(.+)">;
    auto inp      = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();

    std::vector<List> res;
    for (auto const &line : inp) { res.push_back(List(line)); }

    return res;
}


std::size_t
day13_1(std::string dataFile) {

    auto input = day13_0(dataFile);

    size_t accu{};
    for (size_t id = 1uz; auto const &[left, right] : input) {
        if (auto compRes = List::comp(left, right)) {
            if (compRes.value()) { accu += id; }
        }
        else { assert(false); }
        id++;
    }

    return accu;
}


std::size_t
day13_2(std::string dataFile) {
    auto input     = day13_00(dataFile);
    auto divider_1 = List{List{2uz}};
    auto divider_2 = List{List{6uz}};

    input.push_back(divider_1);
    input.push_back(divider_2);

    std::ranges::sort(input, &List::compRAW);
    size_t res = 1uz;

    for (size_t id = 1uz; auto const &one : input) {
        if (one == divider_1 || one == divider_2) { res *= id; }
        id++;
    }
    return res;
}
} // namespace AOC2022