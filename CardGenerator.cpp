#include<iostream>
#include "Poker.h"
using namespace std;

vector<Cards> CardGenerator() {
  vector<Cards> C(52);
  for(int i = 0;i<13;i++) {
    C[i].setVal(i+2);
    C[i].setShape("Spade");
    C[i+13].setVal(i+2);
    C[i+13].setShape("Diamond");
    C[i+26].setVal(i+2);
    C[i+26].setShape("Club");
    C[i+39].setVal(i+2);
    C[i+39].setShape("Heart");
  }

  return C;
}

