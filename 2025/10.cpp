#include <iostream>
#include <cstdint>
#include <vector>
#include <cassert>
#include <charconv>
#include <queue>
#include <unordered_map>
#include <z3++.h>

using namespace std;

struct State {
  State(size_t n = 0) : lights(n, false) {}
  State(string_view sv) : lights(size(sv)) {
    for (size_t i = 0; i < size(sv); ++i) lights[i] = (sv[i] == '#');
  }
  bool operator==(const State& other) const = default;

  vector<bool> lights;
};

struct StateHash {
  size_t operator()(const State& s) const noexcept {
    size_t h = s.lights.size();
    for (bool b : s.lights)
      h = h * 131u + static_cast<unsigned>(b);
    return h;
  }
};

struct Machine {
  Machine(string_view problem) {
    const size_t split = problem.find(']');
    goal = State(problem.substr(1, split - 1));
    problem = problem.substr(split + 2);
    while (true) {
      if (problem.empty() || problem[0] == '{' || problem[0] == ',') break;
      assert(problem[0] == '(');

      vector<uint16_t> action;
      const size_t end = problem.find(')');
      assert(end != string_view::npos);
      string_view inside = problem.substr(1, end - 1);

      while (!inside.empty()) {
        const size_t comma = inside.find(',');
        size_t number{};
        if (comma == string_view::npos) {
          from_chars(inside.data(), inside.data() + inside.size(), number);
          action.push_back(static_cast<uint16_t>(number));
          inside = inside.substr(inside.size());
        } else {
          from_chars(inside.data(), inside.data() + comma, number);
          action.push_back(static_cast<uint16_t>(number));
          inside = inside.substr(comma + 1);
        }
      }

      actions.push_back(action);

      problem = problem.substr(end + 1);
      while (!problem.empty() && problem[0] == ' ') problem.remove_prefix(1);
    }

    const size_t end = problem.find('}');
    assert(end != string_view::npos);
    string_view inside = problem.substr(1, end - 1);

    while (!inside.empty()) {
      const size_t comma = inside.find(',');
      size_t number{};
      if (comma == string_view::npos) {
        from_chars(inside.data(), inside.data() + inside.size(), number);
        goal_joltages.push_back(static_cast<uint16_t>(number));
        inside = inside.substr(inside.size());
      } else {
        from_chars(inside.data(), inside.data() + comma, number);
        goal_joltages.push_back(static_cast<uint16_t>(number));
        inside = inside.substr(comma + 1);
      }
    }
  }

  uint32_t solvePart1() {
    struct Node {
      uint32_t cost;
      State state;
      bool operator<(const Node& a) const { return cost > a.cost; }
    };

    unordered_map<State, uint32_t, StateHash> dist;
    priority_queue<Node, vector<Node>> pq;

    State start(goal.lights.size());

    dist[start] = 0;
    pq.push(Node{0, start});

    while (!pq.empty()) {
      const Node node = pq.top();
      pq.pop();

      const State& current = node.state;
      const uint32_t d = node.cost;

      const auto itd = dist.find(current);
      if (itd == dist.end() || d != itd->second) continue;
      if (current == goal) break;

      for (const auto& action : actions) {
        State next = current;
        for (uint16_t index : action) next.lights[index] = !next.lights[index];

        const uint32_t nd = d + 1;
        const auto it = dist.find(next);
        if (it == dist.end() || nd < it->second) {
          dist[next] = nd;
          pq.push(Node{nd, next});
        }
      }
    }

    const auto it_goal = dist.find(goal);
    if (it_goal == dist.end()) return 0;
    return it_goal->second;
  }

  uint32_t solvePart2() {
    const size_t C = goal_joltages.size();
    const size_t B = actions.size();
    if (C == 0 || B == 0) return 0;

    z3::context c;
    z3::optimize opt(c);

    // Variables : x_j = nombre de pressions sur le bouton j (entiers >= 0)
    vector<z3::expr> x;
    x.reserve(B);
    for (size_t j = 0; j < B; ++j) {
      const string name = "x" + to_string(j);
      z3::expr v = c.int_const(name.c_str());
      opt.add(v >= 0);
      x.push_back(v);
    }

    // Contraintes : pour chaque compteur i,
    // somme des x_j tels que le bouton j affecte i == goal_joltages[i]
    for (size_t i = 0; i < C; ++i) {
      z3::expr sum = c.int_val(0);
      for (size_t j = 0; j < B; ++j) {
        bool affects = false;
        for (const uint16_t idx : actions[j]) {
          if (idx == static_cast<uint16_t>(i)) {
            affects = true;
            break;
          }
        }
        if (affects) sum = sum + x[j];
      }
      opt.add(sum == c.int_val(static_cast<int>(goal_joltages[i])));
    }

    // Objectif : minimiser le nombre total de pressions
    z3::expr total_presses = c.int_val(0);
    for (size_t j = 0; j < B; ++j) total_presses = total_presses + x[j];
    opt.minimize(total_presses);

    const z3::check_result res = opt.check();
    assert(res == z3::sat);

    const z3::model m = opt.get_model();
    const z3::expr val = m.eval(total_presses, true);
    return val.get_numeral_uint();
  }

 private:
  State goal;
  vector<vector<uint16_t>> actions;
  vector<uint16_t> goal_joltages;
};

int main() {
  size_t total{};
  for(string line; getline(cin, line); ) {
    Machine machine(line);
    const size_t cost = machine.solvePart2();
    total += cost;
  }
  cout << total << endl;
}
