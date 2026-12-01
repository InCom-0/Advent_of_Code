#include <filesystem>
#include <iostream>

#include <AOC_2015.h>
#include <AOC_2016.h>
#include <AOC_2017.h>
#include <AOC_2018.h>
#include <AOC_2019.h>
#include <AOC_2022.h>
#include <AOC_2023.h>
#include <AOC_2024.h>
#include <AOC_2025.h>
#include <AOC_2026.h>
#include <incom_commons.hpp>


/*
Compile and run 'AOC_Tests_ALL' (Google tests) target to execute solutions with the right input data, verify
functionality etc.

Note that this main is used while developing the solutions.
*/

int
main() {

    // auto pth_1    = std::filesystem::path(DATAFOLDER_2019) / "2019_25_1.txt";
    // auto pth_2024 = std::filesystem::path(DATAFOLDER_2024) / "2024_25_1.txt";
    // auto pth_2022 = std::filesystem::path(DATAFOLDER_2022) / "2026_13_1.txt";
    auto pth_2026 = std::filesystem::path(DATAFOLDER_2026) / "2026_1_1.txt";

    std::cout << AOC2026::day1_2(pth_2026.generic_string()) << '\n';

    return 1;
}
