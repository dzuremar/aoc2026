#include <charconv>
#include <format>
#include <fstream>
#include <limits>
#include <map>
#include <print>
#include <queue>
#include <ranges>
#include <set>
#include <string>
#include <utility>
#include <vector>

void solve() {
  std::ifstream file{"inputs/6.txt"};

  std::map<int, std::vector<int>> g;

  std::string line;
  while (file >> line) {
    auto parts = line | std::views::split('-');
    auto it = parts.begin();
    auto node = *it;
    int nodeValue;
    std::from_chars(node.data(), node.data() + node.size(), nodeValue);
    ++it;
    auto neighbors =
        *it | std::views::split(',') | std::views::transform([](auto x) {
          int nodeValue;
          std::from_chars(x.data(), x.data() + x.size(), nodeValue);
          return nodeValue;
        }) |
        std::ranges::to<std::vector<int>>();
    for (auto neighbor : neighbors) {
      if (g.contains(neighbor)) {
        g[neighbor].push_back(nodeValue);
      } else {
        g[neighbor] = std::move(std::vector<int>{nodeValue});
      }
    }
    if (g.contains(nodeValue)) {
      g[nodeValue].append_range(neighbors);
    } else {
      g[nodeValue] = std::move(neighbors);
    }
  }

  int minSource = std::numeric_limits<int>::max();
  int minSourceNode;

  for (auto it = g.begin(); it != g.end(); ++it) {
    std::queue<std::tuple<int, int>> q;
    q.emplace(it->first, 0);
    std::set<int> visited;
    int maxDistance = std::numeric_limits<int>::min();
    visited.insert(it->first);
    while (!q.empty()) {
      auto [node, d] = q.front();
      q.pop();
      maxDistance = std::max(d, maxDistance);
      for (int neighbor : g[node]) {
        if (!visited.contains(neighbor)) {
          q.emplace(neighbor, d + 1);
          visited.insert(neighbor);
        }
      }
    }
    if (maxDistance < minSource) {
      minSource = maxDistance;
      minSourceNode = it->first;
    }
  }

  std::println("6. part1: {}", minSourceNode);
}
