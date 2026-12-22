#include "Game.h"
#include <SDL.h>
#include <algorithm>
#include <cairo.h>
#include <chrono>
#include <cmath>
#include <iostream>
#include <map>
#include <string>
using namespace std;
cairo_t *cr;
map<string, cairo_surface_t *> textures;
string root = "PokerArt/";
double now() {
  return chrono::duration<double>(
             chrono::steady_clock::now().time_since_epoch())
      .count();
}
double start = now(), mx = -1, my = -1;
double ease(double t) { return .5 - .5 * cos(M_PI * clamp(t, 0., 1.)); }
void pic(string name, double x, double y, double w, double h, double angle = 0,
         int cell = -1) {
  auto &p = textures[name];
  if (!p) {
    string file =
        (name.find('/') != string::npos ? root : "PokerArt/PokerMaster/") +
        name + ".png";
    p = cairo_image_surface_create_from_png(file.c_str());
    if (cairo_surface_status(p)) {
      cerr << "Missing " << file << endl;
      exit(1);
    }
  }
  double a = cairo_image_surface_get_width(p),
         b = cairo_image_surface_get_height(p);
  cairo_save(cr);
  cairo_translate(cr, x, y);
  cairo_rotate(cr, angle);
  cairo_scale(cr, w / (cell < 0 ? a : 418), h / (cell < 0 ? b : 418));
  if (cell >= 0) {
    cairo_rectangle(cr, -207, -206, 414, 412);
    cairo_clip(cr);
    cairo_set_source_surface(cr, p, -209 - 418 * (cell % 3),
                             -209 - 418 * (cell / 3));
  } else
    cairo_set_source_surface(cr, p, -a / 2, -b / 2);
  cairo_paint(cr);
  cairo_restore(cr);
}
void text(string s, double x, double y, int size, bool gold = false) {
  cairo_select_font_face(cr, "DejaVu Sans", CAIRO_FONT_SLANT_NORMAL,
                         CAIRO_FONT_WEIGHT_BOLD);
  cairo_set_font_size(cr, size);
  cairo_text_extents_t e;
  cairo_text_extents(cr, s.c_str(), &e);
  cairo_move_to(cr, x - e.width / 2 - e.x_bearing,
                y - e.height / 2 - e.y_bearing);
  cairo_set_source_rgb(cr, 1, gold ? .75 : .93, gold ? .33 : .78);
  cairo_show_text(cr, s.c_str());
}
int hover = -1;
void button(int id, string s, int x, int y, int w) {
  bool hit = abs(mx - x) < w / 2 && abs(my - y) < 27;
  if (hit)
    hover = id;
  pic(hit || id == 0 ? "hot" : "button", x, y - hit * 3, w, 59);
  text(s, x, y - 3 - hit * 3, 18);
}
Game g;
string names[] = {"Felix", "Cleo", "Baron"};
double lockTime = 0;
bool dealing = false;
void change(int id) {
  if (id < 0)
    return;
  hover = -1;
  if (id == 7) {
    g.rival = (g.rival + 1) % 3;
    start = now();
    return;
  }
  if (id == 8) {
    g.street = -1;
    g.cash = g.cpu = 1000;
    g.hand = g.pot = g.due = 0;
    start = now();
    return;
  }
  dealing = id == 6;
  if (dealing)
    g.deal();
  else
    g.act(id);
  start = now();
  lockTime = (dealing ? 1.05 : .38) + .145 * (g.visible - g.oldVisible) + .29;
  if (g.street == 4)
    lockTime += .85;
}
string face(const Cards &c) {
  return "png/" + c.getShape() + "_" + to_string(c.getVal());
}
void draw(double t) {
  hover = -1;
  pic("room", 640, 360, 1280, 720);
  if (g.street < 0) {
    pic("logo", 640, 133, 750, 203);
    for (int i = -1; i <= 1; i++) {
      int idx = (g.rival + i + 3) % 3;
      double u = ease(t / .36), s = (i ? 215 : 306) * (.88 + .12 * u);
      pic("cast", 640 + i * (250 + 95 * (1 - u)), 522 - s / 2, s, s, i * .055,
          idx * 3);
    }
    pic("panel", 640, 524, 310, 65);
    text(names[g.rival], 640, 521, 24, true);
    button(7, "Switch rival", 517, 612, 222);
    button(6, "Play", 763, 612, 222);
    text("HEADS-UP    /    $25 ANTE    /    PLAY CHIPS", 640, 683, 15);
    return;
  }
  bool end = g.street == 4;
  double flight = dealing ? 1.05 : .38;
  double reveal = flight + .145 * (g.visible - g.oldVisible) + .29;
  double pay = end ? ease((t - reveal) / .67) : 0;
  int mood = end && t > reveal ? (g.won > 0 ? 2 : g.won < 0 ? 1 : 0) : 0;
  double bounce = mood ? sin(min(1., (t - reveal) * 2) * M_PI) : 0;
  pic("cast", 640, 120 - 22 * bounce, 230, 230,
      .09 * bounce * (mood == 1 ? 1 : -1), 3 * g.rival + mood);
  pic("png/table", 640, 471, 1050, 617);
  pic("logo", 150, 52, 275, 75);
  if (end && t > lockTime)
    button(8, "Main menu", 1150, 55, 179);
  pic("panel", 879, 159, 240, 55);
  text(names[g.rival] + "   $" + to_string(g.cpu), 879, 156, 19);
  pic("panel", 164, 615, 248, 66);
  text("You   $" + to_string(g.cash), 164, 612, 22);
  text("HAND  " + to_string(g.hand), 165, 668, 16, true);
  pic("chipD", g.hand % 2 ? 470 : 810, g.hand % 2 ? 244 : 518, 44, 45);
  for (int j = 0; j < 4; j++)
    pic("png/back", 358 + j, 332 - j * 2, 52, 73, -.14);
  auto card = [&](const Cards &c, double x, double y, double w, double delay,
                  bool fly, bool up, double rot) {
    double u = fly ? ease((t - delay) / .48) : 1;
    if (!u)
      return;
    double flip = up ? (fly ? ease((t - delay - .24) / .31) : 1) : 0;
    double arc = sin(M_PI * u);
    pic(flip > .5 ? face(c) : "png/back", 360 + (x - 360) * u,
        326 + (y - 326) * u - 90 * arc, w * max(.016, abs(cos(M_PI * flip))),
        w * 1.4, rot * u - .7 * (1 - u) + .3 * arc);
  };
  for (int i = 0; i < 2; i++) {
    card(g.player[i], 640 + (i ? 48 : -48), 519, 90, i * .3, dealing, true,
         i ? .065 : -.065);
    bool show = end && !g.fold;
    if (show && t > reveal - .25) {
      double u = ease((t - reveal + .25) / .36);
      pic(u > .5 ? face(g.dealer[i]) : "png/back", 640 + (i ? 36 : -36), 249,
          64 * max(.016, abs(cos(M_PI * u))), 90);
    } else
      card(g.dealer[i], 640 + (i ? 36 : -36), 249, 64, i * .3 + .15, dealing,
           false, 0);
  }
  for (int i = 0; i < g.visible; i++)
    card(g.board[i], 436 + i * 102, 380, 92,
         flight - .27 + .145 * (i - g.oldVisible), i >= g.oldVisible, true, 0);
  for (int i = 0; i < 8; i++) {
    double u = ease((t - i * .028) / .36);
    double target = g.won == 0 ? (i % 2 ? 1 : -1) : g.won;
    double y =
        405 - 6 * (i / 2) + (1 - u) * (i % 2 ? 154 : -154) + pay * target * 138;
    pic(i % 2 ? "chip25" : "chip5", 290 + 36 * (i % 2) + pay * 145, y, 42, 35,
        .45 * (1 - u));
  }
  pic("panel", 981, 380, 151, 62);
  text("Pot $" + to_string(end && pay < 1 ? g.paid : g.pot), 981, 377, 18,
       true);
  if (end && t > reveal) {
    string title = g.won == 0  ? "Split pot"
                   : g.won > 0 ? "You win"
                               : names[g.rival] + " wins";
    pic("panel", 640, 611, 651, 65);
    text(title + "   /   " +
             (g.fold ? g.message
                     : handName(g.won >= 0 ? g.result.player.rank
                                           : g.result.dealer.rank)),
         640, 608, 21, true);
    if (!g.fold) {
      text(handName(g.result.dealer.rank), 880, 201, 16);
      pic("panel", 990, 519, 231, 51);
      text(handName(g.result.player.rank), 990, 516, 16);
    }
    if (t > lockTime)
      button(6, g.limit() ? "Next hand" : "New match", 640, 676, 211);
    if (g.won > 0 && t < reveal + 1.6)
      for (int i = 0; i < 32; i++) {
        double z = (t - reveal) * .82 - i * .009;
        if (z <= 0 || z >= 1)
          continue;
        double x = 460 + z * (i % 2 ? 1 : -1) * (100 + i * 23),
               y = 540 - z * (850 + 19 * i) + 1050 * z * z;
        cairo_save(cr);
        cairo_translate(cr, x, y);
        cairo_rotate(cr, z * 7 + i);
        cairo_set_source_rgba(cr, 1, .78, .3, 1 - z);
        cairo_rectangle(cr, -5, -5, 10, 10);
        cairo_fill(cr);
        cairo_restore(cr);
      }
  } else if (!end) {
    const char *street[] = {"Pre-flop", "Flop", "Turn", "River"};
    pic("panel", 640, 610, 440, 54);
    text(string(street[g.street]) + "   /   " + g.message, 640, 607, 17, true);
    if (t > lockTime) {
      button(0, "Fold", 382, 667, 138);
      button(1, g.due ? "Call $" + to_string(g.due) : "Check", 560, 667, 180);
      if (!g.due) {
        if (g.limit() > 100)
          button(2, "Bet $100", 753, 667, 175);
        button(3, "All in $" + to_string(g.limit()), 964, 667, 202);
      }
    }
  }
}
int fail(const char *step) {
  cerr << step << ": " << SDL_GetError() << endl;
  return 1;
}
int main(int argc, char **argv) {
  bool test = argc == 2 && string(argv[1]) == "--test";
  cerr << "Starting PokerMaster..." << endl;
  if (SDL_Init(SDL_INIT_VIDEO) != 0)
    return fail("Video initialization");
  cerr << "Display driver: " << SDL_GetCurrentVideoDriver() << endl;
  auto w = SDL_CreateWindow("PokerMaster", SDL_WINDOWPOS_CENTERED,
                            SDL_WINDOWPOS_CENTERED, 960, 540,
                            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
  if (!w)
    return fail("Window creation");
  SDL_RaiseWindow(w);
  auto frame = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1280, 720);
  cr = cairo_create(frame);
  auto pixels = SDL_CreateRGBSurfaceWithFormatFrom(
      cairo_image_surface_get_data(frame), 1280, 720, 32,
      cairo_image_surface_get_stride(frame), SDL_PIXELFORMAT_ARGB8888);
  if (!pixels)
    return fail("Frame buffer");
  bool run = true;
  int f = 0;
  start = now();
  while (run) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_QUIT ||
          (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE))
        run = false;
      if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        change(hover);
        hover = -1;
      }
    }
    if (!run)
      break;
    int x, y, a, b;
    SDL_GetMouseState(&x, &y);
    SDL_GetWindowSize(w, &a, &b);
    double scale = min(a / 1280., b / 720.);
    if (scale <= 0) {
      SDL_Delay(30);
      continue;
    }
    mx = (x - a * .5) / scale + 640;
    my = (y - b * .5) / scale + 360;
    if (test && f > 0 && g.street != 4)
      change(f == 1 ? 6 : 1);
    draw(test ? 3. : now() - start);
    cairo_surface_flush(frame);
    if (test && std::getenv("PM_CAPTURE"))
      cairo_surface_write_to_png(
          frame, ("tests/frame" + to_string(f) + ".png").c_str());
    auto screen = SDL_GetWindowSurface(w);
    if (!screen)
      return fail("Window surface");
    double k = min(screen->w / 1280., screen->h / 720.);
    SDL_Rect dst{int((screen->w - 1280 * k) / 2),
                 int((screen->h - 720 * k) / 2), int(1280 * k), int(720 * k)};
    SDL_FillRect(screen, nullptr, 0);
    if (SDL_BlitScaled(pixels, nullptr, screen, &dst) ||
        SDL_UpdateWindowSurface(w))
      return fail("Present frame");
    if (!f)
      cerr << "First frame presented. Press Esc to exit." << endl;
    if (++f == 11 && test) {
      if (g.street != 4 || g.fold)
        return 2;
      cerr << "Showdown rendered." << endl;
      break;
    }
    SDL_Delay(12);
  }
  SDL_FreeSurface(pixels);
  cairo_destroy(cr);
  cairo_surface_destroy(frame);
  for (auto &kv : textures)
    cairo_surface_destroy(kv.second);
  SDL_DestroyWindow(w);
  SDL_Quit();
  return 0;
}
