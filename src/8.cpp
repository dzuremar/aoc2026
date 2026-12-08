#include <algorithm>
#include <fstream>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

void solve() {
  {
    // int pwdIndex = 59;
    // int pwdLength = 8;
    // std::string seed = "abcde";

    int pwdIndex = 1682;
    int pwdLength = 16;
    std::string seed = "vnjqwtdb";

    int n = 1;
    while (seed.length() < pwdIndex + pwdLength) {
      //    std::println("{}: {}", n, seed);
      seed.resize(seed.size() + n);
      for (int i = 0; i < n; ++i) {
        seed[seed.length() - i - 1] = seed[n + i - 1];
      }
      ++n;
    }

    std::println("8. part1: {}", seed.substr(pwdIndex, pwdLength));
  }
}
