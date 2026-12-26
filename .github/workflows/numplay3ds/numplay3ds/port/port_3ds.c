/* Nintendo 3DS backend (libctru).
 *
 * Screens. The game is 320x240. Games that use the stylus run on the bottom screen, which is exactly 320x240 and is
 * the touch screen; every other game runs on the top screen (400x240), centred with a 40 px border either side, and
 * the key map is shown on the screen that is free. Celeste's letterboxed picture is scaled up to fill the top screen
 * instead (NP_SCREEN_SCALED). Which, is chosen per app, while the program runs (port_set_app): a program with one app
 * is built with its choice as the start-up default (NP_START_SCREEN, NP_KEYMAP_NAME, NP_GAME_TITLE), and the NumPlay
 * launcher, which holds many apps, picks again every time it starts or ends one.
 *
 * Keys. The 3DS has fewer buttons than a NumWorks, so each kind of game gets its own layout (the table below). START
 * is always Home (save and quit); the D-pad and, unless the layout says otherwise, the Circle Pad are the arrows.
 */
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "port.h"
#include "scale_top.h"

/* Saves go to sdmc:/3ds/<NP_SAVE_DIR>/save.bin */
#ifndef NP_SAVE_DIR
#define NP_SAVE_DIR "NumPlay"
#endif
#define SAVE_PATH "sdmc:/3ds/" NP_SAVE_DIR "/save.bin"

/* what a program with a single app starts as (the NumPlay launcher: its home screen, on the touch screen) */
#ifndef NP_GAME_TITLE
#define NP_GAME_TITLE "NumPlay"
#endif
#ifndef NP_KEYMAP_NAME
#define NP_KEYMAP_NAME "DEFAULT"
#endif
#ifndef NP_START_SCREEN
#define NP_START_SCREEN NP_SCREEN_BOTTOM
#endif
#define BORDER ((400 - NP_W) / 2) /* the 320 px picture centred on the 400 px top screen */

/* NumWorks key numbers (eadk_key_t) used below */
enum {
  K_LEFT = 0, K_UP = 1, K_DOWN = 2, K_RIGHT = 3, K_OK = 4, K_BACK = 5, K_HOME = 6, K_SHIFT = 12, K_ALPHA = 13,
  K_XNT = 14, K_VAR = 15, K_TOOLBOX = 16, K_BACKSPACE = 17, K_LPAR = 33, K_RPAR = 34, K_MUL = 39, K_DIV = 40, K_0 = 48,
  K_1 = 42, K_2 = 43, K_3 = 44, K_4 = 36, K_5 = 37, K_6 = 38, K_7 = 30, K_8 = 31, K_9 = 32, K_PLUS = 45, K_MINUS = 46,
  K_EXE = 52
};

typedef struct {
  u32 button;
  int key;
} bind_t;

typedef struct {
  const char *name;
  const char *help; /* at most 40 columns a line: it may be on the bottom screen */
  const bind_t *binds;
  int nbinds;
  int stick[4]; /* what the Circle Pad presses: left, up, down, right */
  bool layers;  /* the NumPlay layout: hold L / R and A B X Y are digits */
} layout_t;

#define ARROWS {K_LEFT, K_UP, K_DOWN, K_RIGHT}
#define BINDS(...) (const bind_t[]){__VA_ARGS__}, (int)(sizeof((const bind_t[]){__VA_ARGS__}) / sizeof(bind_t))

static const layout_t layouts[] = {
    {"DEFAULT", /* NumPlay's own: the launcher and its small games, Plants vs. Zombies */
     "D-pad / Circle Pad  arrows\n"
     "A OK  B Back  X EXE  Y Backspace\n"
     "SELECT Toolbox  START Home (leave)\n"
     "ZL Shift  ZR Alpha (New 3DS)\n"
     "hold L: A B X Y = 1 2 3 4\n"
     "hold R: A B X Y = 5 6 7 8\n\n"
     "Stylus: Block Blast, Balatro and Plants\n"
     "vs. Zombies use the touch screen; in\n"
     "the menus, swipe = arrows, tap = OK.\n",
     BINDS({KEY_SELECT, K_TOOLBOX}, {KEY_ZL, K_SHIFT}, {KEY_ZR, K_ALPHA}), ARROWS, true},
    {"ACTION", /* Hollow Knight */
     "D-pad / Circle Pad  move, look, rest\n"
     "A jump  B attack  Y dash  X focus/cast\n"
     "R quick map   L inventory\n"
     "SELECT pause   START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_Y, K_SHIFT}, {KEY_X, K_ALPHA}, {KEY_R, K_VAR}, {KEY_L, K_TOOLBOX},
           {KEY_SELECT, K_BACKSPACE}),
     ARROWS, false},
    {"CELESTE",
     "D-pad / Circle Pad  move, aim the dash\n"
     "A jump  B dash/talk  R/Y grab, climb\n"
     "X EXE (menus)   SELECT pause\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_R, K_TOOLBOX}, {KEY_Y, K_TOOLBOX}, {KEY_X, K_EXE},
           {KEY_SELECT, K_BACKSPACE}),
     ARROWS, false},
    {"CHAMPION",
     "D-pad / Circle Pad  walk, play\n"
     "A or Y  OK: talk, doors, sport actions\n"
     "B  island: map   in a sport: pause\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_Y, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_EXE}), ARROWS, false},
    {"BUILDER", /* Final Earth 2, NumPowder: with the stylus */
     "D-pad / Circle Pad  move cursor or brush\n"
     "A OK   B Back   X toolbox   Y var (menu)\n"
     "L shift (hold)   R alpha (pause)\n"
     "SELECT backspace   ZL minus   ZR plus\n"
     "(ZL / ZR: New 3DS)   START save and quit\n\n"
     "Stylus: touch the play field to point or draw;\n"
     "drag the empty view to scroll (Final Earth 2).\n"
     "In menus and windows: swipe = arrows, tap = OK.\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_TOOLBOX}, {KEY_Y, K_VAR}, {KEY_L, K_SHIFT}, {KEY_R, K_ALPHA},
           {KEY_SELECT, K_BACKSPACE}, {KEY_ZL, K_MINUS}, {KEY_ZR, K_PLUS}),
     ARROWS, false},
    {"ARCADE", /* the many games that use the arrows, OK and Back (and Shift) */
     "D-pad / Circle Pad  arrows\n"
     "A OK   X EXE   Y Shift\n"
     "B Back (pause, back)\n"
     "SELECT backspace   START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_EXE}, {KEY_Y, K_SHIFT}, {KEY_SELECT, K_BACKSPACE}), ARROWS, false},
    {"UNDERTALE",
     "D-pad / Circle Pad  walk, move the SOUL\n"
     "A OK (Z: talk, confirm)\n"
     "B Back (X: cancel, skip text)\n"
     "Y menu (C: items, stats, phone)\n"
     "X EXE   SELECT backspace\n"
     "START keep the moment and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_EXE}, {KEY_Y, K_TOOLBOX}, {KEY_SELECT, K_BACKSPACE}), ARROWS, false},
    {"SUBWAY",
     "D-pad / Circle Pad  change track, jump,\n"
     "                    roll\n"
     "A hoverboard / choose   B pause, back\n"
     "X headstart (1)   Y score booster (3)\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_1}, {KEY_Y, K_3}, {KEY_SELECT, K_BACKSPACE}), ARROWS, false},
    {"FNAF",
     "D-pad Left/Right  look left, right\n"
     "A monitor up/down (OK)   B pause\n"
     "L left door (7)    R right door (9)\n"
     "X left light (1)   Y right light (3)\n"
     "Up/Down/arrows: cameras on the monitor\n"
     "SELECT mute the call (0)\n"
     "START keep the night and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_L, K_7}, {KEY_R, K_9}, {KEY_X, K_1}, {KEY_Y, K_3}, {KEY_SELECT, K_0}),
     ARROWS, false},
    {"FNAF2",
     "D-pad Left/Right  look left, right\n"
     "A monitor up/down (OK)   B pause\n"
     "X flashlight (5, hold)   Y Freddy mask (2)\n"
     "L left vent light (7)  R right vent (9)\n"
     "Left/Right on the monitor: cameras\n"
     "SELECT camera 10 (0)   START save, quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_5}, {KEY_Y, K_2}, {KEY_L, K_7}, {KEY_R, K_9}, {KEY_SELECT, K_0}),
     ARROWS, false},
    {"DOOM",
     "D-pad / Circle Pad  move, turn\n"
     "A fire    B use (doors, switches)\n"
     "X next weapon   Y previous weapon\n"
     "L strafe left   R strafe right\n"
     "ZL run (hold)   ZR automap (New 3DS)\n"
     "SELECT menu / pause\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_RPAR}, {KEY_Y, K_LPAR}, {KEY_L, K_XNT}, {KEY_R, K_VAR},
           {KEY_ZL, K_ALPHA}, {KEY_ZR, K_TOOLBOX}, {KEY_SELECT, K_EXE}),
     ARROWS, false},
    {"ISAAC",
     "D-pad  walk (and menus)\n"
     "Circle Pad  cry tears\n"
     "A use item   B pause   X bomb\n"
     "Y pill / card   L bomb   R use item\n"
     "SELECT hold: see the map\n"
     "START keep the run and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_9}, {KEY_Y, K_1}, {KEY_L, K_SHIFT}, {KEY_R, K_ALPHA},
           {KEY_SELECT, K_TOOLBOX}),
     {K_4, K_8, K_2, K_6}, false}, /* the Circle Pad is the tears */
    {"FNF",
     "Notes: D-pad, or the face buttons:\n"
     "   X up   Y left   B down   A right\n"
     "L OK (choose)   R shift (freeplay)\n"
     "SELECT Back (pause)\n"
     "START save and quit\n",
     BINDS({KEY_X, K_LPAR}, {KEY_Y, K_7}, {KEY_B, K_8}, {KEY_A, K_RPAR}, {KEY_L, K_OK}, {KEY_R, K_SHIFT},
           {KEY_SELECT, K_BACK}),
     ARROWS, false},
    {"COOKIE", /* Cookie Clicker: with the stylus */
     "Stylus: tap the cookie, the store, the\n"
     "buttons; swipe + tap in other menus.\n\n"
     "A OK (click)   B Back (menu)   X EXE\n"
     "Y var (pop wrinkler)   L divide\n"
     "R multiply (1/10/100)   ZL shift\n"
     "ZR alpha   SELECT toolbox (stats)\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_EXE}, {KEY_Y, K_VAR}, {KEY_L, K_DIV}, {KEY_R, K_MUL},
           {KEY_ZL, K_SHIFT}, {KEY_ZR, K_ALPHA}, {KEY_SELECT, K_TOOLBOX}),
     ARROWS, false},
    {"RACE_TURBO",
     "D-pad / Circle Pad  steer\n"
     "A accelerate   B brake\n"
     "Y or X nitro (OK / EXE)\n"
     "L gear down   R gear up (manual gearbox)\n"
     "SELECT Back (pause)   START save and quit\n"
     "In menus: D-pad Up/Down, Y = OK\n",
     BINDS({KEY_A, K_UP}, {KEY_B, K_DOWN}, {KEY_Y, K_OK}, {KEY_X, K_EXE}, {KEY_L, K_MINUS}, {KEY_R, K_PLUS},
           {KEY_SELECT, K_BACK}),
     ARROWS, false},
    {"RACE_POLY",
     "D-pad / Circle Pad  steer\n"
     "A accelerate   B brake, then reverse\n"
     "Y back to the last checkpoint (OK)\n"
     "X start the run over (backspace)\n"
     "L camera: behind the car / cockpit\n"
     "SELECT Back (pause)   START save, quit\n"
     "In menus: D-pad Up/Down, Y = OK\n",
     BINDS({KEY_A, K_UP}, {KEY_B, K_DOWN}, {KEY_Y, K_OK}, {KEY_X, K_BACKSPACE}, {KEY_L, K_TOOLBOX}, {KEY_R, K_EXE},
           {KEY_SELECT, K_BACK}),
     ARROWS, false},
    {"TEMPLE",
     "D-pad / Circle Pad  turn, jump, slide\n"
     "A wings (OK)   B Back (pause)\n"
     "L lean left (4)   R lean right (6)\n"
     "X head start (1)   Y mega head start (3)\n"
     "SELECT backspace (pause)\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_L, K_4}, {KEY_R, K_6}, {KEY_X, K_1}, {KEY_Y, K_3},
           {KEY_SELECT, K_BACKSPACE}),
     ARROWS, false},
    {"CARDS", /* Clash Royale */
     "D-pad / Circle Pad  move the cursor\n"
     "A OK (put the card there)   B Back\n"
     "X card 1   Y card 2   L card 3   R card 4\n"
     "SELECT backspace\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_1}, {KEY_Y, K_2}, {KEY_L, K_3}, {KEY_R, K_4},
           {KEY_SELECT, K_BACKSPACE}),
     ARROWS, false},
    {"WORLD", /* FNaF World */
     "D-pad / Circle Pad  walk, choose\n"
     "A OK   B Back (menu)\n"
     "X attack 1   Y attack 2   L attack 3\n"
     "R run (0, hold)   SELECT switch rows\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_1}, {KEY_Y, K_2}, {KEY_L, K_3}, {KEY_R, K_0},
           {KEY_SELECT, K_BACKSPACE}),
     ARROWS, false},
    {"TOWER", /* Kingdom Rush */
     "D-pad / Circle Pad  hop between spots\n"
     "A OK (menu, build)   B Back\n"
     "X rain of fire (1)   Y reinforcements (2)\n"
     "R next wave (3)   L hero (4)\n"
     "SELECT backspace (next wave)\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_1}, {KEY_Y, K_2}, {KEY_R, K_3}, {KEY_L, K_4},
           {KEY_SELECT, K_BACKSPACE}),
     ARROWS, false},
    {"MOTO", /* Moto X3M */
     "D-pad / Circle Pad  lean (and menus)\n"
     "A gas   B brake\n"
     "Y or X OK: go on after a crash\n"
     "SELECT Back (pause)\n"
     "START save and quit\n",
     BINDS({KEY_A, K_UP}, {KEY_B, K_DOWN}, {KEY_Y, K_OK}, {KEY_X, K_EXE}, {KEY_SELECT, K_BACK}), ARROWS, false},
    {"AMONG", /* Among Us */
     "D-pad / Circle Pad  walk\n"
     "A OK (use)   X EXE (kill)\n"
     "Y toolbox (map, chat)   B Back (pause)\n"
     "SELECT backspace\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_X, K_EXE}, {KEY_Y, K_TOOLBOX}, {KEY_SELECT, K_BACKSPACE}), ARROWS, false},
    {"FOURP", /* Four Player: one button each for the players */
     "D-pad / Circle Pad  menus, move\n"
     "A OK   B Back\n"
     "Players' buttons: Y shift, SELECT\n"
     "backspace, R 0, X EXE, L 7, ZL )\n"
     "START save and quit\n",
     BINDS({KEY_A, K_OK}, {KEY_B, K_BACK}, {KEY_Y, K_SHIFT}, {KEY_SELECT, K_BACKSPACE}, {KEY_R, K_0}, {KEY_X, K_EXE},
           {KEY_L, K_7}, {KEY_ZL, K_RPAR}),
     ARROWS, false},
};

static const layout_t *lay = &layouts[0];
static const char *app_title = NP_GAME_TITLE;
static bool ready, dirty, game_top, scaled;
static uint64_t t0;
static PrintConsole con_top, con_bot;

/* the key map, on the screen the game is not on */
static void show_help(void) {
  consoleSelect(game_top ? &con_bot : &con_top);
  consoleClear();
  printf("\x1b[1;1H%s for 3DS\n\n%s", app_title, lay->help);
}

static void clear_screen(gfxScreen_t s) {
  u16 w, h;
  memset(gfxGetFramebuffer(s, GFX_LEFT, &w, &h), 0, (size_t)w * h * 2);
}

static void select_app(const char *title, const char *layout, int screen) {
  lay = &layouts[0];
  for (unsigned i = 0; layout && i < sizeof layouts / sizeof layouts[0]; i++)
    if (!strcmp(layouts[i].name, layout)) lay = &layouts[i];
  app_title = title ? title : "NumPlay";
  game_top = screen != NP_SCREEN_BOTTOM;
  scaled = screen == NP_SCREEN_SCALED;
}

static void ensure_init(void) {
  if (ready) return;
  ready = true;
  /* New 3DS: 804 MHz and the L2 cache. A CIA asks for this in its RSF; a .3dsx started from the Homebrew Launcher
   * runs at the old 268 MHz unless it asks here. (Old 3DS: no effect.) */
  osSetSpeedupEnable(true);
  gfxInit(GSP_RGB565_OES, GSP_RGB565_OES, false); /* both screens 16 bit, like the game's own pixels */
  /* single buffer: games draw partial rectangles over what is already there */
  gfxSetDoubleBuffering(GFX_TOP, false);
  gfxSetDoubleBuffering(GFX_BOTTOM, false);
  atexit(gfxExit);
  consoleInit(GFX_TOP, &con_top);
  consoleInit(GFX_BOTTOM, &con_bot);
  select_app(NP_GAME_TITLE, NP_KEYMAP_NAME, NP_START_SCREEN);
  /* start black: pushes of unchanged pixels are skipped, so nothing may be left on the screen from before */
  clear_screen(game_top ? GFX_TOP : GFX_BOTTOM);
  show_help();
  t0 = svcGetSystemTick();
}

/* A different app is starting (or the launcher's home screen is back): its layout and screen. The caller repaints. */
void port_set_app(const char *title, const char *layout, int screen) {
  ensure_init();
  select_app(title, layout, screen);
  clear_screen(GFX_TOP);
  clear_screen(GFX_BOTTOM);
  show_help();
  dirty = true;
}

/* the HOME menu / power button: returns false when the app must close */
static void service_system(void) {
  if (!aptMainLoop()) exit(0);
}

static void flush(void) {
  if (!dirty) return;
  dirty = false;
  gfxFlushBuffers();
  gfxSwapBuffers();
}

uint64_t port_keys(void) {
  ensure_init();
  service_system();
  hidScanInput();
  u32 h = hidKeysHeld();
  uint64_t m = 0;
  if (h & KEY_DLEFT) m |= 1ull << K_LEFT;
  if (h & KEY_DUP) m |= 1ull << K_UP;
  if (h & KEY_DDOWN) m |= 1ull << K_DOWN;
  if (h & KEY_DRIGHT) m |= 1ull << K_RIGHT;
  if (h & KEY_START) m |= 1ull << K_HOME;

  circlePosition cp;
  hidCircleRead(&cp);
  if (cp.dx < -40) m |= 1ull << lay->stick[0];
  if (cp.dy > 40) m |= 1ull << lay->stick[1];
  if (cp.dy < -40) m |= 1ull << lay->stick[2];
  if (cp.dx > 40) m |= 1ull << lay->stick[3];

  for (int i = 0; i < lay->nbinds; i++)
    if (h & lay->binds[i].button) m |= 1ull << lay->binds[i].key;

  if (lay->layers) {
    /* A/B/X/Y: OK/Back/EXE/Backspace, or digits while L or R is held */
    static const int base[4] = {K_OK, K_BACK, K_EXE, K_BACKSPACE};
    static const int layerL[4] = {K_1, K_2, K_3, K_4};
    static const int layerR[4] = {K_5, K_6, K_7, K_8};
    const int *map = (h & KEY_L) ? layerL : (h & KEY_R) ? layerR : base;
    if (h & KEY_A) m |= 1ull << map[0];
    if (h & KEY_B) m |= 1ull << map[1];
    if (h & KEY_X) m |= 1ull << map[2];
    if (h & KEY_Y) m |= 1ull << map[3];
  }
  return m;
}

uint32_t port_millis(void) {
  ensure_init();
  return (uint32_t)(((svcGetSystemTick() - t0) * 1000ull) / SYSCLOCK_ARM11);
}

void port_sleep_ms(uint32_t ms) {
  ensure_init();
  service_system();
  flush(); /* a game that only sleeps between frames still gets its drawing shown */
  svcSleepThread((s64)ms * 1000000ll);
}

void port_present(const uint16_t *fb, int x, int y, int w, int h) {
  ensure_init();
  u16 fw, fh;
  /* gfxGetFramebuffer reports the frame buffer as it is stored: 240 wide, 320 tall (bottom) or 400 tall (top).
   * It is rotated: stored column by column, each column 240 pixels long, bottom pixel first. So the pixel (x, y)
   * of our upright 320x240 image is at fbuf[(x + offset) * 240 + (239 - y)]. (240 is fw, not fh.) */
  u16 *fbuf = (u16 *)gfxGetFramebuffer(game_top ? GFX_TOP : GFX_BOTTOM, GFX_LEFT, &fw, &fh);
  if (game_top && scaled) {
    np_blit_scaled(fbuf, fw, fb, x, y, w, h); /* Celeste: its 320x180 picture, scaled to fill the top screen */
    dirty = true;
    return;
  }
  const int off = game_top ? BORDER : 0;
  /* In blocks of 16 columns: each row of a block is read in one go (32 bytes, one cache line), and the writes of
   * the next 15 rows land in the same 16 cache lines of the rotated buffer, instead of every store touching a
   * different line. */
  for (int cx0 = x; cx0 < x + w; cx0 += 16) {
    int cw = x + w - cx0 < 16 ? x + w - cx0 : 16;
    u16 *dst = fbuf + (size_t)(cx0 + off) * fw + (fw - 1 - y);
    const uint16_t *src = fb + y * NP_W + cx0;
    for (int cy = 0; cy < h; cy++, src += NP_W, dst--)
      for (int i = 0; i < cw; i++) dst[(size_t)i * fw] = src[i];
  }
  dirty = true;
}

uint32_t port_storage_load(uint8_t *buf, uint32_t cap) {
  FILE *f = fopen(SAVE_PATH, "rb");
  if (!f) return 0;
  size_t n = fread(buf, 1, cap, f);
  fclose(f);
  return (uint32_t)n;
}

bool port_storage_store(const uint8_t *buf, uint32_t len) {
  mkdir("sdmc:/3ds", 0777);
  mkdir("sdmc:/3ds/" NP_SAVE_DIR, 0777);
  FILE *f = fopen(SAVE_PATH, "wb");
  if (!f) return false;
  size_t n = fwrite(buf, 1, len, f);
  return fclose(f) == 0 && n == len;
}

/* The touch screen is 320x240, the same pixels as the game, when the game is on the bottom screen. */
bool port_touch(int *x, int *y) {
  ensure_init();
  if (game_top) return false;
  if (!(hidKeysHeld() & KEY_TOUCH)) return false;
  touchPosition t;
  hidTouchRead(&t);
  *x = t.px, *y = t.py;
  return true;
}

void port_vblank(void) {
  ensure_init();
  service_system();
  flush();
  gspWaitForVBlank();
}
