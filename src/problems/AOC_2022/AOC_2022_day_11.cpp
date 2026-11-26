#include <AOC_2022.h>
#include <algorithm>
#include <functional>
#include <incom_commons.hpp>
#include <ranges>
#include <stdexcept>

namespace AOC2022 {
enum class OperationType : std::uint8_t {
    plus = 0,
    multiplies,
    multiplisWithSelf
};

struct Monkey {
    std::vector<size_t> curItems{};

    size_t              otherOpVal{};
    OperationType const ot;

    size_t testDivisor{1uz};
    size_t throwToOnSuccess{};
    size_t throwToOnFail{};


    bool
    testItem(size_t const &item) {
        return not(item % testDivisor);
    }

    std::pair<size_t, size_t>
    processItemDest(size_t item) {
        switch (ot) {
            case OperationType::plus:              item += otherOpVal; break;
            case OperationType::multiplies:        item *= otherOpVal; break;
            case OperationType::multiplisWithSelf: item *= item; break;
        }
        item /= 3uz;

        return {item, testItem(item) ? throwToOnSuccess : throwToOnFail};
        ;
    }
};

struct Item {
    std::vector<size_t> distToDivisors;
};

struct MonkeyN {
    std::vector<Item> curItems{};
    size_t            divisorID{};

    size_t const        otherOpVal{};
    OperationType const ot;

    size_t testDivisor{1uz};
    size_t throwToOnSuccess{};
    size_t throwToOnFail{};


    bool
    testItem(Item const &item) {
        return item.distToDivisors.at(divisorID) == 0;
    }

    std::pair<Item, size_t>
    processItemDest(Item item, std::vector<size_t> const &divisors) {
        switch (ot) {
            case OperationType::plus:
                {
                    for (size_t id{}; auto &oneDiviDist : item.distToDivisors) {
                        oneDiviDist += otherOpVal;
                        oneDiviDist %= divisors.at(id);
                        ++id;
                    }
                    break;
                }
            case OperationType::multiplies:
                {
                    for (size_t id{}; auto &oneDiviDist : item.distToDivisors) {
                        oneDiviDist *= otherOpVal;
                        oneDiviDist %= divisors.at(id);
                        ++id;
                    }
                    break;
                }
            case OperationType::multiplisWithSelf:
                {
                    for (size_t id{}; auto &remainder : item.distToDivisors) {
                        remainder = (remainder * remainder) % divisors.at(id++);
                    }
                    break;
                }
        }

        return {item, testItem(item) ? throwToOnSuccess : throwToOnFail};
    }
};


std::vector<Monkey>
day11_0(std::string dataFile) {
    auto token_ctre = ctre::search<R"(\d+|[+*]|old)">;
    auto parsed     = incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, token_ctre);
    if (parsed.size() == 1 && parsed.front() == std::vector<std::string>{"STREAM NOT OPEN"}) {
        throw std::runtime_error("Could not open monkey input: " + dataFile);
    }

    std::vector<Monkey> monkeys;
    size_t              line{};
    while (line < parsed.size()) {
        if (parsed[line].empty()) {
            ++line;
            continue;
        }
        if (parsed.size() - line < 6 || parsed[line].size() != 1 ||
            std::stoull(parsed[line].front()) != monkeys.size() || parsed[line + 2].size() != 3 ||
            parsed[line + 2][0] != "old" || parsed[line + 3].size() != 1 || parsed[line + 4].size() != 1 ||
            parsed[line + 5].size() != 1) {
            throw std::runtime_error("Invalid monkey input at line " + std::to_string(line + 1));
        }

        auto const   &operation = parsed[line + 2];
        OperationType operationType;
        size_t        operand{};
        if (operation[1] == "*" && operation[2] == "old") { operationType = OperationType::multiplisWithSelf; }
        else if ((operation[1] == "+" || operation[1] == "*") && operation[2] != "old") {
            operationType = operation[1] == "+" ? OperationType::plus : OperationType::multiplies;
            operand       = std::stoull(operation[2]);
        }
        else { throw std::runtime_error("Invalid monkey operation at line " + std::to_string(line + 3)); }

        std::vector<size_t> items;
        for (auto const &item : parsed[line + 1]) { items.push_back(std::stoull(item)); }
        auto divisor = std::stoull(parsed[line + 3].front());
        if (divisor == 0) { throw std::runtime_error("Monkey test divisor must be nonzero"); }
        monkeys.push_back({std::move(items), operand, operationType, divisor, std::stoull(parsed[line + 4].front()),
                           std::stoull(parsed[line + 5].front())});
        line += 6;
    }
    if (monkeys.empty()) { throw std::runtime_error("Monkey input is empty"); }
    for (auto const &monkey : monkeys) {
        if (monkey.throwToOnSuccess >= monkeys.size() || monkey.throwToOnFail >= monkeys.size()) {
            throw std::runtime_error("Monkey destination is out of range");
        }
    }
    return monkeys;
}

std::size_t
day11_1(std::string dataFile) {
    auto                monkeys = day11_0(dataFile);
    std::vector<size_t> inspectionCounts(monkeys.size(), 0uz);


    for (size_t round{}; round < 20uz; ++round) {
        for (auto &&[monk, inspC] : std::views::zip(monkeys, inspectionCounts)) {
            for (auto const &item : monk.curItems) {
                auto const [newVal, targetMonk] = monk.processItemDest(item);
                monkeys.at(targetMonk).curItems.push_back(std::move(newVal));
                inspC++;
            }
            monk.curItems.clear();
        }
    }
    std::ranges::sort(inspectionCounts, std::greater{});
    return std::ranges::fold_left(std::views::take(inspectionCounts, 2), 1uz, std::multiplies{});
}

std::size_t
day11_2(std::string dataFile) {
    auto                monkeys = day11_0(dataFile);
    std::vector<size_t> inspectionCounts(monkeys.size(), 0uz);

    auto              testDivisors = std::views::transform(monkeys, [](auto const &monk) { return monk.testDivisor; });
    std::vector const divisors(std::from_range, testDivisors);

    std::vector<MonkeyN> monkeysN;
    for (size_t id{}; auto const &monk : monkeys) {
        auto vvv2 = std::views::transform(monk.curItems, [&](auto const &item) {
            return Item{
                .distToDivisors = std::vector(
                    std::from_range, std::views::transform(testDivisors, [&](auto const &td) { return item % td; }))};
        });

        monkeysN.push_back(MonkeyN{.curItems         = vvv2 | std::ranges::to<std::vector>(),
                                   .divisorID        = id,
                                   .otherOpVal       = monk.otherOpVal,
                                   .ot               = monk.ot,
                                   .testDivisor      = monk.testDivisor,
                                   .throwToOnSuccess = monk.throwToOnSuccess,
                                   .throwToOnFail    = monk.throwToOnFail});


        ++id;
    }


    for (size_t round{}; round < 10000uz; ++round) {
        for (auto &&[monk, inspC] : std::views::zip(monkeysN, inspectionCounts)) {
            for (auto const &item : monk.curItems) {
                auto const [newVal, targetMonk] = monk.processItemDest(item, divisors);
                monkeysN.at(targetMonk).curItems.push_back(std::move(newVal));
                inspC++;
            }
            monk.curItems.clear();
        }
    }
    std::ranges::sort(inspectionCounts, std::greater{});
    return std::ranges::fold_left(std::views::take(inspectionCounts, 2), 1uz, std::multiplies{});
}
} // namespace AOC2022