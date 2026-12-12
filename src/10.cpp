#include <fstream>
#include <print>
#include <queue>
#include <string>
#include <vector>

using Robots = std::vector<std::pair<int, int>>;
using Area = std::vector<std::string>;

auto getRobotPositions(const Area &area) {
  Robots robots{};
  for (std::size_t i = 0; i < area.size(); ++i) {
    for (std::size_t j = 0; j < area[i].size(); ++j) {
      if (area[i][j] == '@') {
        robots.emplace_back(static_cast<int>(i), static_cast<int>(j));
      }
    }
  }
  return robots;
}

auto getAreaValue(const Area &area, int i, int j) {
  if (i == area.size() || j == area[0].size()) {
    return '#';
  } else {
    return area[i][j];
  }
}

auto solveRobot(Area &area, int i, int j) {
  std::queue<std::tuple<int, int, unsigned long>> q{};
  q.emplace(i, j, 0);
  while (!q.empty()) {
    auto [i, j, d] = q.front();
    q.pop();
    auto c = getAreaValue(area, i, j);
    area[i][j] = '#';
    for (auto [di, dj] :
         std::vector<std::pair<int, int>>{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
      auto c = getAreaValue(area, i + di, j + dj);
      if (c == 'S') {
        return d + 1;
      }
      if (c == '.') {
        q.emplace(i + di, j + dj, d + 1);
      }
    }
  }
  return static_cast<unsigned long>(0);
}

auto solveArea(Area &&area) {
  unsigned long result{};
  auto robots = getRobotPositions(area);
  for (auto [i, j] : robots) {
    result += solveRobot(area, i, j);
  }
  return result;
}

void solve() {
  Area area{};
  std::ifstream file{"inputs/10.txt"};
  std::string line{};
  unsigned long result{1};

  while (std::getline(file, line)) {
    if (line.empty()) {
      result *= solveArea(std::move(area));
      area.clear();
    } else {
      area.push_back(std::move(line));
    }
  }

  if (!area.empty()) {
    result *= solveArea(std::move(area));
  }

  std::println("10. part1: {}", result);
}
