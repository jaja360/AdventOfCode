#include <bits/stdc++.h>
#include "utils.h"

using namespace std;

enum class Op {
  Append,
  Multiply,
  Divide,
  Replace,
  Octal,
  Backspace
};

struct Button {
  Op op;
  uint64_t a = 0;
  uint64_t b = 0;

  uint64_t apply(uint64_t value) const {
    switch (op) {
      case Op::Append    : return value * 10 + a;
      case Op::Multiply  : return value * a;
      case Op::Divide    : return value / a;
      case Op::Replace   : return replace_digits(value, a, b);
      case Op::Octal     : return to_octal(value);
      case Op::Backspace : return value / 10;
      default : unreachable();
    }
  }
};

Button parse_button(string_view s) {
  s.remove_prefix(1); // [
  s.remove_suffix(1); // ]

  switch (s.front()) {
    case '*': return Button{Op::Multiply, to_int(s.substr(1))};
    case '/': return Button{Op::Divide, to_int(s.substr(1))};
    case 'o': return Button{Op::Octal};
    case 'b': return Button{Op::Backspace};
  }

  if (auto pos = s.find("->"sv); pos != string_view::npos)
    return Button{Op::Replace, to_int(s.substr(0, pos)), to_int(s.substr(pos + 2))};
  return Button{Op::Append, to_int(s)};
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<Button> buttons;
  for(string op; cin >> op;) buttons.push_back(parse_button(op));

  unordered_set<uint64_t> discovered{0};
  queue<uint64_t> open;
  open.push(0);
  uint64_t total = 0;

  // Part 1
  // for (int d = 0; d < 3; ++d) {
  //   const size_t size = open.size();
  //   for (size_t i = 0; i < size; ++i) {
  //     uint64_t value = open.front();
  //     open.pop();
  //     for (const auto& button : buttons) {
  //       uint64_t new_value = button.apply(value);
  //       if (discovered.insert(new_value).second) {
  //         open.push(new_value);
  //         total += new_value;
  //       }
  //     }
  //   }
  // }
  // cout << "part 1: " << total << endl;

  while (!open.empty()) {
    uint64_t value = open.front();
    open.pop();
    for (const auto& button : buttons) {
      uint64_t new_value = button.apply(value);
      if (new_value >= 10000) continue;
      if (discovered.insert(new_value).second) {
        open.push(new_value);
        total += new_value;
      }
    }
  }
  cout << "part 2: " << total << endl;
}
