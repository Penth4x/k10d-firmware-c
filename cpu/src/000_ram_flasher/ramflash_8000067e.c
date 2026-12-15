/* @k10d ramflash_8000067e @ 0x8000067e
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000067e, stored in the FLASHER transfer section
 *   (stock: flash 0x1000838a, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_8000067e(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  int iStack_c;
  
  DAT_0000004e = 0;
  DAT_00000041 = 0;
  DAT_00000039 = 0;
  __trap_call_kernel_service_at_0x1000d3ce();   /* stock: LDI #call_kernel_service_at_0x1000d3ce,R12; INT #0x40 */
  ramflash_80000610();
  if (param_2 == 1) {
    ramflash_800015e4();
    ramflash_8000166a((undefined4)(1), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(2));
    ramflash_80001698((undefined4)(2), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(3));
    ramflash_800016c6((undefined4)(7), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(4));
    iVar3 = 0;
  }
  else {
    ramflash_80001978((undefined4)(0), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(7));
    if (param_1 == 2) {
      ramflash_80001994((undefined4)(4), (undefined4)((uint)(ushort)(_DAT_800042d0 + 5)), (undefined4)(7));
    }
    iVar3 = 0;
  }
  do {
    if (param_2 == 1) {
      ramflash_80001722((undefined4)(3), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(iVar3), (undefined4)(6));
    }
    iVar2 = ramflash_80000886((int)(param_2));
    if (iVar2 == 0) {
      if (param_2 == 1) {
        ramflash_800018aa((undefined4)(5), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(6));
        ramflash_800016f4((undefined4)(7), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(5));
        ramflash_8000187c((undefined4)(4), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(2));
      }
      else {
        ramflash_800019b0((undefined4)(8), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(7));
      }
      break;
    }
    if (param_2 == 1) {
      ramflash_80001940((undefined4)(9), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(iVar2), (undefined4)(4));
    }
    else if (1 < iVar3) {
      ramflash_800019cc((undefined4)(8), (undefined4)((uint)(ushort)(_DAT_800042d0 + 1)), (undefined4)(7));
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 3);
  DAT_50000106 = 0x80;
  DAT_50000206 = 0x70;
  DAT_50000306 = 0;
  DAT_00000041 = 0;
  DAT_00000039 = 0;
  do {
    bVar1 = DAT_5000010e;
    DAT_5000010e = bVar1 | 1;
    iStack_18 = 0;
    do {
      iStack_18 = iStack_18 + 1;
    } while (iStack_18 < 100000);
    iStack_14 = 0;
    do {
      iStack_14 = iStack_14 + 1;
    } while (iStack_14 < 100000);
    bVar1 = DAT_5000010e;
    DAT_5000010e = bVar1 & 0xfe;
    iStack_10 = 0;
    do {
      iStack_10 = iStack_10 + 1;
    } while (iStack_10 < 100000);
    iStack_c = 0;
    do {
      iStack_c = iStack_c + 1;
    } while (iStack_c < 100000);
  } while( true );
}
