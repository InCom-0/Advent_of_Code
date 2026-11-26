#include <AOC_2022.h>
#include <incom_commons.hpp>
#include <iostream>
#include <limits>
#include <string>

namespace AOC2022 {


namespace {
struct InstrBase {
    std::reference_wrapper<long long> A;
    // std::reference_wrapper<long long> B;
    // std::reference_wrapper<long long> C;
};

struct noop : InstrBase {
    consteval size_t
    getCycleCount() const {
        return 1uz;
    }
};
struct addx : InstrBase {
    long long value{};

    consteval size_t
    getCycleCount() const {
        return 2uz;
    }
};

template <typename T>
consteval auto
TypeToString() {
    auto EmbeddingSignature = std::string_view{std::source_location::current().function_name()};
    auto firstPos           = EmbeddingSignature.rfind("T = ") + 4;
    return EmbeddingSignature.substr(firstPos, EmbeddingSignature.size() - firstPos - 1);
}

template <typename... instrT>
requires(std::derived_from<instrT, InstrBase> && ...)
struct ProgramQuasiAssembly_2022 {
    // std::unordered_map<char, std::reference_wrapper<long long>, incstd::hashing::XXH3Hasher> mapping;
    unsigned long long                   curInstrID            = 0;
    unsigned long long                   curInstrElapsedCycles = 0;
    unsigned long long                   totalElapsedCycles    = 0;
    std::vector<long long>               registers{};
    std::vector<std::variant<instrT...>> instrVect{};

    // Other convenience member functions
    bool
    test_isInstructionIDvalid() {
        return curInstrID < instrVect.size();
    }

    std::variant<instrT...> &
    getCurrentAndIncrement() {
        auto &res = instrVect[curInstrID];
        curInstrElapsedCycles++;
        if (curInstrElapsedCycles >= std::visit([&](auto &&a) { return a.getCycleCount(); }, instrVect[curInstrID])) {
            curInstrID++;
            curInstrElapsedCycles = 0;
        }
        totalElapsedCycles++;
        return res;
    }

    unsigned long long
    get_curInstrElapsedCycles() const {
        return curInstrElapsedCycles;
    }

    // In order to dynamically use the 'right' type for each instruction, one has to generate a map that maps the string
    // name representation (as found in the instructions) to the instantiation of std::variant<instrT...> with the
    // correct type
    static std::unordered_map<std::string, std::variant<instrT...>, incstd::hashing::XXH3Hasher>
    instrTypeMapCreator(const std::vector<std::vector<std::string>> &rawExampleInput) {

        long long const fakeReg = std::numeric_limits<long long>::min();

        std::unordered_map<std::string, std::variant<instrT...>, incstd::hashing::XXH3Hasher> instrTypeMap;
        (instrTypeMap.emplace(TypeToString<instrT>(), std::variant<instrT...>{instrT{fakeReg}}), ...);

        for (auto const &instrLine : rawExampleInput) {
            if (not instrTypeMap.contains(instrLine.front())) { assert(false); }
        }
        return instrTypeMap;
    };

    // The one and only constructor of the 'prog' type
    ProgramQuasiAssembly_2022(const std::vector<std::vector<std::string>> &rawInstrInput,
                              const std::vector<long long>                 regStartVal = {1ll})
        : curInstrID{0}, registers(regStartVal) {
        assert((void("Prog type instantiated with an empty input"), rawInstrInput.size() > 0));

        long long fakeReg = std::numeric_limits<long long>::min();

        std::unordered_map<std::string, std::variant<instrT...>, incstd::hashing::XXH3Hasher> instrTypeMap;
        (instrTypeMap.emplace(TypeToString<instrT>(), std::variant<instrT...>{instrT{fakeReg}}), ...);

        auto rrr = TypeToString<noop>();

        for (auto const &instrLine : rawInstrInput) {
            assert((void("Some instructions name in input doesn't match any type in template parameter pack"),
                    instrTypeMap.contains(instrLine.front())));
        }

        // This loop set the right reference and copies the right variant into instrVect
        for (auto &line : rawInstrInput) {
            auto overloadSet = incstd::variant_utils::Overloads{
                [&](addx &a) {
                    a.value = std::stoll(line.back());
                    a.A     = registers.front();
                },
                [&](auto &a) { a.A.get() = registers.front(); },
            };
            auto variantInMap = instrTypeMap.at(line.front());

            std::visit(overloadSet, variantInMap);
            // Push the right variant inside instrVect
            instrVect.push_back(std::move(variantInMap));
        }
    }
};
} // namespace


auto
day10_0(std::string dataFile) {
    auto w_ctre   = ctre::search<R"(\w+)">;
    auto num_ctre = ctre::search<R"(-?\d+)">;

    auto inp = incom::aoc::parseInputUsingCTRE::processFileRPT(dataFile, w_ctre, num_ctre);
    return inp;
}


std::size_t
day10_1(std::string dataFile) {

    auto input = day10_0(dataFile);
    ProgramQuasiAssembly_2022<noop, addx> pqa(input);


    size_t curInstrCycle{};
    auto   overloadSet = incstd::variant_utils::Overloads{
        [&](noop &a) {},
        [&](addx &a) {
            if (curInstrCycle == 1) { a.A.get() += a.value; }
        },
    };

    size_t accu{};
    size_t inspectOnCycle{20};

    while (pqa.test_isInstructionIDvalid()) {
        if (pqa.totalElapsedCycles + 1 == inspectOnCycle) {
            accu           += (inspectOnCycle * pqa.registers.front());
            inspectOnCycle += 40uz;
        }

        curInstrCycle = pqa.get_curInstrElapsedCycles();
        std::visit(overloadSet, pqa.getCurrentAndIncrement());
    }

    return accu;
}


std::size_t
day10_2(std::string dataFile) {

    auto input = day10_0(dataFile);

    ProgramQuasiAssembly_2022<noop, addx> pqa(input);

    long long vPos{};

    size_t curInstrCycle{};
    auto   overloadSet = incstd::variant_utils::Overloads{
        [&](noop &a) {},
        [&](addx &a) {
            if (curInstrCycle == 1) { a.A.get() += a.value; }
        },
    };

    size_t accu{};
    size_t inspectOnCycle{20};

    while (pqa.test_isInstructionIDvalid()) {
        if (std::abs(vPos - pqa.registers.front()) <= 1) { std::cout << '#'; }
        else { std::cout << '.'; }

        curInstrCycle = pqa.get_curInstrElapsedCycles();
        std::visit(overloadSet, pqa.getCurrentAndIncrement());
        vPos++;
        if (vPos >= 40) {
            std::cout << '\n';
            vPos = 0ll;
        }
    }

    return accu;
}
} // namespace AOC2022