
#include <bits/stdc++.h>
#include <cassert>

using namespace std;

enum Op { ADD, SUB };
enum Cond { NONE, LT, GT };

struct Interval {
  int64_t lo, hi;
};

struct Instruction {
  Op op;
  int64_t operand;
  Cond cond = NONE;
  int64_t threshold = 0;

  bool condition(int64_t acc) const {
    switch (cond) {
      case NONE: return true;
      case LT:   return acc < threshold;
      case GT:   return acc > threshold;
    }
    unreachable();
  }

  int64_t apply(int64_t acc) const {
    if (!condition(acc)) return acc;
    return op == ADD ? acc + operand : operand - acc;
  }

  int64_t inverse(int64_t acc) const {
    return op == ADD ? acc - operand : operand - acc;
  }
};

vector<Instruction> parse(istream& in) {
  vector<Instruction> instructions;

  for (string line; getline(in, line);) {
    istringstream iss(line);
    Instruction instr;
    string w;
    char c;

    iss >> w >> c >> ws;
    assert(w == "acc");
    assert(c == '=');

    if (iss.peek() == 'a') {
      iss >> w >> c >> instr.operand >> ws;
      assert(w == "acc");
      assert(c == '+');
      instr.op = ADD;
    } else {
      iss >> instr.operand >> c >> w >> ws;
      assert(c == '-');
      assert(w == "acc");
      instr.op = SUB;
    }

    if (iss.peek() != EOF) {
      iss >> w;
      assert(w == "if");

      iss >> w >> c >> instr.threshold;
      assert(w == "acc");
      assert(c == '<' || c == '>');

      instr.cond = c == '<' ? LT : GT;
    }

    instructions.push_back(instr);
  }

  return instructions;
}

int64_t solve_p1(const vector<Instruction>& instructions, int64_t acc) {
  for (const auto& instr : instructions)
    acc = instr.apply(acc);
  return acc;
}

size_t solve_p2(const vector<Instruction>& instructions, int64_t target) {
  vector<Interval> values{{target, target}}, next;

  for (const auto& instr : instructions | views::reverse) {
    next.clear();

    for (const auto& [lo, hi] : values) {
      // Instruction was executed
      Interval x = instr.op == ADD
        ? Interval{lo - instr.operand, hi - instr.operand}
        : Interval{instr.operand - hi, instr.operand - lo};

      switch (instr.cond) {
        case LT: x.hi = min(x.hi, instr.threshold - 1); break;
        case GT: x.lo = max(x.lo, instr.threshold + 1); break;
        case NONE: break;
      }

      if (x.lo <= x.hi) next.push_back(x);

      // Instruction was skipped
      Interval y{lo, hi};

      switch (instr.cond) {
        case LT: y.lo = max(y.lo, instr.threshold); break;
        case GT: y.hi = min(y.hi, instr.threshold); break;
        case NONE: continue;
      }

      if (y.lo <= y.hi) next.push_back(y);
    }

    // Sort and merge adjacent intervals.
    ranges::sort(next, {}, &Interval::lo);
    values.clear();
    for (const auto& interval : next) {
      if (!values.empty() && interval.lo <= values.back().hi + 1)
        values.back().hi = max(values.back().hi, interval.hi);
      else
        values.push_back(interval);
    }
  }

  size_t count = 0;
  for (const auto& [lo, hi] : values)
    count += hi - lo + 1;
  return count;
}

int main() {
  const auto instructions = parse(cin);
  cout << "part 1: " << solve_p1(instructions, 2026) << endl;
  cout << "part 2: " << solve_p2(instructions, 2026) << endl;
}
