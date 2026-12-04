#include <algorithm>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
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
  return input;
}

auto getInput()
{
  std::ifstream stream("day_04-perilous_pier-input.txt");
    return getInput(stream);
}

auto getInput(std::string_view input)
{
    std::istringstream stream{std::string(input)};
    return getInput(stream);
}

std::int64_t minInstructions(std::string_view barcode)
{
  const auto canCreate = [&](std::size_t numI) {
    std::string pattern(barcode.substr(0, numI));
    for (const auto window : barcode | std::views::chunk(numI)) {
      for (auto [p, w] : std::views::zip(pattern, window)) if (w != '?') {
          if (p == '?')
            p = w;
          else if (p != w)
            return false;
      }
    }
    return true;
  };
  for (std::size_t len = 1; len < barcode.size(); ++len)
      if (canCreate(len))
        return len;
  return barcode.size();
}

std::int64_t solve(std::span<const std::string> input)
{
  return std::transform_reduce(input.begin(), input.end(), 0LL, std::plus{},
                               &minInstructions);
}

void check(int lineNumber, std::int64_t expected, std::string_view source)
{
  if (const auto actual = solve(getInput(source)); actual != expected)
    std::print(stderr, "failure({}):\n> expected: {}\n> actual:   {}\n",
               lineNumber, expected, actual);
}

void checkBarcode(int lineNumber, std::int64_t expected, std::string_view code)
{
  if (const auto actual = minInstructions(code); actual != expected)
    std::print(stderr, "failure({}):\n> expected: {}\n> actual:   {}\n",
               lineNumber, expected, actual);
}

void runTests()
{
  checkBarcode(__LINE__, 3, "rgbrgbrgbr");
  checkBarcode(__LINE__, 2, "?rv");
  checkBarcode(__LINE__, 5, "o??v???y");
  checkBarcode(__LINE__, 4, "??bg?v??");
  checkBarcode(__LINE__, 1, "??b?????");
  checkBarcode(__LINE__, 1, "???");
  check(__LINE__, 16,
    "rgbrgbrgbr\n"
    "?rv\n"
    "o??v???y\n"
    "??bg?v??\n"
    "??b?????\n"
    "???\n");
}

int main()
{
    runTests();

    std::println("{}", solve(getInput()));
    return 0;
}
