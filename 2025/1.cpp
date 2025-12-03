#include <iostream>
#include <numbers>

using namespace std;

constexpr int Start = 50;
constexpr int ClockSize = 100;

int mod(int a, int b) {
  return ( (a % b) + b ) % b;
}

int main() {
  char dir;
  int num;
  int current = Start;
  int count_zero = 0;

  while(cin >> dir >> num >> ws) {
    // Part 1
    // current += (dir == 'L') * -num + (dir == 'R') * num;
    // current = mod(current, ClockSize);
    // count_zero += (current == 0);

    // Part 2
    const int delta = (dir == 'R') * num - (dir == 'L') * num;
    int offset = (dir == 'R') * ((100 - current) % 100)
               + (dir == 'L') * ( current % 100 );
    offset |= (offset == 0) * 100;
    count_zero += (num >= offset) * (1 + (num - offset) / 100);
    current = mod(current + delta, 100);
  }

  cout << count_zero << endl;
}
