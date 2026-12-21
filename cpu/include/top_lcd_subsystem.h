#ifndef K10D_TOP_LCD_SUBSYSTEM_H
#define K10D_TOP_LCD_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "top_lcd_ctrl.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TopLcdSubsystem {
    uint32_t vtable;      /* +0x00 (0x105b6e2c, derives cls_1059e380) */
    TopLcdCtrl *top_lcd;  /* +0x04 */
    void *batt_mon;       /* +0x08 (BatteryMonitor cls_105b6e5c, 0x24 B) */
} TopLcdSubsystem;

_Static_assert(sizeof(TopLcdSubsystem) == 0x0c, "TopLcdSubsystem size");
_Static_assert(offsetof(TopLcdSubsystem, top_lcd) == 0x04, "TopLcdSubsystem.top_lcd");
_Static_assert(offsetof(TopLcdSubsystem, batt_mon) == 0x08, "TopLcdSubsystem.batt_mon");

TopLcdSubsystem *top_lcd_subsystem_get_instance(void);
void top_lcd_subsystem_init(TopLcdSubsystem *self);
uint32_t top_lcd_subsystem_start(TopLcdSubsystem *self);
void top_lcd_subsystem_stop(TopLcdSubsystem *self);
uint32_t top_lcd_subsystem_noop(uint32_t param_1);
TopLcdSubsystem *top_lcd_subsystem_new(TopLcdSubsystem *self);
void top_lcd_subsystem_delete(TopLcdSubsystem *self, uint param_2);

#endif /* K10D_TOP_LCD_SUBSYSTEM_H */
