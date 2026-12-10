#include <AOC_2026.h>
#include <incom_commons.hpp>
#include <incstd/core/hashing.hpp>
#include <incstd/core/variant_utils.hpp>
#include <ranges>
#include <string>
#include <utility>
#include <variant>


namespace AOC2026 {

namespace {

struct InstrBase {
    std::string name{};
};

struct At;
struct From;
struct SameDistanceAs;
struct Between;

using vari    = std::variant<At, From, SameDistanceAs, Between>;
using variMap = ankerl::unordered_dense::map<std::string, vari, incstd::hashing::XXH3Hasher>;
using Tracker = ankerl::unordered_dense::map<std::string, std::optional<std::optional<std::pair<long long, long long>>>,
                                             incstd::hashing::XXH3Hasher>;
using vecMap  = std::vector<std::pair<std::string, vari>>;


struct At : InstrBase {
    long long row{};
    long long col{};

    std::pair<long long, long long>
    getMyPos(variMap const &instrs) const {
        return std::make_pair(row, col);
    }

    std::optional<std::pair<long long, long long>>
    getMyPos_2(vecMap const &instrs, Tracker &track) const {
        return std::make_pair(row, col);
    }
};

struct From : InstrBase {

    long long   byRow{};
    long long   byCol{};
    std::string fromName{};

    std::pair<long long, long long>
    getMyPos(variMap const &instrs) const;

    std::optional<std::pair<long long, long long>>
    getMyPos_2(vecMap const &instrs, Tracker &track) const;

    From
    gen_alternative() const {
        return From{fromName, byRow * -1, byCol * -1, name};
    }
};

struct SameDistanceAs : InstrBase {
    std::string from{};
    std::string other{};

    std::pair<long long, long long>
    getMyPos(variMap const &instrs) const;

    std::optional<std::pair<long long, long long>>
    getMyPos_2(vecMap const &instrs, Tracker &track) const;
};

struct Between : InstrBase {

    std::string betweenFirst{};
    std::string betweenSecond{};

    std::pair<long long, long long>
    getMyPos(variMap const &instrs) const;

    std::optional<std::pair<long long, long long>>
    getMyPos_2(vecMap const &instrs, Tracker &track) const;

    SameDistanceAs
    gen_alternative_1() const {
        return SameDistanceAs{betweenFirst, name, betweenSecond};
    }

    SameDistanceAs
    gen_alternative_2() const {
        return SameDistanceAs{betweenSecond, name, betweenFirst};
    }
};

auto
variView(vecMap const &vm, std::string const &val) {
    return std::views::filter(vm, [&](auto const &onePr) { return onePr.first == val; });
}

// Part 1
std::pair<long long, long long>
From::getMyPos(variMap const &instrs) const {
    auto resPair    = std::visit(incstd::variant_utils::Overloads{[&](auto &&instr) { return instr.getMyPos(instrs); }},
                                 instrs.at(fromName));
    resPair.first  += byRow;
    resPair.second += byCol;
    return resPair;
};

std::pair<long long, long long>
SameDistanceAs::getMyPos(variMap const &instrs) const {

    incstd::variant_utils::Overloads const ol{[&](auto &&instr) { return instr.getMyPos(instrs); }};
    auto                                   fromLoc  = std::visit(ol, instrs.at(from));
    auto                                   otherLoc = std::visit(ol, instrs.at(other));

    fromLoc.first  += (fromLoc.first - otherLoc.first);
    fromLoc.second += (fromLoc.second - otherLoc.second);
    return fromLoc;
};


std::pair<long long, long long>
Between::getMyPos(variMap const &instrs) const {

    incstd::variant_utils::Overloads const ol{[&](auto &&instr) { return instr.getMyPos(instrs); }};
    auto                                   firstLoc  = std::visit(ol, instrs.at(betweenFirst));
    auto                                   secondLoc = std::visit(ol, instrs.at(betweenSecond));

    firstLoc.first  += (secondLoc.first - firstLoc.first) / 2;
    firstLoc.second += (secondLoc.second - firstLoc.second) / 2;
    return firstLoc;
};


// Part 2
std::optional<std::pair<long long, long long>>
From::getMyPos_2(vecMap const &instrs, Tracker &track) const {
    std::optional<std::pair<long long, long long>> resOpt{};

    auto finder = [&]() {


    };


    resOpt = std::visit(incstd::variant_utils::Overloads{[&](auto &&instr) { return instr.getMyPos_2(instrs, track); }},
                        instrs.at(fromName));
    if (resOpt.has_value()) {
        resOpt->first  += byRow;
        resOpt->second += byCol;
    }
    return resOpt;
};

std::optional<std::pair<long long, long long>>
SameDistanceAs::getMyPos_2(vecMap const &instrs, Tracker &track) const {

    incstd::variant_utils::Overloads const ol{[&](auto &&instr) { return instr.getMyPos_2(instrs, track); }};

    auto firstLoc  = std::visit(ol, instrs.at(from));
    auto secondLoc = std::visit(ol, instrs.at(other));

    if (firstLoc.has_value() && secondLoc.has_value()) {
        firstLoc->first  += (firstLoc->first - secondLoc->first);
        firstLoc->second += (firstLoc->second - secondLoc->second);
    }
    return firstLoc;
};


std::optional<std::pair<long long, long long>>
Between::getMyPos_2(vecMap const &instrs, Tracker &track) const {
    incstd::variant_utils::Overloads const ol{[&](auto &&instr) { return instr.getMyPos_2(instrs, track); }};
    auto                                   firstLoc  = std::visit(ol, instrs.at(betweenFirst));
    auto                                   secondLoc = std::visit(ol, instrs.at(betweenSecond));

    if (firstLoc.has_value() && secondLoc.has_value()) {
        firstLoc->first  += (secondLoc->first - firstLoc->first) / 2;
        firstLoc->second += (secondLoc->second - firstLoc->second) / 2;
        return firstLoc;
    }
};


} // namespace

auto
day7_0(std::string dataFile) {
    auto any_ctre     = ctre::search<R"(.+)">;
    auto d_ctre       = ctre::search<R"(-?\d+)">;
    auto at_ctre      = ctre::search<R"(at)">;
    auto from_ctre    = ctre::search<R"(from)">;
    auto between_ctre = ctre::search<R"(between)">;
    auto anycaps_ctre = ctre::search<R"(\b[A-Z]+\b)">;
    auto input        = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();

    variMap resMap{};
    for (auto &line : input) {
        if (auto match = at_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, d_ctre, d_ctre);
            resMap.insert({parsed.front(), At{parsed.front(), std::stoll(parsed.at(1)), std::stoll(parsed.at(2))}});
        }
        else if (auto match = from_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, d_ctre, d_ctre,
                                                                                    anycaps_ctre);
            resMap.insert({parsed.front(),
                           From{parsed.front(), std::stoll(parsed.at(1)), std::stoll(parsed.at(2)), parsed.back()}});
        }
        else if (auto match = between_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, anycaps_ctre,
                                                                                    anycaps_ctre);
            resMap.insert({parsed.front(), Between{parsed.front(), parsed.at(1), parsed.at(2)}});
        }
        else { assert(false); }
    }

    return resMap;
}
auto
day7_00(std::string dataFile) {
    auto any_ctre     = ctre::search<R"(.+)">;
    auto d_ctre       = ctre::search<R"(-?\d+)">;
    auto at_ctre      = ctre::search<R"(at)">;
    auto from_ctre    = ctre::search<R"(from)">;
    auto between_ctre = ctre::search<R"(between)">;
    auto anycaps_ctre = ctre::search<R"(\b[A-Z]+\b)">;
    auto input        = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();

    vecMap resMap{};
    for (auto &line : input) {
        if (auto match = at_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, d_ctre, d_ctre);
            resMap.push_back({parsed.front(), At{parsed.front(), std::stoll(parsed.at(1)), std::stoll(parsed.at(2))}});
        }
        else if (auto match = from_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, d_ctre, d_ctre,
                                                                                    anycaps_ctre);
            resMap.push_back({parsed.front(),
                              From{parsed.front(), std::stoll(parsed.at(1)), std::stoll(parsed.at(2)), parsed.back()}});
        }
        else if (auto match = between_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, anycaps_ctre,
                                                                                    anycaps_ctre);
            resMap.push_back({parsed.front(), Between{parsed.front(), parsed.at(1), parsed.at(2)}});
        }
        else { assert(false); }
    }

    return resMap;
}


std::string
day7_1(std::string dataFile) {

    auto        input     = day7_0(dataFile);
    auto const &shvlEntry = input.at("SHOVEL");
    auto        res       = std::visit([&](auto &&instr) { return instr.getMyPos(input); }, shvlEntry);

    std::string stringified{std::to_string(res.first)};
    stringified.push_back(',');
    stringified.append(std::to_string(res.second));
    return stringified;
}

std::string
day7_2(std::string dataFile) {

    auto input = day7_00(dataFile);

    std::vector arc(std::from_range, input);

    std::ranges::sort(arc, [](auto const &a, auto const &b) { return a.first < b.first; });
    auto origArc = arc;

    // Perform reverse mapping
    {
        decltype(arc) toAdd;
        auto          ot = incstd::variant_utils::Overloads{[&](auto const &a) { return; },
                                                            [&](From const &a) {
                                                       auto alt = a.gen_alternative();

                                                       toAdd.push_back(std::make_pair(alt.name, alt));
                                                            },
                                                            [&](Between const &a) {
                                                       auto one = a.gen_alternative_1();
                                                       auto two = a.gen_alternative_2();

                                                       toAdd.push_back(std::make_pair(one.name, one));
                                                       toAdd.push_back(std::make_pair(two.name, two));
                                                            }};
        for (auto const &[name, var] : arc) { std::visit(ot, var); }
        int b{};
        arc.append_range(std::move(toAdd));
    }
    std::ranges::sort(arc, [](auto const &a, auto const &b) { return a.first < b.first; });
    auto onlyNames =
        std::views::transform(arc, [](auto const &pr) { return std::make_pair(pr.first, std::optional<int>{}); });
    Tracker track(onlyNames.begin(), onlyNames.end());


    int a{};

    return "";
}

} // namespace AOC2026