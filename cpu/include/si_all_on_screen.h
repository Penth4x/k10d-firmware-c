/* si_all_on_screen.h — SI_ALL_ON Superimpose Test Screen (Unit 186, cls_105b3a84) */
#ifndef SI_ALL_ON_SCREEN_H
#define SI_ALL_ON_SCREEN_H

#include "lens_rom_ui.h"

typedef SvcTaskScreen SiAllOnScreen;

/* Methods */
int si_all_on_screen_new(SiAllOnScreen *self);
void si_all_on_screen_delete(SiAllOnScreen *self, uint flags);
uint32_t si_all_on_screen_get_instance(void);
SiAllOnScreen * si_all_on_screen_on_event(SiAllOnScreen *self, int event_type);
SiAllOnScreen * si_all_on_screen_on_enter(SiAllOnScreen *self);
void si_all_on_screen_on_exit(SiAllOnScreen *self);
void si_all_on_screen_task_loop(SiAllOnScreen *self);
uint32_t * si_all_on_screen_run_test(SiAllOnScreen *self);

#endif /* SI_ALL_ON_SCREEN_H */
