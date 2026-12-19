/* release_aging_screen.h — Release Aging Task Screen (Unit 185, cls_105b3928) */
#ifndef RELEASE_AGING_SCREEN_H
#define RELEASE_AGING_SCREEN_H

#include "lens_rom_ui.h"

typedef struct ReleaseAgingScreen {
  SvcTaskScreen base;             /* +0x00..+0x6b */
  uint32_t      fast_mode;        /* +0x6c */
} ReleaseAgingScreen;

_Static_assert(offsetof(ReleaseAgingScreen, fast_mode) == 0x6c, "ReleaseAgingScreen.fast_mode offset");

/* Methods */
void release_aging_screen_task_loop(ReleaseAgingScreen *self);
uint32_t * release_aging_screen_run(ReleaseAgingScreen *self);

#endif /* RELEASE_AGING_SCREEN_H */
