#include <cassert>
#include <iostream>
#include <optional>
#include <sstream>

using namespace std;

constexpr int MaxRed = 12;
constexpr int MaxGreen = 13;
constexpr int MaxBlue = 14;

// Part 1
optional<int> isValidGame(const string& game) {
  stringstream ss(game);
  string word;
  int id;
  char c;
  ss >> word >> id >> ws >> c;  // Game i :
  assert(c == ':');

  while (ss >> ws) {
    int k;
    ss >> k >> word >> ws >> c;  // k [red|green|blue] [;,]
    assert(c == ',' || c == ';');
    if ((word == "red" && k > MaxRed) || (word == "green" && k > MaxGreen)
        || (word == "blue" && k > MaxBlue))
      return nullopt;
  }

  return id;
}

// Part 2
int getMinCubeGame(const string& game) {
  stringstream ss(game);
  string word;
  int id;
  char c;
  ss >> word >> id >> ws >> c;  // Game i :
  assert(c == ':');

  int r = 0;
  int g = 0;
  int b = 0;
  while (ss >> ws) {
    int k;
    ss >> k >> word >> ws >> c;  // k [red|green|blue] [;,]
    assert(c == ',' || c == ';');
    if (word == "red") r = max(r, k);
    if (word == "green") g = max(g, k);
    if (word == "blue") b = max(b, k);
  }

  return r * g * b;
}

int main() {
  int sumID = 0;
  string game;
  while (getline(cin, game)) {
    /* const auto v = isValidGame(game); */
    /* if (v.has_value()) sumID += v.value(); */

    sumID += getMinCubeGame(game);
  }
  cout << sumID << endl;
}
