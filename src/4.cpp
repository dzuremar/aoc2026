#include <fstream>
#include <print>

auto solveBarcode(std::string &&barcode) {
  for (int length = 1; length < barcode.size(); ++length) {
    std::string s(length, '?');
    bool doesRepeat = true;
    for (int i = 0; i < barcode.size(); ++i) {
      int si = i % length;
      if (s[si] == '?' && barcode[i] != '?') {
        s[si] = barcode[i];
      }
      if (barcode[i] == s[si] || barcode[i] == '?' || s[si] == '?') {
        continue;
      } else {
        doesRepeat = false;
        break;
      }
    }
    if (doesRepeat) {
      return length;
    }
  }
  return static_cast<int>(barcode.size());
}

void solve() {
  {
    int count = 0;
    std::ifstream file{"inputs/4.txt"};
    std::string s;
    while (file >> s) {
      count += solveBarcode(std::move(s));
    }
    std::println("4. part1: {}", count);
  }
  {
    std::ifstream file{"inputs/4.txt"};
    std::string input;
    std::string s;
    while (file >> s) {
      input += s;
    }
    std::println("4. part2: {}", solveBarcode(std::move(input)));
  }
}
