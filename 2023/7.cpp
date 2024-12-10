#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

using namespace std;

// Part 1
/* const map<char, int> cardStrength = { */
/*     {'2', 0}, {'3', 1}, {'4', 2}, {'5', 3},  {'6', 4},  {'7', 5},  {'8', 6},
 */
/*     {'9', 7}, {'T', 8}, {'J', 9}, {'Q', 10}, {'K', 11}, {'A', 12}, */
/* }; */

// Part 2
const map<char, int> cardStrength = {
    {'J', 0}, {'2', 1}, {'3', 2}, {'4', 3},  {'5', 4},  {'6', 5},  {'7', 6},
    {'8', 7}, {'9', 8}, {'T', 9}, {'Q', 10}, {'K', 11}, {'A', 12},
};

class Hand {
  enum Type {
    HighCard = 0,
    OnePair = 1,
    TwoPairs = 2,
    ThreeOfAKind = 3,
    FullHouse = 4,
    FourOfAKind = 5,
    FiveOfAKind = 6,
  };

 public:
  Hand(const string& s, int b) : hand(s), bid(b) {
    map<char, int> nCards;
    for (const char c : hand) nCards[c]++;

    vector<int> nNum(5 + 1, 0);
    int numBest = 0;
    for (const auto& [card, num] : nCards) {
      if (card != 'J') {
        if (num > numBest) numBest = num;
        nNum[num]++;
      }
    }

    // Part 2
    const int nbJokers = nCards.count('J') > 0 ? nCards['J'] : 0;
    if (nbJokers > 0) {
      nNum[numBest]--;
      nNum[numBest + nbJokers]++;
    }

    if (nNum[5] == 1)
      type = FiveOfAKind;
    else if (nNum[4] == 1)
      type = FourOfAKind;
    else if (nNum[3] == 1 && nNum[2] == 1)
      type = FullHouse;
    else if (nNum[3] == 1)
      type = ThreeOfAKind;
    else if (nNum[2] == 2)
      type = TwoPairs;
    else if (nNum[2] == 1)
      type = OnePair;
    else
      type = HighCard;
  }

  bool operator<(const Hand& other) {
    if (static_cast<int>(type) < static_cast<int>(other.type)) return true;
    if (static_cast<int>(type) > static_cast<int>(other.type)) return false;

    // Same type: compare card by card
    for (int i = 0; i < 5; ++i) {
      if (cardStrength.at(hand[i]) < cardStrength.at(other.hand[i]))
        return true;
      if (cardStrength.at(hand[i]) > cardStrength.at(other.hand[i]))
        return false;
    }

    return false;
  }

  string hand;
  int bid;
  Type type;
};

int main() {
  int nHands;
  cin >> nHands;

  vector<Hand> hands;
  for (int i = 0; i < nHands; ++i) {
    string s;
    int b;
    cin >> s >> b;
    hands.emplace_back(s, b);
  }

  sort(begin(hands), end(hands));
  int total = 0;
  for (int i = 0; i < nHands; ++i) {
    const Hand& hand = hands[i];
    cout << "Hand: " << hand.hand << ", Type: " << hand.type
         << ", Rank: " << i + 1 << endl;
    total += (i + 1) * hand.bid;
  }

  cout << total << endl;
}
