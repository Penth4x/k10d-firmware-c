/* @k10d set_mode_and_update_byte @ 0x103e449a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 082_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into a struct field and conditionally updates another byte field based
 *   on specific mode values.
 * summary:
 *   The function writes param_2 to offset 0x28 of the object pointed to by param_1. If the
 *   byte at offset 0x36 is zero, it checks the value at 0x28 against several specific
 *   integers (0xc, 0x11, 7, 0, 1, 3, 0x19, 9, 0x18, 0x2c, 10). For matching values, it
 *   calls rtos_alarm_stop with a pointer to offset 0x18 and writes a specific
 *   constant (0x50, 0x8c, 0xb4, or 200) to offset 0x48. It returns 0 if any condition
 *   matched, otherwise it returns the original param_1 pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_alarm.h"

cls_10596f7c * set_mode_and_update_byte(cls_10596f7c *param_1,int param_2)

{
  int iVar1;
  cls_10596f7c *pcVar2;
  
  *(int *)&param_1->field_0x28 = param_2;
  pcVar2 = param_1;
  if (param_1->field_0x36 == '\0') {
    if ((param_2 == 0xc) || (param_2 == 0x11)) {
      rtos_alarm_stop((RtosAlarm *)(&param_1->field_0x18));
      param_1->field_0x48 = 0x50;
      pcVar2 = (cls_10596f7c *)0x0;
    }
    iVar1 = *(int *)&param_1->field_0x28;
    if ((((iVar1 == 7) || (iVar1 == 0)) || (iVar1 == 1)) || (iVar1 == 3)) {
      rtos_alarm_stop((RtosAlarm *)(&param_1->field_0x18));
      param_1->field_0x48 = 0x8c;
      pcVar2 = (cls_10596f7c *)0x0;
    }
    if ((*(int *)&param_1->field_0x28 == 0x19) || (*(int *)&param_1->field_0x28 == 9)) {
      rtos_alarm_stop((RtosAlarm *)(&param_1->field_0x18));
      param_1->field_0x48 = 0x50;
      pcVar2 = (cls_10596f7c *)0x0;
    }
    if (*(int *)&param_1->field_0x28 == 0x18) {
      rtos_alarm_stop((RtosAlarm *)(&param_1->field_0x18));
      param_1->field_0x48 = 0xb4;
      pcVar2 = (cls_10596f7c *)0x0;
    }
    if (*(int *)&param_1->field_0x28 == 0x2c) {
      rtos_alarm_stop((RtosAlarm *)(&param_1->field_0x18));
      param_1->field_0x48 = 0x8c;
      pcVar2 = (cls_10596f7c *)0x0;
    }
    if (*(int *)&param_1->field_0x28 == 10) {
      rtos_alarm_stop((RtosAlarm *)(&param_1->field_0x18));
      param_1->field_0x48 = 200;
      pcVar2 = (cls_10596f7c *)0x0;
    }
  }
  return pcVar2;
}
