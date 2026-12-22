#pragma once
#include "Evaluator.h"
#include <algorithm>
struct Game {
  duthomhas::csprng rng;
  vector<Cards> player, dealer, board;
  int cash = 1000, cpu = 1000, pot = 0, due = 0, street = -1, visible = 0,
      oldVisible = 0, rival = 0;
  int paid = 0, won = 0, hand = 0;
  bool fold = false;
  Showdown result{};
  string message;
  int limit() const { return min(cash, cpu); }
  void match(int amount) {
    cash -= amount;
    cpu -= amount;
    pot += 2 * amount;
  }
  void finish(int outcome, bool folded) {
    fold = folded;
    won = outcome;
    street = 4;
    paid = pot;
    cash += won > 0 ? pot : won == 0 ? pot / 2 : 0;
    cpu += won < 0 ? pot : won == 0 ? pot / 2 : 0;
    pot = due = 0;
  }
  void next() {
    if (++street == 4 || !limit()) {
      visible = 5;
      result = showdown(player, dealer, board);
      finish(result.winner, false);
    } else
      visible = street + 2;
  }
  void deal() {
    if (!limit()) {
      cash = cpu = 1000;
      hand = 0;
    }
    auto deck = CardGenerator();
    Shuffler(deck, rng);
    player = {deck[0], deck[2]};
    dealer = {deck[1], deck[3]};
    board.assign(deck.begin() + 4, deck.begin() + 9);
    street = visible = oldVisible = due = paid = won = 0;
    fold = false;
    message = "Antes posted";
    ++hand;
    match(min(25, limit()));
    if (!limit())
      next();
  }
  // Only the rival's cards and public information may influence a decision.
  bool strong() const {
    if (!visible)
      return dealer[0].getVal() == dealer[1].getVal() ||
             dealer[0].getVal() + dealer[1].getVal() >= 21;
    for (auto &c : dealer)
      for (int i = 0; i < visible; i++)
        if (c.getVal() == board[i].getVal())
          return true;
    return dealer[0].getVal() == dealer[1].getVal();
  }
  void act(int id) {
    if (street < 0 || street == 4)
      return;
    oldVisible = visible;
    if (id == 0) {
      message = "You folded";
      finish(-1, true);
      return;
    }
    if (due) {
      if (id != 1)
        return;
      cash -= due;
      pot += due;
      due = 0;
      message = "You called";
      next();
      return;
    }
    int roll = RandomInt(100, rng);
    if (id == 1) {
      if (roll < (strong() ? 60 : 15) + rival * 8) {
        due = min(50, limit());
        cpu -= due;
        pot += due;
        message = "Bet $" + to_string(due);
        return;
      }
      message = "Both checked";
    } else {
      int amount = id == 3 ? limit() : min(100, limit());
      if (!strong() && roll < (id == 3 ? 55 : 25) - rival * 6) {
        message = "Opponent folded";
        finish(1, true);
        return;
      }
      match(amount);
      message = "Called $" + to_string(amount);
    }
    next();
  }
};
