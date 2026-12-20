/* release_aging_screen.h — Release Aging Task Screen (Units 184-185, cls_105b3928, 8 methods) */
#ifndef RELEASE_AGING_SCREEN_H
#define RELEASE_AGING_SCREEN_H

#include "lens_rom_ui.h"

typedef struct ReleaseAgingScreen {
  SvcTaskScreen base;             /* +0x00..+0x6b */
  uint32_t      fast_mode;        /* +0x6c */
} ReleaseAgingScreen;

_Static_assert(offsetof(ReleaseAgingScreen, fast_mode) == 0x6c, "ReleaseAgingScreen.fast_mode offset");
_Static_assert(sizeof(ReleaseAgingScreen)              == 0x70, "ReleaseAgingScreen size");

/* Methods (in ROM address order) */
ReleaseAgingScreen *release_aging_screen_new(ReleaseAgingScreen *self);
void                release_aging_screen_delete(ReleaseAgingScreen *self, uint flags);
ReleaseAgingScreen *release_aging_screen_get_instance(void);
ReleaseAgingScreen *release_aging_screen_on_event(ReleaseAgingScreen *self, int event_type, int *key_rec);
ReleaseAgingScreen *release_aging_screen_on_enter(ReleaseAgingScreen *self);
void                release_aging_screen_on_exit(ReleaseAgingScreen *self);
void                release_aging_screen_task_loop(ReleaseAgingScreen *self);
uint32_t           *release_aging_screen_run(ReleaseAgingScreen *self);

#endif /* RELEASE_AGING_SCREEN_H */
