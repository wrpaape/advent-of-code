#include <algorithm>
#include <cassert>
#include <charconv>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <print>
#include <span>
#include <sstream>
#include <string_view>
#include <unordered_map>
#include <vector>

auto getInput(std::istream& stream)
{
    std::vector<std::int64_t> input;
    for (std::string line; std::getline(stream, line); ) {
        const auto [_ptr, err] = std::from_chars(line.data(),
                                                 line.data()+line.size(),
                                                 input.emplace_back());
        assert(err == std::errc());
    }
    return input;
}

auto getInput()
{
    std::ifstream stream("day_01-dusty_shed-input.txt");
    return getInput(stream);
}

auto getInput(const std::string_view& input)
{
    std::istringstream stream{std::string(input)};
    return getInput(stream);
}

std::int64_t solve(std::span<const std::int64_t> input)
{
  std::unordered_map<std::int64_t, std::int64_t> cnt;
  for (const std::int64_t id : input)
    ++cnt[id];
  using Pair = std::pair<std::int64_t, std::int64_t>;
  std::vector<Pair> cnts(cnt.begin(), cnt.end());
  const auto third = cnts.begin() + 2;
  std::ranges::nth_element(cnts, third, std::greater{}, &Pair::second);
  return cnts[0].first * cnts[1].first * cnts[2].first;
}

void check(int                     lineNumber,
           std::int64_t            expectedProduct,
           const std::string_view& source)
{
    if (const auto product = solve(getInput(source));
        product != expectedProduct) {
        std::print(stderr, "failure({}):\n> expected: {}\n> actual:   {}\n",
                   lineNumber, expectedProduct, product);
    }
}

void runTests()
{
    check(
        __LINE__,
        186276,
        "57\n"
        "57\n"
        "55\n"
        "57\n"
        "76\n"
        "78\n"
        "57\n"
        "45\n"
        "43\n"
        "78\n"
        "43\n"
        "76\n"
        "43\n"
        "78\n"
        "57\n"
        "45\n"
        "57\n"
        "76\n"
        "43\n"
        "43\n"
        "76\n"
    );
}

int main()
{
    runTests();

    std::println("{}", solve(getInput()));
    return 0;
}
