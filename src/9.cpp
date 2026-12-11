#include <array>
#include <fstream>
#include <print>
#include <vector>

using Matrix = std::vector<std::string>;

auto transformChar(const std::vector<std::pair<char, char>> &v, char c) {
  for (auto [x, y] : v) {
    if (x == c) {
      return y;
    }
  }
  return '?';
}

auto isMatch(const std::string &a, const std::string &b) {
  int count = 0;
  for (int i = 0; i < 4; ++i) {
    if (a[i] == '?' || b[i] == '?') {
      continue;
    }
    if (a[i] != b[i]) {
      return false;
    }
    ++count;
  }
  return count >= 2;
}

auto matchCase(const std::vector<std::pair<std::string, char>> &cases,
               const std::string &word) {
  for (auto &c : cases) {
    if (isMatch(std::get<0>(c), word)) {
      return std::get<1>(c);
    }
  }
  return '?';
}

void solve() {
  std::array<unsigned long, 256> time;
  time['|'] = 2;
  time['-'] = 3;
  time['F'] = 5;
  time['7'] = 7;
  time['L'] = 11;
  time['J'] = 13;
  time['#'] = 0;
  time['.'] = 0;

  std::vector<std::pair<std::string, char>> cases;
  // 0 - cannot pipe
  // 1 - must pipe
  // ? - any that makes sense
  cases.emplace_back("00??", '7');
  cases.emplace_back("??11", '7');
  cases.emplace_back("?00?", 'J');
  cases.emplace_back("1??1", 'J');
  cases.emplace_back("0??0", 'F');
  cases.emplace_back("?11?", 'F');
  cases.emplace_back("??00", 'L');
  cases.emplace_back("11??", 'L');
  cases.emplace_back("0?0?", '-');
  cases.emplace_back("?1?1", '-');
  cases.emplace_back("1?1?", '|');
  cases.emplace_back("?0?0", '|');

  std::vector<std::pair<char, char>> top;
  top.emplace_back('#', '0');
  top.emplace_back('L', '0');
  top.emplace_back('J', '0');
  top.emplace_back('-', '0');
  top.emplace_back('7', '1');
  top.emplace_back('|', '1');
  top.emplace_back('F', '1');

  std::vector<std::pair<char, char>> right;
  right.emplace_back('#', '0');
  right.emplace_back('L', '0');
  right.emplace_back('F', '0');
  right.emplace_back('|', '0');
  right.emplace_back('7', '1');
  right.emplace_back('-', '1');
  right.emplace_back('J', '1');

  std::vector<std::pair<char, char>> bottom;
  bottom.emplace_back('#', '0');
  bottom.emplace_back('F', '0');
  bottom.emplace_back('7', '0');
  bottom.emplace_back('-', '0');
  bottom.emplace_back('|', '1');
  bottom.emplace_back('J', '1');
  bottom.emplace_back('L', '1');

  std::vector<std::pair<char, char>> left;
  left.emplace_back('#', '0');
  left.emplace_back('7', '0');
  left.emplace_back('J', '0');
  left.emplace_back('|', '0');
  left.emplace_back('-', '1');
  left.emplace_back('L', '1');
  left.emplace_back('F', '1');

  std::ifstream file{"inputs/9.txt"};

  Matrix matrix;

  std::string s;
  while (file >> s) {
    matrix.push_back(std::move(s));
  }

  bool changed = true;
  auto n = matrix.size();
  auto m = matrix[0].size();
  while (changed) {
    changed = false;
    for (decltype(n) i = 0; i < n; ++i) {
      for (decltype(m) j = 0; j < m; ++j) {
        if (matrix[i][j] != '.') {
          continue;
        }
        char t = i == 0 ? '#' : matrix[i - 1][j];
        char r = j == matrix[0].size() - 1 ? '#' : matrix[i][j + 1];
        char b = i == matrix.size() - 1 ? '#' : matrix[i + 1][j];
        char l = j == 0 ? '#' : matrix[i][j - 1];
        char c0 = transformChar(top, t);
        char c1 = transformChar(right, r);
        char c2 = transformChar(bottom, b);
        char c3 = transformChar(left, l);
        char result = matchCase(cases, {c0, c1, c2, c3});
        if (result == '?') {
          continue;
        }
        matrix[i][j] = result;
        changed = true;
      }
    }
  }

  unsigned long value = 0;
  for (decltype(n) i = 0; i < n; ++i) {
    for (decltype(m) j = 0; j < m; ++j) {
      value += time[matrix[i][j]] * (1 + i + j * 1000);
    }
  }

  std::println("9. part1: {}", value);
}
