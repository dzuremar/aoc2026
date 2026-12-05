#include <algorithm>
#include <fstream>
#include <print>
#include <vector>

void solve() {
  std::ifstream file{"inputs/3.txt"};
  std::vector<std::string> matrix;
  std::string s;
  while (file >> s) {
    matrix.push_back(std::move(s));
  }

  {
    int n = static_cast<int>(matrix.size());
    int m = static_cast<int>(matrix[0].length());
    int maxSquareSize = std::min(m, n) - 1;
    int count = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j) {
        for (int size = 1; size < maxSquareSize; ++size) {
          int iEnd = i + size;
          int jEnd = j + size;
          if (iEnd < n && jEnd < m && matrix[i][j] == '#' &&
              matrix[i][jEnd] == '#' && matrix[iEnd][j] == '#' &&
              matrix[iEnd][jEnd] == '#') {
            ++count;
          }
        }
      }
    }
    std::println("3. part1: {}", count);
  }

  {
    int n = static_cast<int>(matrix.size());
    int m = static_cast<int>(matrix[0].length());
    int maxSquareSize = std::min(m, n) - 1;
    int count = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < m; ++j) {
        for (int size = 1; size < maxSquareSize; ++size) {
          int iEnd = i + size;
          int jEnd = j + size;
          if (iEnd < n && jEnd < m) {
            for (int rotation = 0; rotation < size; ++rotation) {
              if (matrix[i][j + rotation] == '#' &&
                  matrix[i + rotation][jEnd] == '#' &&
                  matrix[iEnd - rotation][j] == '#' &&
                  matrix[iEnd][jEnd - rotation] == '#') {
                ++count;
              }
            }
          }
        }
      }
    }
    std::println("3. part2: {}", count);
  }
}
