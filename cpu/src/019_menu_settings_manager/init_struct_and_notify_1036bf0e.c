/* @k10d init_struct_and_notify_1036bf0e @ 0x1036bf0e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a field at offset 0xc to 0x4000, calls an SDRAM writer, and forwards parameters to
 *   a helper.
 * summary:
 *   The function writes the constant 0x4000 to the memory location param_1 + 0xc. It then
 *   calls eventflag_clr_flg with a fixed SDRAM address (0x80018088) and the same constant
 *   0x4000. Finally, it calls init_object_with_two_ids_104c4980 passing a global pointer
 *   (_DAT_8000439c) and the original arguments param_1, param_2, and param_3. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
void init_struct_and_notify_1036bf0e(cls_105575b0 *obj, uint32_t id_lo, uint32_t id_ptr)

{
  /* 0x4000 flag at offset 0xc (falls in struct padding, no named field) */
  *(uint32_t *)((int)obj + 0xc) = 0x4000;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)0x80018088), 0x4000);
  init_object_with_two_ids_104c4980(_DAT_8000439c, obj, id_lo, id_ptr);
  return;
}
