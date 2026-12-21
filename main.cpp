#include <iostream>
#include "Poker.h"
using namespace std;

void Deal (vector<Cards>& deck, vector<Cards>& Player, vector<Cards>& Dealer, vector<Cards>& Open) {
  int top = 0;
  for (int i = 0; i<2;i++) {
    Player[i].setVal(deck[top].getVal());
    Player[i].setShape(deck[top].getShape());
    top++;
    Dealer[i].setVal(deck[top].getVal());
    Dealer[i].setShape(deck[top].getShape());
    top++;
  }
  for (int i = 0; i<5;i++) {
    Open[i].setVal(deck[top].getVal());
    Open[i].setShape(deck[top].getShape());
    top++;
  }
}

int main() {

  //Generate a deck of cards
  vector<Cards> deck = CardGenerator();

  //Shuffle the cards without any bias
  duthomhas::csprng rng;
  Shuffler(deck,rng);

  //Game Logic
  vector<Cards> Player(2);
  vector<Cards> Dealer(2);
  vector<Cards> Open(5);
  Deal(deck,Player,Dealer,Open);

  for(int i = 0;i<2;i++) {
    cout<<Player[i].getVal();
    cout<<"\t"<<Player[i].getShape()<<endl;

    cout<<Dealer[i].getVal();
    cout<<"\t"<<Dealer[i].getShape()<<endl;
  }

  for(int i = 0;i<5;i++) {
    cout<<Open[i].getVal();
    cout<<"\t"<<Open[i].getShape()<<endl;
  }

  return 0;
}
