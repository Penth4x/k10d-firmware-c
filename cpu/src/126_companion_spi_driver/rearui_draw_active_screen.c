/* @k10d rearui_draw_active_screen @ 0x10448b44
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed draw_active_screen_frame)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Renders the active UI screen by dispatching to virtual draw methods and updating state
 *   flags.
 * summary:
 *   Reads a status word from a sub-object at offset 0x110. Based on bits 0-3 and 4-6, it
 *   calls helper functions wait_for_flag_clear and wait_for_flag_at_offset_0x110. It then
 *   performs a virtual call on an object at offset 0x11c (slot 9) and, if successful,
 *   another virtual call (slot 8). If a flag at offset 0xdc is set, it calls three
 *   cleanup/update functions and clears the flag. Finally, it calls
 *   process_object_state_transition_10448bfc and updates the status word in the sub-object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "sdhc_regs.h"
#include "sdhc_init_xfer.h"
uint32_t rearui_draw_active_screen(void *param_1)

{
  ushort uVar2;
  uint32_t uVar1;
  int iVar3;
  
  uVar2 = sdhc_read_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if ((uVar2 & 0xf) != 0) {
    sdhc_reset_cmd_line(param_1);
  }
  if ((uVar2 & 0x70) != 0) {
    sdhc_reset_dat_line(param_1);
  }
  iVar3 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
  iVar3 = (((vtbl_entry*)(iVar3))[9].fn)
                    (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar3))[9].adj);
  if (iVar3 != 0) {
    iVar3 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    (((vtbl_entry*)(iVar3))[8].fn)(*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar3))[8].adj);
  }
  if (*(char *)((int)param_1 + 0xdc) != '\0') {
    sdhc_set_internal_clock(param_1,0);
    sdhc_set_bus_power_auto(param_1,0);
    sdhc_reset_all(param_1);
    *(uint8_t *)((int)param_1 + 0xdc) = 0;
  }
  uVar1 = process_object_state_transition_10448bfc(param_1);
  sdhc_ack_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),uVar2);
  return uVar1;
}
