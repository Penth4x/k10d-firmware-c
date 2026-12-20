/* @k10d ui_screen_mgr_check_ready @ 0x104929d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Returns true if a virtual method result and two other function results share a common
 *   set bit.
 * summary:
 *   Retrieves an object pointer via ui_event_task_get_instance, invokes
 *   virtual slot 2 with argument 0, and combines the result with values from
 *   ui_screen_init_sram_regions and reset_sram_flag_at_0x8005a15c using bitwise AND. The
 *   final boolean indicates whether all three values have at least one bit in common. The
 *   specific subsystem role is unclear due to unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

bool ui_screen_mgr_check_ready(void)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  
  piVar1 = (int *)ui_event_task_get_instance();
  uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  uVar3 = ui_screen_init_sram_regions();
  bVar4 = reset_sram_flag_at_0x8005a15c();
  return (bVar4 & (uVar2 & uVar3) != 0) != 0;
}
