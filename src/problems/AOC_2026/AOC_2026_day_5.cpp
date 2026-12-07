#include <AOC_2026.h>
#include <algorithm>
#include <ankerl/unordered_dense.h>
#include <charconv>
#include <incom_commons.hpp>
#include <incstd/core/hashing.hpp>
#include <incstd/core/variant_utils.hpp>
#include <limits>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <variant>

namespace AOC2026 {

namespace {

struct InstrBase {
    long long a{};
};
struct A : InstrBase {};
struct StarA : InstrBase {};
struct DivA : InstrBase {};
struct AtoB : InstrBase {
    long long b{};
};
struct OCT : InstrBase {};
struct BKSP : InstrBase {};

using InstrVariant = std::variant<A, StarA, DivA, AtoB, OCT, BKSP>;

std::string
toOctal(long long value) {
    char buffer[std::numeric_limits<unsigned long long>::digits + 2];
    auto [end, error] = std::to_chars(buffer, buffer + sizeof(buffer), value, 8);

    if (error != std::errc{}) { throw std::system_error(std::make_error_code(error)); }
    return std::string(buffer, end);
}

} // namespace

auto
day5_0(std::string dataFile) {
    auto oneField = ctre::search<R"(\[[^\]]*\])">;
    auto input    = incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, oneField).front();

    auto noBrack = std::views::transform(
        input, [](auto const &str) { return std::views::drop(str, 1) | std::views::take(str.size() - 2); });

    auto createVariant = [](std::string_view sv) -> InstrVariant {
        if (sv.size() == 1) { return A{std::stoi(std::string(sv))}; }
        else {
            if (sv.at(1) == '-' && sv.at(2) == '>') {
                return AtoB{std::stoi(std::string(sv.begin(), sv.begin() + 1)),
                            std::stoi(std::string(sv.end() - 1, sv.end()))};
            }
            else {
                switch (sv.at(0)) {
                    case '*': return StarA{std::stoi(std::string(sv.begin() + 1, sv.end()))}; break;
                    case '/': return DivA{std::stoi(std::string(sv.begin() + 1, sv.end()))}; break;
                    case 'o': return OCT{std::numeric_limits<long long>::min()}; break;
                    case 'b': return BKSP{std::numeric_limits<long long>::min()}; break;
                    default:  assert(false);
                }
            }
        }
        assert(false);
        std::unreachable();
    };


    std::vector<InstrVariant> res(std::from_range, std::views::transform(noBrack, [&](auto const &str) {
                                      return createVariant(std::string_view(str.begin(), str.end()));
                                  }));


    return res;
}

std::size_t
day5_1(std::string dataFile) {

    auto inp = day5_0(dataFile);


    auto exeInstr = [](long long &curVal, InstrVariant const &vari) {
        auto visi = incstd::variant_utils::Overloads{
            [&](A const &instr) {
                curVal *= 10ll;
                curVal += instr.a;
            },
            [&](StarA const &instr) { curVal *= instr.a; },
            [&](DivA const &instr) { curVal /= instr.a; },
            [&](AtoB const &instr) {
                char const source = instr.a + '0';
                char const target = instr.b + '0';
                auto       cv     = std::to_string(curVal);
                for (auto &oneC : cv) {
                    if (oneC == source) { oneC = target; }
                }

                curVal = std::stoll(cv);
            },
            [&](OCT const &instr) { curVal = std::stoll(toOctal(curVal)); },
            [&](BKSP const &instr) { curVal /= 10ll; },
        };

        std::visit(visi, vari);
    };


    auto resVec = std::views::cartesian_product(inp, inp, inp) | std::views::transform([&](auto const &tpl) {
                      long long val                      = 0;
                      auto const &[first, second, third] = tpl;
                      exeInstr(val, first);
                      exeInstr(val, second);
                      exeInstr(val, third);
                      return val;
                  }) |
                  std::ranges::to<std::vector>();

    {
        std::ranges::sort(resVec, std::less{});
        auto [beg, end] = std::ranges::unique(resVec);
        resVec.erase(beg, end);
    }

    return std::ranges::fold_left(resVec, 0uz, std::plus{});
}

std::size_t
day5_2(std::string dataFile) {

    auto inp = day5_0(dataFile);

    auto exeInstr = [](long long &curVal, InstrVariant const &vari) {
        auto visi = incstd::variant_utils::Overloads{
            [&](A const &instr) {
                curVal *= 10ll;
                curVal += instr.a;
            },
            [&](StarA const &instr) { curVal *= instr.a; },
            [&](DivA const &instr) { curVal /= instr.a; },
            [&](AtoB const &instr) {
                char const source = instr.a + '0';
                char const target = instr.b + '0';
                auto       cv     = std::to_string(curVal);
                for (auto &oneC : cv) {
                    if (oneC == source) { oneC = target; }
                }

                curVal = std::stoll(cv);
            },
            [&](OCT const &instr) { curVal = std::stoll(toOctal(curVal)); },
            [&](BKSP const &instr) { curVal /= 10ll; },
        };

        std::visit(visi, vari);
    };


    ankerl::unordered_dense::set<long long, incstd::hashing::XXH3Hasher> seenSet{0ll};

    auto recu = [&](this auto const &self, long long const &valOnEntry) -> void {
        for (auto const &oneVari : inp) {
            long long changedVal = valOnEntry;
            exeInstr(changedVal, oneVari);

            if (changedVal < 10000) {
                if (auto const [_, inserted] = seenSet.insert(changedVal); inserted == true) { self(changedVal); }
            }
        }
    };
    recu(0ll);

    return std::ranges::fold_left(seenSet, 0uz, std::plus{});
}

} // namespace AOC2026