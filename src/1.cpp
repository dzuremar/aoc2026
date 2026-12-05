#include <algorithm>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

void solve() {
  std::ifstream file{"inputs/1.txt"};

  std::vector<int> idCounts(1000, 0);

  int id;
  while (file >> id) {
    ++(idCounts[id]);
  }

  auto result = std::ranges::to<std::vector>(idCounts | std::views::enumerate);

  std::ranges::sort(result, [](auto pair1, auto pair2) {
    auto [id1, value1] = pair1;
    auto [id2, value2] = pair2;
    return value1 > value2;
  });

  std::println("1. part1: {}", std::get<0>(result[0]) * std::get<0>(result[1]) *
                                   std::get<0>(result[2]));

  auto first = result.begin();
  while (first != result.end() && std::get<1>(*first) > 0) {
    ++first;
  }

  std::println("1. part2: {}", std::get<0>(*(first - 1)) *
                                   std::get<0>(*(first - 2)) *
                                   std::get<0>(*(first - 3)));
}
