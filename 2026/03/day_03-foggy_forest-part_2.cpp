#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <ranges>
#include <span>
#include <sstream>
#include <string_view>
#include <utility>
#include <vector>

auto getInput(std::istream& stream)
{
  std::vector<std::string> input;
  for (std::string line; std::getline(stream, line);)
    input.push_back(std::move(line));
  assert(input.end() ==
         std::ranges::adjacent_find(input, std::not_equal_to{}, &std::string::size));
  return input;
}

auto getInput()
{
  std::ifstream stream("day_03-foggy_forest-input.txt");
    return getInput(stream);
}

auto getInput(std::string_view input)
{
    std::istringstream stream{std::string(input)};
    return getInput(stream);
}

std::int64_t solve(std::span<const std::string> input)
{
  std::vector<std::array<std::int64_t, 2>> points;
  for (const auto& [i, line] : std::views::enumerate(input))
    for (const auto& [j, c] : std::views::enumerate(line))
      if (c == '#')
        points.push_back({i, j});
  const auto distSq = [&](std::int64_t i, std::int64_t j) {
    const auto [x1, y1] = points[i];
    const auto [x2, y2] = points[j];
    const auto dx = std::abs(x1-x2), dy = std::abs(y1-y2);
    return dx*dx + dy*dy;
  };
  const auto mid = [&](std::int64_t i, std::int64_t j) {
    const auto [x1, y1] = points[i];
    const auto [x2, y2] = points[j];
    const auto [xMin, xMax] = std::minmax(x1, x2);
    const auto [yMin, yMax] = std::minmax(y1, y2);
    return std::array{ 2*xMin + (xMax-xMin), 2*yMin + (yMax-yMin) };
  };
  std::unordered_map<std::int64_t,
    std::unordered_map<std::int64_t,
      std::unordered_map<std::int64_t,
        std::vector<std::array<std::size_t, 2>>>>> groups;
  for (std::size_t i = 0; i < points.size(); ++i) {
    for (std::size_t j = i+1; j < points.size(); ++j) {
      const auto [xMid, yMid] = mid(i, j);
      groups[distSq(i, j)][xMid][yMid].push_back({i, j});
    }
  }
  std::int64_t total = 0;
  for (const auto& [_dSq, g1] : groups) {
    for (const auto& [_xMid, g2] : g1) {
      for (const auto& [_yMid, group] : g2) {
        for (std::size_t i = 0; i < group.size(); ++i) {
          for (std::size_t j = i+1; j < group.size(); ++j) {
            const auto [p1,  p2] = group[i];
            const auto [p3, _p4] = group[j];
            total += (distSq(p1, p3) == distSq(p3, p2));
          }
        }
      }
    }
  }
  return total;
}

void check(int                     lineNumber,
           std::int64_t            expected,
           const std::string_view& source)
{
  if (const auto actual = solve(getInput(source)); actual != expected)
    std::print(stderr, "failure({}):\n> expected: {}\n> actual:   {}\n",
               lineNumber, expected, actual);
}

void runTests()
{
  check(__LINE__, 1,
    "#...#\n"
    ".....\n"
    ".....\n"
    ".....\n"
    "#...#\n");
  check(__LINE__, 1,
    ".#...\n"
    "....#\n"
    ".....\n"
    "#....\n"
    "...#.\n");

    // .....
    // #..#.
    // .....
    // .....
    // #..#.
  check(__LINE__, 1,
    "..#..\n"
    ".....\n"
    "#...#\n"
    ".....\n"
    "..#..\n");
  check(__LINE__, 1,
    "....#..\n"
    ".......\n"
    "#......\n"
    ".......\n"
    "......#\n"
    ".......\n"
    "..#....\n");

  check(__LINE__, 6,
    "#..#..#\n"
    ".......\n"
    ".......\n"
    "#..#..#\n"
    ".......\n"
    ".......\n"
    "#..#..#\n");
  check(__LINE__, 6,
    "..#....\n"
    "....#..\n"
    ".#....#\n"
    "...#...\n"
    "#....#.\n"
    "..#....\n"
    "....#..\n");

  check(__LINE__, 5,
    "#.###\n"
    ".##.#\n"
    "##.##\n"
    ".#.#.\n"
    ".##.#\n");

  check(__LINE__, 196,
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n"
    "#######\n");
}

int main()
{
    runTests();

    std::println("{}", solve(getInput()));
    return 0;
}
