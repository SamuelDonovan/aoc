#include <string>
#include <print>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <functional>
#include <ranges>

auto read_file_lines(const std::string& filename) -> std::vector<std::vector<char>>
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    std::vector<std::vector<char>> lines;
    std::string line;

    while (std::getline(file, line)) {
        lines.emplace_back(line.begin(), line.end());
    }

    return lines;
}

auto print_lines(const std::vector<std::vector<char>>& lines) -> void
{
    for (const auto& line : lines) {
        for (const char c : line) {
            std::print("{}", c);
        }
        std::print("\n");
    }
}

auto corners_are_hash(const std::vector<std::vector<char>>& grid) -> bool
{
    if (grid.empty() || grid.front().empty() || grid.back().empty()) {
        return false;
    }

    const auto& top = grid.front();
    const auto& bottom = grid.back();

    return top.front() == '#' && top.back() == '#'
        && bottom.front() == '#' && bottom.back() == '#';
}

auto sub_grid(const std::vector<std::vector<char>>& grid,
              std::size_t row, std::size_t col, std::size_t size) -> std::vector<std::vector<char>>
{
    std::vector<std::vector<char>> window;
    window.reserve(size);

    for (std::size_t r = row; r < row + size; ++r) {
        const auto start = grid[r].begin() + static_cast<std::ptrdiff_t>(col);
        window.emplace_back(start, start + static_cast<std::ptrdiff_t>(size));
    }

    return window;
}

// Slides every square window from 2x2 up to the largest that fits over the
// grid, and counts the windows whose four corners are all '#'.
auto count_hash_corner_windows(const std::vector<std::vector<char>>& grid) -> std::size_t
{
    if (grid.empty()) {
        return 0;
    }

    const std::size_t rows = grid.size();
    const std::size_t cols = std::ranges::min(grid, {}, &std::vector<char>::size).size();
    const std::size_t max_size = std::min(rows, cols);

    std::size_t count = 0;

    for (std::size_t size = 2; size <= max_size; ++size) {
        for (std::size_t row = 0; row + size <= rows; ++row) {
            for (std::size_t col = 0; col + size <= cols; ++col) {
                if (corners_are_hash(sub_grid(grid, row, col, size))) {
                    ++count;
                }
            }
        }
    }

    return count;
}

// Rotates every concentric ring of the grid one step clockwise, e.g.
//   1 2 3      4 1 2
//   4 5 6  ->  7 5 3
//   7 8 9      8 9 6
// Rings that are only one row or one column thick (such as a lone centre
// cell) are left as they are. Assumes all rows have the same length.
auto rotate_rings_clockwise(const std::vector<std::vector<char>>& grid) -> std::vector<std::vector<char>>
{
    auto rotated = grid;
    if (grid.empty() || grid.front().empty()) {
        return rotated;
    }

    std::size_t top = 0;
    std::size_t left = 0;
    std::size_t bottom = grid.size() - 1;
    std::size_t right = grid.front().size() - 1;

    while (top < bottom && left < right) {
        // Ring positions in clockwise order, starting at the top-left corner.
        std::vector<std::pair<std::size_t, std::size_t>> ring;
        for (std::size_t c = left; c < right; ++c)  ring.emplace_back(top, c);
        for (std::size_t r = top; r < bottom; ++r)  ring.emplace_back(r, right);
        for (std::size_t c = right; c > left; --c)  ring.emplace_back(bottom, c);
        for (std::size_t r = bottom; r > top; --r)  ring.emplace_back(r, left);

        // Each cell takes the value of the cell before it in clockwise order.
        for (std::size_t i = 0; i < ring.size(); ++i) {
            const auto [dst_r, dst_c] = ring[i];
            const auto [src_r, src_c] = ring[(i + ring.size() - 1) % ring.size()];
            rotated[dst_r][dst_c] = grid[src_r][src_c];
        }

        ++top;
        ++left;
        --bottom;
        --right;
    }

    return rotated;
}

// Repeatedly rotates the grid's rings clockwise until it returns to its
// starting layout, summing the hash-corner window count of every distinct
// layout seen along the way (including the starting one).
auto count_hash_corner_windows_over_rotations(const std::vector<std::vector<char>>& grid) -> std::size_t
{
    std::size_t total = 0;
    auto current = grid;

    do {
        total += count_hash_corner_windows(current);
        current = rotate_rings_clockwise(current);
    } while (current != grid);

    return total;
}

auto part1() -> std::size_t
{
    auto grid = read_file_lines("input.txt");
    return count_hash_corner_windows(grid);
}

auto part2() -> std::size_t
{
    auto grid = read_file_lines("input.txt");
    return count_hash_corner_windows_over_rotations(grid);
}

int main()
{
    std::println("Part 1 is {}", part1());
    std::println("Part 2 is {}", part2());
    return 0;
}
