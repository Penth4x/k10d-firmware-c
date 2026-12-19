/* lens_com_check_screen.h — MODSET/URA2 Lens Com Check Screen (Unit 181, cls_105b2f68) */
#ifndef LENS_COM_CHECK_SCREEN_H
#define LENS_COM_CHECK_SCREEN_H

#include "lens_rom_ui.h"

typedef SvcTaskScreen LensComCheckScreen;

/* Methods */
int lens_com_check_screen_new(LensComCheckScreen *self);
void lens_com_check_screen_delete(LensComCheckScreen *self, uint flags);
uint32_t lens_com_check_screen_get_instance(void);
LensComCheckScreen * lens_com_check_screen_on_event(LensComCheckScreen *self, int event_type);
LensComCheckScreen * lens_com_check_screen_on_enter(LensComCheckScreen *self);
void lens_com_check_screen_on_exit(LensComCheckScreen *self);
void lens_com_check_screen_task_loop(LensComCheckScreen *self);
uint32_t * lens_com_check_screen_run_test(LensComCheckScreen *self);

#endif /* LENS_COM_CHECK_SCREEN_H */
