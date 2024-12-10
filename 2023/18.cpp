#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main() {
  long x = 0, y = 0;
  long perimeter = 0;
  vector<pair<long, long>> coords;
  coords.push_back({x, y});

  string line;
  while (getline(cin >> ws, line)) {
    stringstream ss(line);
    char mv;
    long num;
    string color;
    ss >> mv >> num >> color;

    // Part 2
    num = stoi(color.substr(2, 5), 0, 16);
    mv = color.substr(7, 1).back();
    cout << mv << ", " << num << endl;

    switch (mv) {
      case 'U':
      case '3':
        y += num;
        break;
      case 'D':
      case '1':
        y -= num;
        break;
      case 'L':
      case '2':
        x -= num;
        break;
      case 'R':
      case '0':
        x += num;
        break;
    }

    coords.push_back({x, y});
    perimeter += num;
  }

  long area = 0;
  for (size_t i = 0; i < size(coords); ++i) {
    const auto& [x1, y1] = coords[i];
    const auto& [x2, y2] = coords[(i + 1) % size(coords)];
    area += (x1 * y2) - (x2 * y1);
  }
  area = (perimeter + abs(area)) / 2 + 1;
  cout << area << endl;
}
