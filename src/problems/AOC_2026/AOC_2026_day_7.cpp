#include <AOC_2026.h>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <incom_commons.hpp>
#include <incstd/core/hashing.hpp>
#include <incstd/core/variant_utils.hpp>
#include <limits>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>


namespace AOC2026 {

namespace {

struct InstrBase {
    std::string name{};
};

struct At;
struct From;
struct SameDistanceAs;
struct Between;

using Pos     = std::pair<long long, long long>;
using vari    = std::variant<At, From, SameDistanceAs, Between>;
using variMap = ankerl::unordered_dense::map<std::string, vari, incstd::hashing::XXH3Hasher>;


struct At : InstrBase {
    long long row{};
    long long col{};

    Pos
    getMyPos(variMap const &instrs) const {
        return std::make_pair(row, col);
    }
};

struct From : InstrBase {

    long long   byRow{};
    long long   byCol{};
    std::string fromName{};

    Pos
    getMyPos(variMap const &instrs) const;

    From
    gen_alternative() const {
        return From{fromName, byRow * -1, byCol * -1, name};
    }
};

struct SameDistanceAs : InstrBase {
    std::string from{};
    std::string other{};

    Pos
    getMyPos(variMap const &instrs) const;
};

struct Between : InstrBase {

    std::string betweenFirst{};
    std::string betweenSecond{};

    Pos
    getMyPos(variMap const &instrs) const;

    SameDistanceAs
    gen_alternative_1() const {
        return SameDistanceAs{betweenFirst, name, betweenSecond};
    }

    SameDistanceAs
    gen_alternative_2() const {
        return SameDistanceAs{betweenSecond, name, betweenFirst};
    }
};

// Part 1
Pos
From::getMyPos(variMap const &instrs) const {
    auto resPair    = std::visit(incstd::variant_utils::Overloads{[&](auto &&instr) { return instr.getMyPos(instrs); }},
                                 instrs.at(fromName));
    resPair.first  += byRow;
    resPair.second += byCol;
    return resPair;
};

Pos
SameDistanceAs::getMyPos(variMap const &instrs) const {

    incstd::variant_utils::Overloads const ol{[&](auto &&instr) { return instr.getMyPos(instrs); }};
    auto                                   fromLoc  = std::visit(ol, instrs.at(from));
    auto                                   otherLoc = std::visit(ol, instrs.at(other));

    fromLoc.first  += (fromLoc.first - otherLoc.first);
    fromLoc.second += (fromLoc.second - otherLoc.second);
    return fromLoc;
};


Pos
Between::getMyPos(variMap const &instrs) const {

    incstd::variant_utils::Overloads const ol{[&](auto &&instr) { return instr.getMyPos(instrs); }};
    auto                                   firstLoc  = std::visit(ol, instrs.at(betweenFirst));
    auto                                   secondLoc = std::visit(ol, instrs.at(betweenSecond));

    firstLoc.first  += (secondLoc.first - firstLoc.first) / 2;
    firstLoc.second += (secondLoc.second - firstLoc.second) / 2;
    return firstLoc;
};


std::vector<vari>
parseInstructions(std::string &dataFile) {
    auto any_ctre     = ctre::search<R"(.+)">;
    auto d_ctre       = ctre::search<R"(-?\d+)">;
    auto at_ctre      = ctre::search<R"(at)">;
    auto from_ctre    = ctre::search<R"(from)">;
    auto between_ctre = ctre::search<R"(between)">;
    auto anycaps_ctre = ctre::search<R"(\b[A-Z]+\b)">;
    auto input        = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();

    std::vector<vari> instructions;
    for (auto &line : input) {
        if (auto match = at_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, d_ctre, d_ctre);
            instructions.emplace_back(At{parsed.front(), std::stoll(parsed.at(1)), std::stoll(parsed.at(2))});
        }
        else if (auto match = from_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, d_ctre, d_ctre,
                                                                                    anycaps_ctre);
            instructions.emplace_back(
                From{parsed.front(), std::stoll(parsed.at(1)), std::stoll(parsed.at(2)), parsed.back()});
        }
        else if (auto match = between_ctre(line)) {
            auto parsed = incom::aoc::parseInputUsingCTRE::processOneLineRPToneVect(line, anycaps_ctre, anycaps_ctre,
                                                                                    anycaps_ctre);
            instructions.emplace_back(Between{parsed.front(), parsed.at(1), parsed.at(2)});
        }
        else { assert(false); }
    }
    return instructions;
}

Pos
solvePosition(std::vector<vari> const &instructions, std::string const &target) {
    // Assign a matrix column to every point, including points only mentioned by another instruction.
    std::unordered_map<std::string, std::size_t> indices;
    auto addName = [&](std::string const &name) { indices.try_emplace(name, indices.size()); };
    for (auto const &instruction : instructions) {
        std::visit(incstd::variant_utils::Overloads{[&](At const &a) { addName(a.name); },
                                                    [&](From const &a) {
                                                        addName(a.name);
                                                        addName(a.fromName);
                                                    },
                                                    [&](Between const &a) {
                                                        addName(a.name);
                                                        addName(a.betweenFirst);
                                                        addName(a.betweenSecond);
                                                    },
                                                    [&](SameDistanceAs const &a) {
                                                        addName(a.name);
                                                        addName(a.from);
                                                        addName(a.other);
                                                    }},
                   instruction);
    }

    auto const targetIt = indices.find(target);
    if (targetIt == indices.end()) { throw std::runtime_error("Unknown target point: " + target); }

    // Each instruction is an equation. The first n columns are point coefficients;
    // the last two are the row and column right-hand sides, solved simultaneously.
    // At: A = p; From: A - B = d; Between: 2*M - A - B = 0;
    // SameDistanceAs: A - 2*B + C = 0.
    auto const                            n = indices.size();
    std::vector<std::vector<long double>> matrix(instructions.size(), std::vector<long double>(n + 2));
    for (std::size_t i = 0; i < instructions.size(); ++i) {
        auto &row         = matrix[i];
        // Add rather than assign: a point may occur more than once in an equation.
        auto  coefficient = [&](std::string const &name, long double value) { row[indices.at(name)] += value; };
        std::visit(incstd::variant_utils::Overloads{[&](At const &a) {
                                                        coefficient(a.name, 1);
                                                        row[n]     = a.row;
                                                        row[n + 1] = a.col;
                                                    },
                                                    [&](From const &a) {
                                                        coefficient(a.name, 1);
                                                        coefficient(a.fromName, -1);
                                                        row[n]     = a.byRow;
                                                        row[n + 1] = a.byCol;
                                                    },
                                                    [&](Between const &a) {
                                                        coefficient(a.name, 2);
                                                        coefficient(a.betweenFirst, -1);
                                                        coefficient(a.betweenSecond, -1);
                                                    },
                                                    [&](SameDistanceAs const &a) {
                                                        coefficient(a.name, 1);
                                                        coefficient(a.from, -2);
                                                        coefficient(a.other, 1);
                                                    }},
                   instructions[i]);
    }

    // Gauss-Jordan elimination: normalize each pivot and eliminate its column from
    // every other row. Keep the original equations for a later residual check.
    auto const               original = matrix;
    constexpr long double    epsilon  = 1e-12L;
    // A missing pivot marks a free variable; matrix.size() is the sentinel.
    std::vector<std::size_t> pivotRows(n, matrix.size());
    std::size_t              nextRow = 0;
    for (std::size_t col = 0; col < n && nextRow < matrix.size(); ++col) {
        // Partial pivoting chooses the largest available coefficient to reduce rounding errors.
        std::size_t pivot = nextRow;
        for (std::size_t row = nextRow + 1; row < matrix.size(); ++row) {
            if (std::abs(matrix[row][col]) > std::abs(matrix[pivot][col])) { pivot = row; }
        }
        if (std::abs(matrix[pivot][col]) < epsilon) { continue; }
        std::swap(matrix[pivot], matrix[nextRow]);
        auto const divisor = matrix[nextRow][col];
        for (auto &value : matrix[nextRow]) { value /= divisor; }
        for (std::size_t row = 0; row < matrix.size(); ++row) {
            if (row == nextRow) { continue; }
            auto const factor = matrix[row][col];
            if (factor == 0) { continue; }
            for (std::size_t j = 0; j < n + 2; ++j) { matrix[row][j] -= factor * matrix[nextRow][j]; }
        }
        pivotRows[col] = nextRow++;
    }

    // The target can be unique even if other points are free, provided its
    // reduced equation has a pivot and does not depend on any free variable.
    auto const targetRow = pivotRows[targetIt->second];
    if (targetRow == matrix.size()) { throw std::runtime_error("Target position is not uniquely determined"); }
    for (std::size_t col = 0; col < n; ++col) {
        if (pivotRows[col] == matrix.size() && std::abs(matrix[targetRow][col]) >= epsilon) {
            throw std::runtime_error("Target position is not uniquely determined");
        }
    }

    // Set free variables to zero and check the resulting solution against the
    // original equations, allowing for floating-point rounding error.
    for (auto const &row : original) {
        for (std::size_t axis = 0; axis < 2; ++axis) {
            long double result = 0;
            for (std::size_t col = 0; col < n; ++col) {
                if (pivotRows[col] != matrix.size()) { result += row[col] * matrix[pivotRows[col]][n + axis]; }
            }
            if (! std::isfinite(result) ||
                std::abs(result - row[n + axis]) > 1e-7L * std::max(1.0L, std::abs(row[n + axis]))) {
                throw std::runtime_error("Inconsistent or numerically unstable position constraints");
            }
        }
    }

    // Puzzle coordinates must be integral and fit in Pos; reject unreliable results.
    auto toInteger = [](long double value) {
        auto const rounded = std::round(value);
        if (! std::isfinite(value) || std::abs(value - rounded) > 1e-6L ||
            rounded < static_cast<long double>(std::numeric_limits<long long>::min()) ||
            rounded >= static_cast<long double>(std::numeric_limits<long long>::max())) {
            throw std::runtime_error("Target coordinate is not a representable integer");
        }
        return static_cast<long long>(rounded);
    };
    return {toInteger(matrix[targetRow][n]), toInteger(matrix[targetRow][n + 1])};
}

} // namespace

auto
day7_0(std::string dataFile) {
    variMap resMap{};
    for (auto const &instruction : parseInstructions(dataFile)) {
        auto const &name = std::visit([](auto const &a) -> std::string const & { return a.name; }, instruction);
        resMap.insert({name, instruction});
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
    auto const pos = solvePosition(parseInstructions(dataFile), "X");
    return std::to_string(pos.first) + "," + std::to_string(pos.second);
}

} // namespace AOC2026