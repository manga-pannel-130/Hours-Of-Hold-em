#include <iostream>
#include "Poker.h"
using namespace std;

uint64_t RandomInt(uint64_t s, duthomhas::csprng& rng) {
  uint64_t x = rng();
  __uint128_t m = static_cast<__uint128_t>(x) * static_cast<__uint128_t>(s);
  uint64_t l = static_cast<uint64_t>(m);
  if (l<s) {
    uint64_t t = (-s) % s;
    while(l < t) {
      x = rng();
      m = static_cast<__uint128_t>(x)*static_cast<__uint128_t>(s);
      l = static_cast<uint64_t>(m);
    }
  }
  return static_cast<uint64_t>(m >> 64);
}

void Shuffler(vector<Cards>& deck, duthomhas::csprng& rng) {
  for(size_t i = deck.size() - 1;i>0;--i) {
    uint64_t r = RandomInt(i+1,rng);
    swap(deck[i],deck[r]);
  }
}


