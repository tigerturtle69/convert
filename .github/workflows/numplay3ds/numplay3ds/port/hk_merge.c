/* Hollow Knight, both of its parts in one program.
 *
 * On the calculator Hollow Knight is two apps (the second, Hollow Knight: Fungal Wastes, is the same game with the
 * next stretch of Hallownest), and when the way on leads into the other one the game saves and asks you to open it.
 * Here the parts are modules of one program (tools/np_modules.py): the part 1 and the part 2 of the game, each with
 * its own memory. Their "cross" screen (patched by tools/np_patches.py) records which part to go on in and ends the
 * one that runs; this loop then starts the other, with the same saves, which live in one place. */
#include "port.h"

extern int np_hk1_main(void), np_hk2_main(void);
int np_hk_next; /* set by the cross screen: 1 + the part to go on in (0 when the game just ends) */

int main(void) {
  int part = 0;
  for (;;) {
    np_hk_next = 0;
    np_app_reset(part ? "hk2" : "hk1"); /* a part starts as it did when the program did */
    if (part) np_hk2_main();
    else np_hk1_main();
    if (!np_hk_next) break;
    part = np_hk_next - 1;
  }
  return 0;
}
