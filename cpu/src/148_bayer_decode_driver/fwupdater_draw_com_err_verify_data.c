/* @k10d fwupdater_draw_com_err_verify_data @ 0x10469d60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Sends two sequential configuration commands to a device via a helper function based on
 *   a mode parameter.
 * summary:
 *   The function calls fwupdater_draw_text_default twice with different parameters.
 *   If param_2 is 1, it first sends a command using a value from param_1+0x262 and a
 *   constant from DAT_105a843c, then increments the value at param_1+0x262 and sends a
 *   second command with a constant from DAT_105a8454. Otherwise, it sends a single command
 *   with a constant from DAT_105a846c. It uses a global counter from DAT_800042d0 as a
 *   parameter for both calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fwupdater_draw_com_err_verify_data(void *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  byte *pbVar3;
  uint16_t u5;
  
  uVar2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
  if (param_2 == 1) {
    fwupdater_draw_text_default(param_1,(uint)*(ushort *)((int)param_1 + 0x262),uVar2,&DAT_105a843c/*ROM*/,4);
    uVar1 = (uint)(ushort)(*(short *)((int)param_1 + 0x262) + 1);
    uVar2 = (uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1);
    pbVar3 = &DAT_105a8454/*ROM*/;
    u5 = 4;
  }
  else {
    pbVar3 = &DAT_105a846c/*ROM*/;
    uVar1 = 9;
    u5 = 7; /* stock 0x10469db8: ldi:8 0x7,r0; sth r0,@(r13,r15) */
  }
  fwupdater_draw_text_default(param_1,uVar1,uVar2,pbVar3,u5);
  return;
}
