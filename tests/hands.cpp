#include "Evaluator.h"
#include "Game.h"
#include <cassert>
int main() {
  auto d = CardGenerator();
  array<int, 10> counts{};
  for (int a = 0; a < 48; a++)
    for (int b = a + 1; b < 49; b++)
      for (int c = b + 1; c < 50; c++)
        for (int e = c + 1; e < 51; e++)
          for (int f = e + 1; f < 52; f++)
            ++counts[eval5({d[a], d[b], d[c], d[e], d[f]}).rank];
  assert((counts == array<int, 10>{1302540, 1098240, 123552, 54912, 10200, 5108,
                                   3744, 624, 36, 4}));
  assert(eval5({d[12], d[0], d[1], d[2], d[3]}).tieBreakers[0] == 5);
  assert(evaluateAll({d[0], d[1]}, {d[2], d[3]},
                     {d[8], d[9], d[10], d[11], d[12]}) == 0);
  assert(evaluateAll({d[12], d[25]}, {d[11], d[24]},
                     {d[38], d[37], d[0], d[13], d[4]}) == 1);
  assert(eval5({d[0], d[13], d[12], d[11], d[7]}) <
         eval5({d[0], d[13], d[12], d[11], d[8]}));
  try {
    eval7({d[0], d[0]}, {d[1], d[2], d[3], d[4], d[5]});
    assert(false);
  } catch (const invalid_argument &) {
  }
  Game game;
  for (int n = 0; n < 5000; n++) {
    game.rival = n % 3;
    game.deal();
    int steps = 0;
    while (game.street < 4) {
      assert(++steps <= 8);
      game.act(game.due ? 1
                        : (n % 7 == 0   ? 0
                           : n % 5 == 0 ? 3
                           : n % 3 == 0 ? 2
                                        : 1));
      assert(game.cash >= 0 && game.cpu >= 0 &&
             game.cash + game.cpu + game.pot == 2000);
    }
    assert(game.pot == 0 && game.cash + game.cpu == 2000);
    if (!game.fold)
      assert(game.won == evaluateAll(game.player, game.dealer, game.board));
  }
  cout << "All 2,598,960 hands and edge cases passed\n";
}
