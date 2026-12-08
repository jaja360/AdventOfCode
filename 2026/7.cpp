#include <bits/stdc++.h>
#include <cassert>

using namespace std;

enum Type { Position, Translation, Between, };

struct Coord {
  pair<double, double> p{};

  friend istream& operator>>(istream& is, Coord& c) {
    char comma;
    if (is >> c.p.first >> comma >> c.p.second)
      if (comma != ',') is.setstate(ios::failbit);
    return is;
  }

  friend ostream& operator<<(ostream& os, const Coord& c) {
    return os << c.p.first << ',' << c.p.second;
  }

  Coord operator+(const Coord& c) const {
    return {{p.first + c.p.first, p.second + c.p.second}};
  }

  Coord operator-(const Coord& c) const {
    return {{p.first - c.p.first, p.second - c.p.second}};
  }

  Coord operator*(double k) const {
    return {{p.first * k, p.second * k}};
  }

  bool operator==(const Coord& c) const {
    constexpr double eps = 1e-9;
    return abs(p.first - c.p.first) < eps &&
           abs(p.second - c.p.second) < eps;
  }
};

struct Inst {
  Type type;
  Coord pos;
  string a, b;
};

struct Relative {
  string root;
  Coord offset;
};

using Term = pair<string, double>;
using Expression = pair<Term, Term>;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  vector<pair<string, Inst>> insts;
  for (string line; getline(cin, line);) {
    istringstream iss(line);
    string from, word;
    iss >> from;

    Inst inst;
    iss >> word >> ws;
    assert(word == "is");

    switch (iss.peek()) {
      case 'a':
        iss >> word;
        assert(word == "at");
        iss >> inst.pos;
        inst.type = Position;
        break;
      case 'b':
        iss >> word;
        assert(word == "between");
        iss >> inst.a >> word >> inst.b;
        assert(word == "and");
        inst.type = Between;
        break;
      default:
        iss >> inst.pos >> word >> inst.a;
        assert(word == "from");
        inst.type = Translation;
        break;
    }

    insts.emplace_back(from, inst);
  }

  map<string, vector<pair<string, Coord>>> edges;
  edges[""]; // "" = (0, 0) represent the representative of the component

  // Establish the relation: a = b + offset.
  auto link = [&](const string& a, const string& b, Coord offset) {
    edges[b].emplace_back(a, offset);
    edges[a].emplace_back(b, offset * -1);
  };

  for (const auto& [from, inst] : insts) {
    edges[from];

    switch (inst.type) {
      case Position:
        link(from, "", inst.pos);
        break;
      case Translation:
        link(from, inst.a, inst.pos);
        break;
      case Between:
        edges[inst.a];
        edges[inst.b];
        break;
    }
  }

  map<string, Relative> relatives;
  const auto dfs = [&](this auto&& self, const string& node,
                       const string& root, Coord offset) -> void {
    const auto [it, inserted] = relatives.emplace(node, Relative{root, offset});
    if (!inserted) return;
    for (const auto& [next, delta] : edges.at(node))
      self(next, root, offset + delta);
  };

  for (bool changed = true; changed;) {
    changed = false;
    relatives.clear();
    for (const auto& [node, _] : edges)
      if (!relatives.contains(node))
        dfs(node, node, Coord{});

    // Add a translation between two components.
    const auto deduce = [&](const string& a, const string& b, Coord offset) {
      const auto& ra = relatives.at(a);
      const auto& rb = relatives.at(b);
      if (ra.root != rb.root) {
        link(a, b, offset);
        changed = true;
      }
    };

    map<Expression, pair<string, Coord>> expressions;

    // Establish: node = ka * a + kb * b.
    const auto simplify = [&](const string& node,
                              const Relative& a, double ka,
                              const Relative& b, double kb) {
      Term t1{a.root, ka};
      Term t2{b.root, kb};

      if (t2 < t1) swap(t1, t2);
      const Expression key{t1, t2};
      const Coord offset = a.offset * ka + b.offset * kb;
      const auto [it, inserted] = expressions.emplace(key, pair{node, offset});
      if (!inserted) {
        const auto& [other, otherOffset] = it->second;
        deduce(node, other, offset - otherOffset);
      }
    };

    for (const auto& [from, inst] : insts) {
      if (inst.type != Between) continue;

      const auto& r = relatives.at(from);
      const auto& a = relatives.at(inst.a);
      const auto& b = relatives.at(inst.b);

      // Case 1: both endpoints share a component.
      if (a.root == b.root)
        deduce(from, a.root, (a.offset + b.offset) * 0.5);

      // Case 2: midpoint and first endpoint share a component.
      if (r.root == a.root)
        deduce(inst.b, r.root, r.offset * 2 - a.offset);

      // Case 3: midpoint and second endpoint share a component.
      if (r.root == b.root)
        deduce(inst.a, r.root, r.offset * 2 - b.offset);

      // Case 4: equivalent symbolic expressions.
      simplify(from,   a, 0.5, b, 0.5);
      simplify(inst.a, r, 2.0, b, -1.0);
      simplify(inst.b, r, 2.0, a, -1.0);
    }
  }

  auto pos = [&](const string& node) -> Coord {
    const auto& r = relatives.at(node);
    return r.offset;
  };
  cout << "part 1: " << pos("SHOVEL") << endl;
  cout << "part 2: " << pos("X") << endl;
}
