#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int HASH(const string_view& s) {
  int h = 0;
  for (const char c : s) {
    h += c;
    h *= 17;
    h %= 256;
  }
  return h;
}

int main() {
  string input;
  getline(cin, input);
  stringstream ss(input);

  vector<string> steps;
  string step;
  while (getline(ss, step, ',')) steps.push_back(step);

  vector<vector<pair<string, int>>> boxes(256);
  long hashSum = 0;
  for (const auto& step : steps) {
    hashSum += HASH(step);

    if (const size_t pos = step.find('='); pos != string::npos) {
      const string label = step.substr(0, pos);
      const int focal = stoi(step.substr(pos+1));
      auto& box = boxes[HASH(label)];
      for(size_t i = 0; i < size(box); ++i) {
        if(box[i].first == label) {
          box[i].second = focal;
          goto nextStep;
        }
      }
      box.push_back({label, focal});
      cout << "Added: (" << label << ", " << focal << ")" << endl;
    } else {  // contains an '-'
      string_view sv(step);
      sv.remove_suffix(1);
      auto& box = boxes[HASH(sv)];
      for(size_t i = 0; i < size(box); ++i) {
        if(box[i].first == sv) {
          while(i < size(box) - 1) {
            box[i] = box[i+1];
            i++;
          }
          box.pop_back();
          break;
        }
      }
      cout << "Removed: " << sv << endl;
    }
nextStep:;
  }

  long focusPower = 0;
  for(size_t bn = 0; bn < 256; ++bn) {
    const auto& box = boxes[bn];
    for(size_t sn = 0; sn < size(box); ++sn)
      focusPower += (1 + bn) * (1 + sn) * box[sn].second;
  }

  cout << "Part 1: " << hashSum << endl;
  cout << "Part 2: " << focusPower << endl;
}
