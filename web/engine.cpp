// Freestanding C++17. No browser or drawing dependencies.
#define API(n) extern "C" __attribute__((export_name(#n))) int n
int min(int x, int y) { return x < y ? x : y; }
int max(int x, int y) { return x > y ? x : y; }
struct Seat {
  int chips, bet, in, fold, acted, a, b, award, score, mask, id, last;
};
struct Game {
  int n, sb, bb, level, button, actor, hand, visible, price, step, done, shown,
      total;
  unsigned rng;
  int board[5];
  Seat p[6];
  int previousBig;
};
Game &state() { return *reinterpret_cast<Game *>(8192); }
#define g state()
int randomN(int n) {
  unsigned &x = g.rng;
  unsigned limit = 0u - unsigned(n);
  limit %= n;
  do {
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
  } while (x < limit);
  return x % n;
}
// Category in the high bits, followed by five 4-bit ranks in tiebreak order.
int score5(int a, int b, int c, int d, int e) {
  int cards[5] = {a, b, c, d, e};
  int counts[15] = {};
  bool flush = true;
  for (int x : cards) {
    counts[x % 13 + 2]++;
    flush &= x / 13 == a / 13;
  }
  int key = 0, n = 0, top = 0, low = 15, largest = 0;
  for (int m = 4; m; m--)
    for (int v = 14; v >= 2; v--)
      if (counts[v] == m) {
        if (!n) {
          top = v;
          largest = m;
        }
        low = v;
        key |= v << (16 - 4 * n++);
      }
  if (n == 5) {
    int high = top - low == 4 ? top : key == 0xe5432 ? 5 : 0;
    if (high)
      return ((flush ? (high == 14 ? 9 : 8) : 4) << 20) | (high << 16);
    return (flush ? 5 << 20 : 0) | key;
  }
  return ((largest == 4   ? 7
           : largest == 3 ? (n == 2 ? 6 : 3)
           : n == 3       ? 2
                          : 1)
          << 20) |
         key;
}
int best(int a, int b, const int *board, int &mask) {
  int c[7] = {a, b, board[0], board[1], board[2], board[3], board[4]}, best = 0;
  for (int i = 0; i < 6; i++)
    for (int j = i + 1; j < 7; j++) {
      int h[5], k = 0;
      for (int t = 0; t < 7; t++)
        if (t != i && t != j)
          h[k++] = c[t];
      int v = score5(h[0], h[1], h[2], h[3], h[4]);
      if (v > best) {
        best = v;
        mask = 127 ^ (1 << i) ^ (1 << j);
      }
    }
  return best;
}
int next(int i) {
  do {
    i = (i + 1) % g.n;
  } while (!g.p[i].chips);
  return i;
}
void post(int i, int amount) {
  auto &s = g.p[i];
  amount = min(amount, s.chips);
  s.chips -= amount;
  s.bet += amount;
  s.in += amount;
  g.total += amount;
}
void settle(bool show) {
  // Return any unmatched portion before awarding contested pots.
  for (int i = 0; i < g.n; i++) {
    int other = 0;
    for (int j = 0; j < g.n; j++)
      if (j != i)
        other = max(other, g.p[j].in);
    auto &s = g.p[i];
    if (s.in > other) {
      int back = s.in - other;
      s.in = other;
      s.chips += back;
      g.total -= back;
    }
  }
  g.done = 1;
  g.shown = show;
  g.actor = -1;
  for (int i = 0; i < g.n; i++) {
    auto &s = g.p[i];
    if (!s.fold)
      s.score = show ? best(s.a, s.b, g.board, s.mask) : 1;
  }
  // Split each contribution layer among its eligible winners, odd chips
  // clockwise.
  int prev = 0;
  while (true) {
    int cap = 0;
    for (int i = 0; i < g.n; i++) {
      int v = g.p[i].in;
      if (v > prev && (!cap || v < cap))
        cap = v;
    }
    if (!cap)
      break;
    int win = 0, num = 0, pot = 0;
    for (int i = 0; i < g.n; i++) {
      auto &s = g.p[i];
      if (s.in < cap)
        continue;
      pot += cap - prev;
      if (s.score > win) {
        win = s.score;
        num = 0;
      }
      if (s.score == win)
        num++;
    }
    int odd = pot % num;
    for (int i = 1; i <= g.n; i++) {
      auto &s = g.p[(g.button + i) % g.n];
      if (s.in < cap || s.score != win)
        continue;
      int amount = pot / num + (odd-- > 0);
      s.chips += amount;
      if (win)
        s.award += amount;
    }
    prev = cap;
  }
}
void advance(int from) {
  for (;;) {
    int live = 0, active = 0;
    for (int i = 0; i < g.n; i++)
      if (!g.p[i].fold) {
        live++;
        active += g.p[i].chips > 0;
      }
    if (live == 1) {
      settle(false);
      return;
    }
    for (int k = 1; k <= g.n; k++) {
      int i = (from + k) % g.n;
      auto &s = g.p[i];
      if (!s.fold && s.chips &&
          (s.bet < g.price || (active > 1 && s.acted < 0))) {
        g.actor = i;
        return;
      }
    }
    if (g.visible == 5 || active < 2) {
      g.visible = 5;
      settle(true);
      return;
    }
    g.visible = g.visible ? g.visible + 1 : 3;
    g.price = 0;
    g.step = g.bb;
    from = g.button;
    for (int i = 0; i < g.n; i++) {
      auto &s = g.p[i];
      s.bet = 0;
      s.acted = -1;
      if (s.chips && !s.fold)
        s.last = 0;
    }
  }
}
API(deal)() {
  if (!g.done || !g.p[0].chips)
    return 0;
  int alive = 0;
  for (int i = 0; i < g.n; i++)
    alive += g.p[i].chips > 0;
  if (alive < 2)
    return 0;
  // In heads-up the button posts the small blind. Rotate from the last big
  // blind.
  g.button = alive == 2 && g.hand ? next(next(g.previousBig)) : next(g.button);
  g.hand++;
  g.visible = g.done = g.shown = g.total = 0;
  g.price = g.step = g.bb;
  int deck[52];
  for (int i = 0; i < 52; i++)
    deck[i] = i;
  for (int i = 51; i > 0; i--) {
    int j = randomN(i + 1), a = deck[i];
    deck[i] = deck[j];
    deck[j] = a;
  }
  for (int i = 0; i < g.n; i++) {
    auto &s = g.p[i];
    s = {s.chips, 0, 0, !s.chips, -1, deck[i], deck[g.n + i], 0, 0, 0, s.id, 0};
  }
  for (int i = 0; i < 5; i++)
    g.board[i] = deck[2 * g.n + i];
  int small = alive == 2 ? g.button : next(g.button), big = next(small);
  g.previousBig = big;
  post(small, g.sb);
  post(big, g.bb);
  advance(big);
  return 1;
}
API(start)(int n, int sb, int bb, int chips, int level, unsigned seed) {
  if ((n != 2 && n != 6) || sb <= 0 || bb < sb || chips < bb ||
      chips > 10000000 || level < 1 || level > 10)
    return 0;
  g.n = n;
  g.sb = sb;
  g.bb = bb;
  g.level = level;
  g.rng = seed ? seed : 7;
  g.hand = 0;
  g.button = n - 1;
  g.done = 1;
  int ids[10];
  for (int i = 0; i < 10; i++)
    ids[i] = i;
  for (int i = 0; i < n; i++) {
    g.p[i].chips = chips;
    int j = i ? randomN(11 - i) : 0;
    g.p[i].id = i == 0 ? -1 : n == 2 ? level - 1 : ids[j];
    if (i)
      ids[j] = ids[10 - i];
  }
  return deal();
}
API(maximum)() {
  if (g.done)
    return 0;
  auto &s = g.p[g.actor];
  if (s.acted >= 0 && g.price - s.acted < g.step)
    return 0;
  int other = 0;
  for (int i = 0; i < g.n; i++)
    if (i != g.actor && !g.p[i].fold)
      other = max(other, g.p[i].chips + g.p[i].bet);
  return other > g.price && s.chips + s.bet > g.price ? s.chips + s.bet : 0;
}
API(minimum)() { return min(maximum(), g.price + g.step); }
// Negative folds, zero checks/calls, positive raises to a street total.
API(act)(int target) {
  if (g.done)
    return 0;
  int i = g.actor;
  auto &s = g.p[i];
  if (target < 0) {
    s.fold = 1;
    s.last = 1;
  } else if (target == 0) {
    s.last = g.price > s.bet ? 3 : 2;
    post(i, g.price - s.bet);
  } else {
    if (target > maximum() || target < minimum())
      return 0;
    g.step = max(g.step, target - g.price);
    g.price = target;
    post(i, target - s.bet);
    s.last = 4;
  }
  s.acted = g.price;
  advance(i);
  return 1;
}
// Sample unknown cards from scratch. Neither human cards nor future board enter
// the pool filter.
API(bot)() {
  if (g.done || g.actor <= 0)
    return 0;
  auto &s = g.p[g.actor];
  int others = 0;
  for (int i = 0; i < g.n; i++)
    if (i != g.actor && !g.p[i].fold)
      others++;
  int pool[52], n = 0;
  for (int c = 0; c < 52; c++) {
    bool ok = c != s.a && c != s.b;
    for (int j = 0; j < g.visible; j++)
      ok &= g.board[j] != c;
    if (ok)
      pool[n++] = c;
  }
  int trials = 10 + g.level * g.level * 3, points = 0;
  for (int t = 0; t < trials; t++) {
    int board[5], k = 0, mask = 0;
    for (int j = 0; j < 5 - g.visible + others * 2; j++) {
      int h = j + randomN(n - j), v = pool[h];
      pool[h] = pool[j];
      pool[j] = v;
    }
    for (int j = 0; j < 5; j++)
      board[j] = j < g.visible ? g.board[j] : pool[k++];
    int mine = best(s.a, s.b, board, mask), ties = 1;
    for (int j = 0; j < others; j++) {
      int them = best(pool[k], pool[k + 1], board, mask);
      k += 2;
      if (them > mine) {
        ties = 0;
        break;
      }
      ties += them == mine;
    }
    if (ties)
      points += 600 / ties;
  }
  int equity = points / (6 * trials) + (randomN(9) - 4) * (10 - g.level);
  int cost = min(g.price - s.bet, s.chips),
      odds = 100 * cost / (g.total + cost);
  int aggression = 20 + (s.id * 37) % 65, bluff = 3 + (s.id * 13) % 14;
  if (maximum() &&
      ((equity > 100 / (others + 1) + 10 && randomN(100) < aggression) ||
       randomN(100) < bluff))
    return act(min(
        maximum(),
        max(minimum(), g.price + (g.total + cost) * (35 + s.id * 7) / 100)));
  return act(cost && equity < odds + (s.id % 5 - 2) * 3 ? -1 : 0);
}
API(ptr)() { return 8192; }
API(testScore)(int a, int b, int c, int d, int e) {
  return score5(a, b, c, d, e);
}
