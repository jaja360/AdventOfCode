#include <iostream>
#include <map>
#include <sstream>
#include <vector>

using namespace std;

struct Rule {
  Rule(const string& rules) {
    stringstream ss(rules);
    string rule;
    while (getline(ss, rule, ',')) {
      const size_t sep = rule.find(':');
      if (sep == string::npos) {
        defaultRule = rule;
        break;
      }
      const char c = rule[0];
      const char op = rule[1];
      const int num = stoi(rule.substr(2, sep - 1));
      const string dest = rule.substr(sep + 1);
      vecRules.push_back({c, op, num, dest});
      cout << "Rule: " << c << " " << op << " " << num << " : " << dest << endl;
    }
  }

  string getNext(const map<char, int>& parts) const {
    for (const auto& [c, op, num, dest] : vecRules) {
      const int partNum = parts.at(c);
      if (op == '<' && partNum < num) return dest;
      if (op == '>' && partNum > num) return dest;
    }
    return defaultRule;
  }

  vector<tuple<char, char, int, string>> vecRules;
  string defaultRule;
};

bool simulate(const map<string, Rule>& workflow, const map<char, int> parts) {
  string curr = "in";
  while (curr != "A" && curr != "R") {
    curr = workflow.at(curr).getNext(parts);
    cout << "\t" << curr << endl;
  }
  return curr == "A";
}

int main() {
  string line;
  map<string, Rule> workflows;
  while (getline(cin, line) && size(line) > 0) {
    const size_t posCurlyOpen = line.find('{');
    const string name = line.substr(0, posCurlyOpen);
    const string rules =
        line.substr(posCurlyOpen + 1, size(line) - posCurlyOpen - 2);
    workflows.emplace(name, rules);
  }

  long sum = 0;
  while (getline(cin, line)) {
    string_view sv(line);
    sv.remove_prefix(1);
    sv.remove_suffix(1);
    stringstream ss(string(sv), ios_base::in);

    map<char, int> parts;
    string rule;
    int sumParts = 0;
    while (getline(ss, rule, ',')) {
      const char c = rule[0];
      const int num = stoi(rule.substr(2));
      parts.emplace(c, num);
      sumParts += num;
    }

    cout << "Part : " << sv << endl;
    if (simulate(workflows, parts)) sum += sumParts;
  }

  cout << sum << endl;
}
