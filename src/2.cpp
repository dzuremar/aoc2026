#include <algorithm>
#include <fstream>
#include <print>

auto ctoi(char c) -> int { return static_cast<int>(c - 'a'); }

void solve() {
  std::array<std::array<int, 26>, 26> jumps;
  jumps[ctoi('r')][ctoi('r')] = 6;
  jumps[ctoi('r')][ctoi('o')] = 1;
  jumps[ctoi('r')][ctoi('y')] = 2;
  jumps[ctoi('r')][ctoi('g')] = 3;
  jumps[ctoi('r')][ctoi('b')] = 4;
  jumps[ctoi('r')][ctoi('v')] = 5;

  jumps[ctoi('o')][ctoi('r')] = 5;
  jumps[ctoi('o')][ctoi('o')] = 6;
  jumps[ctoi('o')][ctoi('y')] = 1;
  jumps[ctoi('o')][ctoi('g')] = 2;
  jumps[ctoi('o')][ctoi('b')] = 3;
  jumps[ctoi('o')][ctoi('v')] = 4;

  jumps[ctoi('y')][ctoi('r')] = 4;
  jumps[ctoi('y')][ctoi('o')] = 5;
  jumps[ctoi('y')][ctoi('y')] = 6;
  jumps[ctoi('y')][ctoi('g')] = 1;
  jumps[ctoi('y')][ctoi('b')] = 2;
  jumps[ctoi('y')][ctoi('v')] = 3;

  jumps[ctoi('g')][ctoi('r')] = 3;
  jumps[ctoi('g')][ctoi('o')] = 4;
  jumps[ctoi('g')][ctoi('y')] = 5;
  jumps[ctoi('g')][ctoi('g')] = 6;
  jumps[ctoi('g')][ctoi('b')] = 1;
  jumps[ctoi('g')][ctoi('v')] = 2;

  jumps[ctoi('b')][ctoi('r')] = 2;
  jumps[ctoi('b')][ctoi('o')] = 3;
  jumps[ctoi('b')][ctoi('y')] = 4;
  jumps[ctoi('b')][ctoi('g')] = 5;
  jumps[ctoi('b')][ctoi('b')] = 6;
  jumps[ctoi('b')][ctoi('v')] = 1;

  jumps[ctoi('v')][ctoi('r')] = 1;
  jumps[ctoi('v')][ctoi('o')] = 2;
  jumps[ctoi('v')][ctoi('y')] = 3;
  jumps[ctoi('v')][ctoi('g')] = 4;
  jumps[ctoi('v')][ctoi('b')] = 5;
  jumps[ctoi('v')][ctoi('v')] = 6;

  std::array<int, 26> counts{};
  std::string text;
  std::ifstream fileStream{"inputs/2.txt"};
  fileStream >> text;
  char current = 'r';
  int distance = 0;

  for (char c : text) {
    ++(counts[ctoi(c)]);
    distance += jumps[ctoi(current)][ctoi(c)];
    current = c;
  }

  std::println("2. part1: {}", distance);

  std::array<std::string_view, 26> candidates;
  candidates[ctoi('r')] = "rvbgyo";
  candidates[ctoi('o')] = "orvbgy";
  candidates[ctoi('y')] = "yorvbg";
  candidates[ctoi('g')] = "gyorvb";
  candidates[ctoi('b')] = "bgyorv";
  candidates[ctoi('v')] = "vbgyor";
  current = 'r';
  distance = 0;
  auto next = std::find_if(candidates[ctoi(current)].begin(),
                           candidates[ctoi(current)].end(),
                           [&counts](auto x) { return counts[ctoi(x)] > 0; });

  while (next != candidates[ctoi(current)].end()) {
    distance += jumps[ctoi(current)][ctoi(*next)];
    distance += (counts[ctoi(*next)] - 1) * 6;
    counts[ctoi(*next)] = 0;
    current = *next;
    next = std::find_if(candidates[ctoi(current)].begin(),
                        candidates[ctoi(current)].end(),
                        [&counts](auto x) { return counts[ctoi(x)] > 0; });
  }

  std::println("2. part2: {}", distance);
}
