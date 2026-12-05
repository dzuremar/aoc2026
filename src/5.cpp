#include <charconv>
#include <format>
#include <fstream>
#include <print>
#include <ranges>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

struct Append {
  char c;
};

std::ostream &operator<<(std::ostream &os, const Append &s) {
  return os << "Append{" << s.c << "}";
}

struct Multiply {
  int value;
};

std::ostream &operator<<(std::ostream &os, const Multiply &s) {
  return os << "Multiply{" << s.value << "}";
}

struct Divide {
  int value;
};

std::ostream &operator<<(std::ostream &os, const Divide &s) {
  return os << "Divide{" << s.value << "}";
}

struct Substitute {
  char a;
  char b;
};

std::ostream &operator<<(std::ostream &os, const Substitute &s) {
  return os << "Substitute{" << s.a << ", " << s.b << "}";
}

struct ToOctal {};

std::ostream &operator<<(std::ostream &os, const ToOctal &s) {
  return os << "ToOctal{}";
}

struct Backspace {};

std::ostream &operator<<(std::ostream &os, const Backspace &s) {
  return os << "Backspace{}";
}

using Button =
    std::variant<Append, Multiply, Divide, Substitute, ToOctal, Backspace>;

template <> struct std::formatter<Button> : std::formatter<std::string> {
  auto format(const Button &b, auto &ctx) const {
    std::ostringstream os;
    std::visit([&os](const auto &v) { os << v; }, b);
    return std::formatter<std::string>::format(os.str(), ctx);
  }
};

auto tokenToButton(std::string_view token) -> Button {
  auto const body = token.substr(1, token.size() - 2);

  if (body == "bksp") {
    return Backspace{};
  }
  if (body == "oct") {
    return ToOctal{};
  }
  if (auto const arrow = body.find("->"); arrow != std::string_view::npos) {
    return Substitute{body[0], body[arrow + 2]};
  }
  char const firstChar = body.front();
  if (firstChar == '*') {
    int value{};
    std::from_chars(body.data() + 1, body.data() + body.size(), value);
    return Multiply{value};
  }
  if (firstChar == '/') {
    int value{};
    std::from_chars(body.data() + 1, body.data() + body.size(), value);
    return Divide{value};
  }
  return Append{firstChar};
}

auto pressButton(Button button, const std::string &x) {
  return std::visit(
      [x](const auto &value) {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, Append>) {
          return x + value.c;
        } else if constexpr (std::is_same_v<T, Multiply>) {
          if (x.empty()) {
            return x;
          } else {
            int xParsed;
            std::from_chars(x.data(), x.data() + x.size(), xParsed);
            return std::to_string(xParsed * value.value);
          }
        } else if constexpr (std::is_same_v<T, Divide>) {
          if (x.empty()) {
            return x;
          } else {
            int xParsed;
            std::from_chars(x.data(), x.data() + x.size(), xParsed);
            return std::to_string(xParsed / value.value);
          }
        } else if constexpr (std::is_same_v<T, Substitute>) {
          if (x.empty() && value.a == '0') {
            return std::to_string(value.b - '0');
          } else {
            return x | std::views::transform([&value](char c) {
                     if (c == value.a) {
                       return value.b;
                     } else {
                       return c;
                     }
                   }) |
                   std::ranges::to<std::string>();
          }
        } else if constexpr (std::is_same_v<T, ToOctal>) {
          if (x.empty()) {
            return x;
          } else {
            int xParsed;
            std::from_chars(x.data(), x.data() + x.size(), xParsed);
            return std::format("{:o}", xParsed);
          }
        } else if constexpr (std::is_same_v<T, Backspace>) {
          return x.substr(0, x.length() - 1);
        }
      },
      button);
}

void solve() {
  std::ifstream file{"inputs/5.txt"};
  std::string s;
  std::getline(file, s);

  auto buttons = s | std::views::split(' ') |
                 std::views::transform([](auto &&part) {
                   return std::string_view(part.begin(), part.end());
                 }) |
                 std::views::transform(tokenToButton) |
                 std::ranges::to<std::vector<Button>>();

  std::set<std::string> nums{""};
  std::set<std::string> newNums;
  for (int i = 0; i < 3; ++i) {
    for (std::string const &n : nums) {
      for (Button const &b : buttons) {
        std::string newNum = pressButton(b, n);
        std::println("{} {} = {}", n, b, newNum);
        newNums.insert(newNum);
      }
    }
    nums.insert(newNums.begin(), newNums.end());
  }
  int result = 0;
  for (std::string const &n : nums) {
    if (n.empty()) {
      continue;
    } else {
      int nParsed;
      std::from_chars(n.data(), n.data() + n.size(), nParsed);
      result += nParsed;
    }
  }
  std::println("5. part1: {}", result);
}
