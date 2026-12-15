#include <algorithm>
#include <fstream>
#include <iterator>
#include <limits>
#include <print>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Position {
  int i;
  int j;
};

using Direction = Position;

auto operator+(const Position &a, const Position &b) {
  return Position(a.i + b.i, a.j + b.j);
}

auto operator+=(Position &a, const Position &b) -> Position & {
  a.i += b.i;
  a.j += b.j;
  return a;
}

const auto DIRS = std::array<Direction, 4>{Direction(1, 0), Direction(-1, 0),
                                           Direction(0, 1), Direction(0, -1)};

template <> struct std::formatter<Position> : std::formatter<std::string> {
  auto format(const Position &p, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "{}:{}", p.i, p.j);
  }
};

template <> struct std::formatter<std::vector<Position>> {
  constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

  auto format(const std::vector<Position> &positions,
              std::format_context &ctx) const {
    auto out = ctx.out();
    bool first = true;

    for (const auto &p : positions) {
      if (!first) {
        out = std::format_to(out, ",");
      }

      out = std::format_to(out, "{}", p);
      first = false;
    }

    return out;
  }
};

struct AreaPoint {
  char c;
  int robotDistanceToFinish;
};

struct State {
  std::vector<Position> robotPositions;
  int distanceFromStart;
  int estimatedDistanceToFinish;
};

using Area = std::vector<std::vector<AreaPoint>>;
using FMap = std::unordered_map<std::string, int>;

auto getInitialState(const Area &area) {
  State state;
  int d = 0;
  auto n = area.size();
  auto m = area[0].size();
  for (decltype(n) i = 0; i < n; ++i) {
    for (decltype(m) j = 0; j < m; ++j) {
      if (area[i][j].c == '@') {
        state.robotPositions.emplace_back(static_cast<int>(i),
                                          static_cast<int>(j));
      }
    }
  }
  state.distanceFromStart = 0;
  state.estimatedDistanceToFinish = std::ranges::fold_left(
      state.robotPositions.begin(), state.robotPositions.end(), 0,
      [&area](const auto &a, const auto &position) {
        return std::max(a, area[position.i][position.j].robotDistanceToFinish);
      });
  return state;
}

auto getAreaValue(const Area &area, Position p) {
  if (p.i == area.size() || p.j == area[0].size()) {
    return '#';
  } else {
    return area[p.i][p.j].c;
  }
}

auto isFinished(const Area &area, const State &state) {
  return std::ranges::all_of(state.robotPositions, [&area](const auto &p) {
    return area[p.i][p.j].c == 'S';
  });
}

auto moveState(const Area &area, const State &state, const Direction &d) {
  State newState{state};
  ++newState.distanceFromStart;
  for (auto &p : newState.robotPositions) {
    auto c = getAreaValue(area, p + d);
    if (c != '#') {
      p += d;
    }
  }
  newState.estimatedDistanceToFinish = std::ranges::fold_left(
      newState.robotPositions.begin(), newState.robotPositions.end(), 0,
      [&area](const auto &a, const auto &position) {
        return std::max(a, area[position.i][position.j].robotDistanceToFinish);
      });
  return newState;
}

auto calcDistances(Area &area) {
  std::vector<Position> shelters{};
  auto n = area.size();
  auto m = area[0].size();
  for (decltype(n) i = 0; i < n; ++i) {
    for (decltype(m) j = 0; j < m; ++j) {
      if (area[i][j].c == 'S') {
        shelters.emplace_back(i, j);
      }
    }
  }
  for (const auto [i, j] : shelters) {
    std::queue<std::tuple<Position, int>> q{};
    std::unordered_set<std::string> visited;
    q.emplace(Position(i, j), 0);
    visited.insert(std::format("{}", Position(i, j)));
    while (!q.empty()) {
      auto [p, d] = q.front();
      area[p.i][p.j].robotDistanceToFinish = d;
      q.pop();
      for (auto &dir : DIRS) {
        auto newP = p + dir;
        if (getAreaValue(area, newP) != '#' &&
            !visited.contains(std::format("{}", newP))) {
          visited.insert(std::format("{}", newP));
          q.emplace(newP, d + 1);
        }
      }
    }
  }
}

auto solveArea(Area &&area) {
  {
    calcDistances(area);
    auto state = getInitialState(area);
    FMap fMap{};
    fMap[std::format("{}", state.robotPositions)] = 0;
    auto cmp = [](const State &left, const State &right) {
      return (left.distanceFromStart + left.estimatedDistanceToFinish) >
             (right.distanceFromStart + right.estimatedDistanceToFinish);
    };
    std::priority_queue<State, std::vector<State>, decltype(cmp)> q{cmp};
    q.emplace(std::move(state));
    while (!q.empty()) {
      auto state = q.top();
      q.pop();

      if (isFinished(area, state)) {
        return state.distanceFromStart + state.estimatedDistanceToFinish;
      }

      for (auto &dir : DIRS) {
        auto newState = moveState(area, state, dir);
        auto itF = fMap.find(std::format("{}", newState.robotPositions));
        auto f =
            itF == fMap.end() ? std::numeric_limits<int>::max() : itF->second;
        if (newState.distanceFromStart + newState.estimatedDistanceToFinish <
            f) {
          fMap[std::format("{}", newState.robotPositions)] =
              newState.distanceFromStart + newState.estimatedDistanceToFinish;
          q.emplace(newState);
        }
      }
    }
  }
  return 0;
}

auto lineToVector(const std::string &line) {
  std::vector<AreaPoint> v;
  for (auto c : line) {
    v.emplace_back(c, 0);
  }
  return v;
}

void solve() {
  Area area{};
  std::ifstream file{"inputs/10.txt"};
  std::string line{};
  unsigned long result{1};

  while (std::getline(file, line)) {
    if (line.empty()) {
      auto r = solveArea(std::move(area));
      result *= r;
      std::println("Area {} {} solved: {}", area.size(), area[0].size(), r);
      area.clear();
    } else {
      area.emplace_back(lineToVector(line));
    }
  }

  if (!area.empty()) {
    result *= solveArea(std::move(area));
  }

  std::println("10. part2: {}", result);
}
