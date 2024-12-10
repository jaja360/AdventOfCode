#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <vector>

using namespace std;


// TODO: Ne semble pas fonctionner ?
int lcm_of_array(vector<int> t) {
  int curr = t[0];
  for (size_t i = 1; i < size(t); i++) {
    /* curr = lcm(curr, t[i]); */
    curr = (curr * t[i]) / gcd(curr, t[i]);
  }
  return curr;
}

int main() {
  string moves;
  cin >> moves >> ws;

  vector<string> ghosts;
  map<string, pair<string, string>> paths;
  string line;
  while (getline(cin >> ws, line)) {
    stringstream ss(line);
    string from, toLeft, toRight;
    char c;

    ss >> from >> ws >> c >> ws;
    assert(c == '=');
    ss >> c >> ws;
    assert(c == '(');
    ss >> toLeft >> c >> ws;
    assert(c == ',');
    ss >> toRight >> c >> ws;
    assert(c == ')');

    paths[from] = {toLeft, toRight};

    /* ghosts.push_back("AAA"); // Part 1 */
    if (from.back() == 'A') ghosts.push_back(from);  // Part 2
  }

  vector<int> ghostsLength(size(ghosts), INT_MAX);
  for (size_t i = 0; i < size(ghosts); ++i) {
    string& ghost = ghosts[i];
    bool continueGhost = true;
    int nbMoves = 0;
    while (continueGhost) {
      for (char c : moves) {
        /* if (ghost == "ZZZ") {  // Part 1 */
        /*   continueGhost = false; */
        /*   break; */
        /* } */
        if (ghost.back() == 'Z') {  // Part 2
          continueGhost = false;
          break;
        }
        ghost = c == 'L' ? paths[ghost].first : paths[ghost].second;
        ++nbMoves;
      }
    }
    ghostsLength[i] = nbMoves;
  }

  for(size_t i = 0; i < size(ghosts); ++i)
    cout << "Ghost " << i << " : " << ghostsLength[i] << endl;

  cout << lcm_of_array(ghostsLength) << endl;
}
