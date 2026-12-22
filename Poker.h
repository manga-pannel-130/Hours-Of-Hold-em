#ifndef POKER_H
#define POKER_H
#include <iostream>
#include <utility>
#include <vector>
#include <cstdint>
#include "duthomhas/csprng.hpp"

using namespace std;

class Cards {
  private:
    int val;
    string shape;
  public:
    int setVal(int a) {
      val = a;
      return 0;
    }
    string setShape(string b) {
      shape = b;
      return "";
    }
    int getVal() const {
      return val;
    }
    string getShape() const {
      return shape;
    }

};

vector<Cards> CardGenerator();
uint64_t RandomInt(uint64_t s, duthomhas::csprng& rng);
void Shuffler(vector<Cards>& deck, duthomhas::csprng& rng);

#endif
