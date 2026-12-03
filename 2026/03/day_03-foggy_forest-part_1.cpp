#include <algorithm>
#include <cassert>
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
  std::int64_t total = 0;
  for (auto len = std::min(input.size(), input.empty() ? 0 : input[0].size());
       len > 0; --len)
    for (auto i = len; i < input.size(); ++i)
      for (auto j = len; j < input[i].size(); ++j)
        if ((input[i    ][j] == '#') && (input[i    ][j-len] == '#') &&
            (input[i-len][j] == '#') && (input[i-len][j-len] == '#'))
          ++total;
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
    ".#..#\n"
    ".....\n"
    ".....\n"
    ".#..#\n"
    ".....\n");
  check(__LINE__, 1,
    ".....\n"
    ".....\n"
    ".##..\n"
    ".##..\n"
    ".....\n");
  check(__LINE__, 1,
    "#.###\n"
    ".##.#\n"
    "##.##\n"
    ".#.#.\n"
    ".##.#\n");

  check(__LINE__, 2,
    "#..#\n"
    ".##.\n"
    ".##.\n"
    "#..#\n");
  check(__LINE__, 2,
    "#...#\n"
    ".....\n"
    "..#.#\n"
    ".....\n"
    "#.#.#\n");
  check(__LINE__, 2,
    "#...#..\n"
    ".......\n"
    "..#...#\n"
    ".......\n"
    "#...#..\n"
    ".......\n"
    "..#...#\n");
  check(__LINE__, 2,
    ".##..\n"
    ".##.#\n"
    ".....\n"
    "#.##.\n"
    "..##.\n");

  check(__LINE__, 5,
    "#.#.#\n"
    ".....\n"
    "#.#.#\n"
    ".....\n"
    "#.#.#\n");

  check(__LINE__, 30,
    "#####\n"
    "#####\n"
    "#####\n"
    "#####\n"
    "#####\n");
}

int main()
{
    runTests();

    std::println("{}", solve(getInput()));
    return 0;
}
