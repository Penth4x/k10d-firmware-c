/* @k10d fwupdater_confirm_prompt @ 0x10468764
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Initializes an object, then polls its state in a loop until a specific condition is met
 *   or a timeout occurs.
 * summary:
 *   The function calls three initialization routines on param_1, then conditionally calls a
 *   setup routine based on param_2. It enters a loop that repeatedly calls
 *   fwupdater_poll_switch_info until it returns non-zero. Inside the loop, it checks
 *   several state bits at offset 0x210 of param_1 using helper functions. If the state
 *   changes, it updates the object via fwupdater_draw_yes_no. The loop exits
 *   when a specific state bit is set, returning the final state value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_ring.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fwupdater_confirm_prompt(void *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  fwupdater_clear_screen(param_1);
  fwupdater_draw_title(param_1);
  fwupdater_draw_yes_no(param_1,0);
  iVar3 = 0;
  if ((param_2 == 2) || (param_2 == 0)) {
    fwupdater_draw_dsp_versions(param_1,7,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),0);
  }
  else if (param_2 == 1) {
    fwupdater_draw_cpu_versions(param_1,7,(uint)(ushort)(_DAT_800042d0/*SDRAM*/ + 1),0);
  }
  while( true ) {
    do {
      iVar1 = fwupdater_poll_switch_info(param_1);
    } while (iVar1 == 0);
    iVar2 = (int)param_1 + 0x210;
    iVar1 = cpucom_ring_test_cancel_key((CpucomRing *)(uintptr_t)iVar2);
    if (iVar1 != 0) break;
    iVar1 = cpucom_ring_test_ok_edge((CpucomRing *)(uintptr_t)iVar2);
    if (iVar1 != 0) goto LAB_1046884e;
    iVar1 = cpucom_ring_test_up_edge((CpucomRing *)(uintptr_t)iVar2);
    if (iVar1 == 0) {
      iVar2 = cpucom_ring_test_down_edge((CpucomRing *)(uintptr_t)iVar2);
      iVar1 = iVar3;
      if (iVar2 != 0) {
        iVar1 = 1;
        iVar4 = iVar3;
      }
    }
    else {
      iVar1 = 0;
      iVar4 = iVar3;
    }
    iVar3 = iVar1;
    if (iVar1 != iVar4) {
      fwupdater_draw_yes_no(param_1,iVar1);
    }
  }
  iVar3 = 0;
LAB_1046884e:
  if (iVar3 != 0) {
    fwupdater_clear_screen(param_1);
  }
  return iVar3;
}
