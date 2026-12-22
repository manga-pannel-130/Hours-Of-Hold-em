# PokerMaster
From the project root run `make run` with C++17, SDL2, Cairo and pkg-config. Esc closes the game. Use `make test` for category totals, regression tests, 5,000 simulated hands and a virtual-display run.

This is a simplified heads-up Hold’em game. Each stack starts with 1,000 play chips. Both players ante 25 (or the smaller stack). The human opens each street. Check to let the computer check or bet 50. You may call or fold to that bet. If you bet 100 or go all in, the opponent calls or folds. Bets are capped at the smaller available stack. There are no blinds, raises or side pots. The D token alternates as a visual marker. A new match resets the stacks. Opponents use different thresholds with the same basic heuristic.

## How the hand evaluator works
1. Keep getVal() and getShape() const so scoring can read const Cards. Validate card count, rank, suit and uniqueness before indexing.
2. In Evaluator.cpp, count ranks. Visit counts 4 down to 1 and ranks Ace down to 2. Filling the five slots once per distinct rank puts groups and kickers in priority order. Two pairs A A 8 8 J produce [14,8,11,0,0]. A full house 3 3 3 K K produces [3,13,0,0,0].
3. With five distinct ranks, test for a run and handle A 5 4 3 2 as five high. For a straight or straight flush only the high card matters. For flushes and high cards compare all five ranks.
4. eval7 skips each pair of positions in turn. The best of 21 scores wins, even when all five cards are community cards. HandResult compares the category first and the array lexicographically second. Suits never break a tie.
5. showdown(player, dealer, board) returns both scores and winner. evaluateAll returns just +1, -1 or 0. Game::next calls showdown at the river or after a matched all-in. A fold skips evaluation. Game::finish awards chips exactly once. The SDL draw loop reads the result without paying again.
