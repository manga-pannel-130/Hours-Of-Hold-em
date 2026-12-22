#pragma once
#include "Poker.h"
#include <array>
enum HandRank {
  High_Card,
  One_Pair,
  Two_Pair,
  Three_Of_A_Kind,
  Straight,
  Flush,
  Full_House,
  Four_Of_A_Kind,
  Straight_Flush,
  Royal_Flush
};
struct HandResult {
  HandRank rank{};
  array<int, 5> tieBreakers{};
  bool operator<(const HandResult &other) const {
    return rank != other.rank ? rank < other.rank
                              : tieBreakers < other.tieBreakers;
  }
};
HandResult eval5(vector<Cards> x);
HandResult eval7(const vector<Cards> &hole, const vector<Cards> &open);
string handName(HandRank r);
struct Showdown {
  HandResult player, dealer;
  int winner;
};
Showdown showdown(const vector<Cards> &player, const vector<Cards> &dealer,
                  const vector<Cards> &open);
int evaluateAll(const vector<Cards> &player, const vector<Cards> &dealer,
                const vector<Cards> &open);
