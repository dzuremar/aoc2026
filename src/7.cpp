#include <charconv>
#include <fstream>
#include <map>
#include <print>
#include <ranges>
#include <string>
#include <tuple>
#include <type_traits>
#include <variant>
#include <vector>

struct Offset {
  std::string from;
  int x;
  int y;
};

struct Between {
  std::string first;
  std::string second;
};

struct Exact {
  int x;
  int y;
};

using Location = std::variant<Exact, Offset, Between>;

auto findLocationCoords(std::map<std::string, Location> &coordsMap,
                        const std::string &locationName) -> Exact;

auto parseCoords(const std::string &s) {
  auto parts = s | std::views::split(',');
  auto it = parts.begin();
  int x, y;

  auto first = *it;
  int add = first.data()[0] == '+' ? 1 : 0;
  std::from_chars(std::ranges::data(first) + add,
                  std::ranges::data(first) + std::ranges::size(first), x);

  ++it;
  auto second = *it;
  add = second.data()[0] == '+' ? 1 : 0;
  std::from_chars(std::ranges::data(second) + add,
                  std::ranges::data(second) + std::ranges::size(second), y);

  return std::tuple<int, int>{x, y};
}

auto findLocationCoords(std::map<std::string, Location> &coordsMap,
                        const std::string &locationName) -> Exact {
  std::println("Looking for {}", locationName);
  auto location = coordsMap[locationName];
  auto result = std::visit(
      [&coordsMap, &locationName](const auto &value) {
        using T = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<T, Offset>) {
          auto coords = findLocationCoords(coordsMap, value.from);
          auto x = coords.x + value.x;
          auto y = coords.y + value.y;
          auto result = Exact(x, y);
          coordsMap[locationName] = result;
          return result;
        } else if constexpr (std::is_same_v<T, Between>) {
          auto firstCoords = findLocationCoords(coordsMap, value.first);
          auto secondCoords = findLocationCoords(coordsMap, value.second);
          auto result = Exact((firstCoords.x + secondCoords.x) / 2,
                              (firstCoords.y + secondCoords.y) / 2);
          coordsMap[locationName] = result;
          return result;

        } else if constexpr (std::is_same_v<T, Exact>) {
          return value;
        }
      },
      location);
  std::println("Result for {} is {},{}", locationName, result.x, result.y);
  return result;
}

void solve() {
  std::map<std::string, Location> coordsMap;
  std::ifstream file{"inputs/7.txt"};
  std::string instruction;
  while (std::getline(file, instruction)) {
    auto parts = instruction | std::views::split(' ') |
                 std::ranges::to<std::vector<std::string>>();
    auto &name = parts[0];

    if (parts[2] == "at") {
      auto coords = parseCoords(parts[3]);
      coordsMap[name] = Exact(std::get<0>(coords), std::get<1>(coords));
    } else if (parts[2] == "between") {
      coordsMap[name] = Between(parts[3], parts[5]);
    } else {
      auto coords = parseCoords(parts[2]);
      coordsMap[name] =
          Offset(parts[4], std::get<0>(coords), std::get<1>(coords));
    }
  }
  auto result = findLocationCoords(coordsMap, "SHOVEL");
  std::println("7. part1: {},{}", result.x, result.y);
}
