#include <algorithm>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <span>
#include <sstream>
#include <string_view>
#include <vector>

auto getInput(std::istream& stream)
{
    std::string line;
    if (!std::getline(stream, line))
        assert(!"std::getline() failed");
    std::vector<std::int64_t> input(line.size());
    std::ranges::transform(line, input.begin(), [](char c) {
      constexpr std::string_view table = "roygbv";
      const auto i = table.find(c);
      assert(i != std::string_view::npos);
      return i;
    });
    return input;
}

auto getInput()
{
    std::ifstream stream("day_02-fulminating_farmland-input.txt");
    return getInput(stream);
}

auto getInput(std::string_view input)
{
    std::istringstream stream{std::string(input)};
    return getInput(stream);
}

std::int64_t solve(std::span<const std::int64_t> input)
{
  std::vector<std::uint64_t> sorted(input.begin(), input.end());
  std::ranges::sort(sorted, std::greater{}, [](std::uint64_t u) { return u-1; } );
  std::int64_t total = 0, u = 0;
  for (const std::int64_t v : sorted)
    total += (v > u) ? (v-u) : (6-u+v), u = v;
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
    check(__LINE__, 32, "rybryb\n");
    check(__LINE__, 33, "vrvbvg\n");
    check(__LINE__, 55, "groovyyoyo\n");
    check(__LINE__, 103, "roygbvroygbvroygbv\n");
}

int main()
{
    runTests();

    std::println("{}", solve(getInput()));
    return 0;
}
