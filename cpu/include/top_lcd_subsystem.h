#ifndef K10D_TOP_LCD_SUBSYSTEM_H
#define K10D_TOP_LCD_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "top_lcd_ctrl.h"
#include "battery_monitor.h"
#include <stddef.h>
#include <stdint.h>

typedef struct TopLcdSubsystem {
    uint32_t vtable;      /* +0x00 (0x105b6e2c, derives cls_1059e380) */
    TopLcdCtrl *top_lcd;  /* +0x04 */
    BatteryMonitor *batt_mon; /* +0x08 */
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


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_or_init_singleton_104aa272(void);
void init_two_child_objects(cls_105b6e2c *param_1);
uint32_t invoke_virtual_slot_3_on_children_104aa31c(cls_105b6e2c *param_1);
void release_two_member_objects_104aa366(cls_105b6e2c *param_1);
uint32_t empty_virtual_slot5_104aa3e4(uint32_t param_1);
cls_1059e380 * cls_105b6e2c_new(cls_105b6e2c *obj);
void cls_105b6e2c_delete(cls_105b6e2c *param_1,uint param_2);

#endif /* K10D_TOP_LCD_SUBSYSTEM_H */
