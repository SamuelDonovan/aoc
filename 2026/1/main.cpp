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

auto read_file_lines(const std::string& filename) -> std::vector<std::string>
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    std::vector<std::string> lines;
    std::string line;

    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    return lines;
}

auto to_ints(const std::vector<std::string>& lines) -> std::vector<int>
{
    return lines
         | std::views::transform([](const std::string& line) { return std::stoi(line); })
         | std::ranges::to<std::vector>();
}

auto sort_by_frequency(std::vector<int> numbers) -> std::vector<int>
{
    std::unordered_map<int, int> counts;
    for (auto n : numbers) {
        counts[n]++;
    }

    std::ranges::sort(numbers, [&counts](int a, int b) {
        if (counts[a] != counts[b])
            return counts[a] > counts[b];
        return a < b;
    });

    return numbers;
}

auto remove_duplicates(const std::vector<int>& numbers) -> std::vector<int>
{
    std::unordered_set<int> seen;
    std::vector<int> unique;

    for (auto n : numbers) {
        if (seen.insert(n).second) {
            unique.push_back(n);
        }
    }

    return unique;
}

auto reversed(const std::vector<int>& numbers) -> std::vector<int>
{
    return numbers | std::views::reverse | std::ranges::to<std::vector>();
}

auto first_n(const std::vector<int>& numbers, std::size_t n) -> std::vector<int>
{
    return numbers | std::views::take(n) | std::ranges::to<std::vector>();
}

auto product(const std::vector<int>& numbers) -> long long
{
    return std::ranges::fold_left(numbers, 1LL, std::multiplies{});
}

auto part1() -> long long
{
    const auto numbers = to_ints(read_file_lines("input.txt"));
    const auto sorted  = sort_by_frequency(numbers);
    const auto unique  = remove_duplicates(sorted);
    return product(first_n(unique, 3));
}

auto part2() -> long long
{
    const auto numbers = to_ints(read_file_lines("input.txt"));
    const auto sorted  = sort_by_frequency(numbers);
    const auto unique  = remove_duplicates(sorted);
    return product(first_n(reversed(unique), 3));
}

int main()
{
    std::println("Part 1 is {}", part1());
    std::println("Part 2 is {}", part2());
    return 0;
}
