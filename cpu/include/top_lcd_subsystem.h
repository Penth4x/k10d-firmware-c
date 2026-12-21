#ifndef K10D_TOP_LCD_SUBSYSTEM_H
#define K10D_TOP_LCD_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t top_lcd_subsystem_get_instance(void);
void top_lcd_subsystem_init(cls_105b6e2c *param_1);
uint32_t top_lcd_subsystem_start(cls_105b6e2c *param_1);
void top_lcd_subsystem_stop(cls_105b6e2c *param_1);
uint32_t top_lcd_subsystem_noop(uint32_t param_1);
cls_1059e380 * top_lcd_subsystem_new(cls_105b6e2c *obj);
void top_lcd_subsystem_delete(cls_105b6e2c *param_1,uint param_2);

#endif /* K10D_TOP_LCD_SUBSYSTEM_H */
