#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

struct Append    { std::int64_t d_num; };
struct Multiply  { std::int64_t d_mult; };
struct Divide    { std::int64_t d_div; };
struct Replace   { std::int64_t d_src, d_dst; };
struct Octal     {};
struct Backspace {};
using Operation = std::variant<Append, Multiply, Divide, Replace, Octal, Backspace>;

auto getInput(std::istream& stream)
{
  std::vector<Operation> input;
  std::string line;
  auto& s = std::getline(stream, line);
  assert(s);
  const auto parseNum = [](std::string_view s) -> std::optional<std::int64_t> {
    std::int64_t num = 0;
    const auto begin = s.data(), end = begin + s.size();
    const auto [ptr, err] = std::from_chars(begin, end, num);
    if ((ptr != end) || (err != std::errc()))
      return std::nullopt;
    return num;
  };
  const auto parseApp = [&](std::string_view b) -> std::optional<Append> {
    const auto num = parseNum(b);
    if (!num)
      return std::nullopt;
    return Append{.d_num=*num};
  };
  const auto parseMult = [&](std::string_view b) -> std::optional<Multiply> {
    if (b.empty() || (b[0] != '*'))
      return std::nullopt;
    const auto mult = parseNum(b.substr(1));
    assert(mult);
    return Multiply{.d_mult=*mult};
  };
  const auto parseDiv = [&](std::string_view b) -> std::optional<Divide> {
    if (b.empty() || (b[0] != '/'))
      return std::nullopt;
    const auto div = parseNum(b.substr(1));
    assert(div);
    return Divide{.d_div=*div};
  };
  const auto parseRep = [&](std::string_view b) -> std::optional<Replace> {
    const auto mid = b.find("->");
    if (mid == std::string_view::npos)
      return std::nullopt;
    const auto src = parseNum(b.substr(0, mid)), dst = parseNum(b.substr(mid+2));
    assert(src);
    assert((*src >= 0) && (*src <= 9));
    assert(dst);
    assert((*dst >= 0) && (*dst <= 9));
    return Replace{.d_src=*src, .d_dst=*dst};
  };
  const auto parseOct = [](std::string_view b) -> std::optional<Octal> {
    if (b != "oct")
      return std::nullopt;
    return Octal{};
  };
  const auto parseBksp = [](std::string_view b) -> std::optional<Backspace> {
    if (b != "bksp")
      return std::nullopt;
    return Backspace{};
  };


  for (std::size_t p = 0; ; ) {
    p = line.find('[', p);
    if (p == std::string::npos)
      break;
    const auto end = line.find(']', p+1);
    assert(end != std::string::npos);
    const std::string button = line.substr(p+1, end-p-1);
    if (const auto app = parseApp(button))
      input.push_back(*app);
    else if (const auto mult = parseMult(button))
      input.push_back(*mult);
    else if (const auto div = parseDiv(button))
      input.push_back(*div);
    else if (const auto rep = parseRep(button))
      input.push_back(*rep);
    else if (const auto oct = parseOct(button))
      input.push_back(*oct);
    else if (const auto bksp = parseBksp(button))
      input.push_back(*bksp);
    else
      assert(!"invalid input");
    p = end+1;
  }
  return input;
}

auto getInput()
{
  std::ifstream stream("day_05-rythmic_factory-input.txt");
  return getInput(stream);
}

auto getInput(std::string_view input)
{
    std::istringstream stream{std::string(input)};
    return getInput(stream);
}

// helper type for the visitor #4
template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };
// explicit deduction guide (not needed as of C++20)
template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

std::int64_t eval(std::int64_t num, const Operation& op)
{
  return std::visit(
      overloaded{[num](Append op) { return 10 * num + op.d_num; },
                 [num](Multiply op) { return num * op.d_mult; },
                 [num](Divide op) { return num / op.d_div; },
                 [num](Replace op) {
                   std::string s(std::to_string(num));
                   std::ranges::replace(s, '0' + op.d_src, '0' + op.d_dst);
                   return std::stol(s);
                 },
                 [num](Octal) { return std::stol(std::format("{:o}", num)); },
                 [num](Backspace) { return num / 10; }},
      op);
}

std::int64_t solve(std::span<const Operation> input)
{
  std::unordered_set<std::int64_t> nums;
  std::bitset<10000> visited;
  const auto dfs = [&](this auto&& dfs, std::int64_t num) -> void {
    if ((num >= visited.size()) || visited.test(num))
      return;
    visited.set(num);
    for (const auto& op : input)
      dfs(eval(num, op));
  };
  dfs(0);
  std::int64_t total = 0;
  for (std::int64_t num = 1; num < visited.size(); ++num)
    if (visited.test(num))
      total += num;
  return total;
}

void checkOps(int lineNumber, std::int64_t expected, std::span<const Operation> ops)
{
  std::int64_t actual = 0;
  for (const auto& op : ops)
    actual = eval(actual, op);
  if (actual != expected)
    std::print(stderr, "failure({}):\n> expected: {}\n> actual:   {}\n",
               lineNumber, expected, actual);
}

void checkOps(int lineNumber, std::int64_t expected, std::string_view ops)
{
  checkOps(lineNumber, expected, getInput(ops));
}

void check(int lineNumber, std::int64_t expected, std::string_view source)
{
  if (const auto actual = solve(getInput(source)); actual != expected)
    std::print(stderr, "failure({}):\n> expected: {}\n> actual:   {}\n",
               lineNumber, expected, actual);
}

void runTests()
{
  checkOps(__LINE__, 1,   "[9][oct][bksp]");
  checkOps(__LINE__, 2,   "[9][/2][/2]");
  checkOps(__LINE__, 4,   "[9][/2]");
  checkOps(__LINE__, 5,   "[9][oct][/2]");
  checkOps(__LINE__, 8,   "[9][*9][bksp]");
  checkOps(__LINE__, 9,   "[9]");
  checkOps(__LINE__, 11,  "[9][oct]");
  checkOps(__LINE__, 13,  "[9][oct][oct]");
  checkOps(__LINE__, 36,  "[9][/2][*9]");
  checkOps(__LINE__, 40,  "[9][*9][/2]");
  checkOps(__LINE__, 49,  "[9][9][/2]");
  checkOps(__LINE__, 81,  "[9][*9]");
  checkOps(__LINE__, 89,  "[9][*9][1->9]");
  checkOps(__LINE__, 99,  "[9][9]");
  checkOps(__LINE__, 119, "[9][oct][9]");
  checkOps(__LINE__, 121, "[9][*9][oct]");
  checkOps(__LINE__, 143, "[9][9][oct]");
  checkOps(__LINE__, 729, "[9][*9][*9]");
  checkOps(__LINE__, 819, "[9][*9][9]");
  checkOps(__LINE__, 891, "[9][9][*9]");
  checkOps(__LINE__, 999, "[9][9][9]");
  check(__LINE__, 35332647, "[9] [*9] [/2] [1->9] [oct] [bksp]\n");
}

int main()
{
    runTests();

    std::println("{}", solve(getInput()));
    return 0;
}
