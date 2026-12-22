#include "Evaluator.h"
#include <algorithm>
#include <stdexcept>
namespace {
void validate(const vector<Cards> &cards, size_t n) {
  if (cards.size() != n)
    throw invalid_argument("Unexpected card count");
  bool used[4][15]{};
  for (auto &c : cards) {
    auto s = c.getShape();
    int i = s == "Spade"     ? 0
            : s == "Diamond" ? 1
            : s == "Club"    ? 2
            : s == "Heart"   ? 3
                             : -1;
    int v = c.getVal();
    if (i < 0 || v < 2 || v > 14 || used[i][v])
      throw invalid_argument("Invalid or duplicate card");
    used[i][v] = true;
  }
}
HandResult score(const vector<Cards> &cards) {
  array<int, 15> counts{};
  bool flush = true;
  for (auto &c : cards) {
    ++counts[c.getVal()];
    flush &= c.getShape() == cards.front().getShape();
  }
  // Group ranks by multiplicity, then by decreasing rank within each group.
  array<int, 5> key{};
  int n = 0;
  for (int copies = 4; copies >= 1; --copies)
    for (int rank = 14; rank >= 2; --rank)
      if (counts[rank] == copies)
        key[n++] = rank;
  if (n == 5) {
    int high = key[0] - key[4] == 4 ? key[0] : 0;
    if (key == array<int, 5>{14, 5, 4, 3, 2})
      high = 5;
    if (high)
      return {flush ? (high == 14 ? Royal_Flush : Straight_Flush) : Straight,
              {high}};
    return {flush ? Flush : High_Card, key};
  }
  if (counts[key[0]] == 4)
    return {Four_Of_A_Kind, key};
  if (counts[key[0]] == 3)
    return {n == 2 ? Full_House : Three_Of_A_Kind, key};
  return {n == 3 ? Two_Pair : One_Pair, key};
}
} // namespace
HandResult eval5(vector<Cards> x) {
  validate(x, 5);
  return score(x);
}
HandResult eval7(const vector<Cards> &hole, const vector<Cards> &open) {
  if (hole.size() != 2)
    throw invalid_argument("Expected two hole cards");
  auto seven = hole;
  seven.insert(seven.end(), open.begin(), open.end());
  validate(seven, 7);
  HandResult best{};
  vector<Cards> five;
  five.reserve(5);
  // Each choice of two omitted cards produces one of 21 candidate hands.
  for (int a = 0; a < 6; ++a)
    for (int b = a + 1; b < 7; ++b) {
      five.clear();
      for (int k = 0; k < 7; ++k)
        if (k != a && k != b)
          five.push_back(seven[k]);
      best = max(best, score(five));
    }
  return best;
}
Showdown showdown(const vector<Cards> &p, const vector<Cards> &d,
                  const vector<Cards> &o) {
  auto all = p;
  all.insert(all.end(), d.begin(), d.end());
  all.insert(all.end(), o.begin(), o.end());
  validate(all, 9);
  auto a = eval7(p, o), b = eval7(d, o);
  return {a, b, (b < a) - (a < b)};
}
int evaluateAll(const vector<Cards> &p, const vector<Cards> &d,
                const vector<Cards> &o) {
  return showdown(p, d, o).winner;
}
string handName(HandRank rank) {
  static const array<string, 10> names = {
      "High card",      "One pair",   "Two pair",   "Three of a kind",
      "Straight",       "Flush",      "Full house", "Four of a kind",
      "Straight flush", "Royal flush"};
  return names.at(rank);
}
