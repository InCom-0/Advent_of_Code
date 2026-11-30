#include <AOC_2022.h>
#include <incom_commons.hpp>
#include <incstd/solvers/pathfinders.hpp>
#include <limits>

namespace AOC2022 {

namespace {
namespace pf  = incom::standard::solvers::pathfinders;
namespace dir = incom::standard::solvers::directions;

class HeightJumper {
public:
    HeightJumper(pf::Grid grid, std::vector<std::string> heights)
        : grid_(std::move(grid)), heights_(std::move(heights)) {}

    pf::Grid const &
    grid() const noexcept {
        return grid_;
    }

    std::uint8_t
    explore_mask(pf::Cell, dir::Dir) const noexcept {
        return 0x55; // All four orthogonal directions, regardless of arrival direction.
    }

    std::uint32_t
    jump(pf::Cell from, dir::Dir d, pf::jps::Goal const &) const noexcept {
        if (dir::is_diagonal(d)) { return 0; }

        auto to = pf::advanced(from, d);
        if (! grid_.walk(to)) { return 0; }

        auto a = pf::Grid::to_pos(from);
        auto b = pf::Grid::to_pos(to);
        return height(b) <= height(a) + 1 ? 1u : 0u;
    }

private:
    int
    height(pf::Pos_t p) const noexcept {
        char c = heights_[p[0]][p[1]];
        if (c == 'S') { c = 'a'; }
        if (c == 'E') { c = 'z'; }
        return c;
    }

    pf::Grid                 grid_;
    std::vector<std::string> heights_;
};
} // namespace


auto
day12_0(std::string dataFile) {
    auto any_ctre = ctre::search<R"(.+)">;

    auto inp = incom::aoc::parseInputUsingCTRE::processFile(dataFile, any_ctre).front();
    return inp;
}

std::size_t
day12_1(std::string dataFile) {
    pf::Pos_t start{};
    pf::Pos_t goal{};

    auto heights = day12_0(dataFile);
    for (size_t r{}; auto &line : heights) {
        for (size_t c{}; auto &oneC : line) {
            if (oneC == 'S') {
                start = pf::Pos_t{r, c};
                oneC  = 'a';
            }
            else if (oneC == 'E') {
                goal = pf::Pos_t{r, c};
                oneC = 'z';
            }
            c++;
        }
        r++;
    }

    auto grid =
        pf::Grid::create(pf::Pos_t{heights.size(), heights.front().size()}, [](pf::Pos_t const &) { return true; });

    if (! grid) { throw std::runtime_error("Invalid grid dimensions"); }

    pf::JumpPointSearch<HeightJumper> search(std::move(*grid), heights);
    auto                              path = search.find_path(start, goal);
    if (! path) { throw std::runtime_error("No path found"); }

    return path->length();
}

std::size_t
day12_2(std::string dataFile) {
    std::vector<pf::Pos_t> starts{};
    pf::Pos_t              goal{};

    auto heights = day12_0(dataFile);
    for (size_t r{}; auto &line : heights) {
        for (size_t c{}; auto &oneC : line) {
            if (oneC == 'a') { starts.push_back({r, c}); }
            else if (oneC == 'S') {
                starts.push_back({r, c});
                oneC = 'a';
            }
            else if (oneC == 'E') {
                goal = pf::Pos_t{r, c};
                oneC = 'z';
            }
            c++;
        }
        r++;
    }

    auto grid =
        pf::Grid::create(pf::Pos_t{heights.size(), heights.front().size()}, [](pf::Pos_t const &) { return true; });

    if (! grid) { throw std::runtime_error("Invalid grid dimensions"); }

    pf::JumpPointSearch<HeightJumper> search(std::move(*grid), heights);

    size_t bestPath = std::numeric_limits<size_t>::max();
    for (auto const &oneStart : starts) {
        auto path = search.find_path(oneStart, goal);
        if (path) { bestPath = std::min(bestPath, static_cast<size_t>(path->length())); }
        else {} // There is no path, which is fine
    }

    return bestPath;
}
} // namespace AOC2022