/* @k10d register_and_activate_event @ 0x1036c080
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Registers an event handler at a fixed SDRAM address and activates it, returning a
 *   stored pointer.
 * summary:
 *   The function takes a parameter struct, extracts a value from offset 0xc, and passes it
 *   to two callees (eventflag_wai_flg and eventflag_clr_flg) along with the fixed SDRAM
 *   address 0x80018088. It then returns the value stored at offset 8 of the input
 *   parameter. The callees appear to perform registration and activation steps for an event
 *   or handler associated with the fixed memory location.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t register_and_activate_event(cls_105579a8 *event_ctx)

{
  uint32_t wait_flag_id;
  uint32_t clr_flag_id;

  wait_flag_id = *(uint32_t *)((int)event_ctx + 0xc);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x80018088/*SDRAM*/), wait_flag_id, (uint32_t *)(void *)((uint32_t *)0), _DAT_105a2af0/*ROM*/);
  clr_flag_id = *(uint32_t *)((int)event_ctx + 0xc);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)0x80018088/*SDRAM*/), clr_flag_id);
  return *(uint32_t *)((int)event_ctx + 0x8);
}
