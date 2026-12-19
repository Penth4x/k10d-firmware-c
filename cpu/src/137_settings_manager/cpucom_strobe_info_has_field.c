/* @k10d cpucom_strobe_info_has_field @ 0x10460538
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_get_field 0x104604e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_strobe_info_has_field(int param_1,int param_2)

{
  uint32_t uVar1;
  int off;
  byte mask;
  byte fbyte;

  /* The table at 0x105a6718 has 8-byte entries (param_2 << 3 = param_2*8 BYTE
     offset): word at +0 = field offset, mask byte at +4. Stock indexes it with a
     BYTE offset (lsl #0x3), so the C must use byte arithmetic -- DAT_105a6718 /
     DAT_105a671c are uint32_t and &ptr + param_2*8 would scale by 4 (B-9). */
  off = *(int *)(DAT_105a6718/*ROM*/ + param_2 * 8);
  if ((param_2 == 0xc) || (param_2 == 0xd)) {
    uVar1 = 0;
    if ((*(char *)(param_1 + 4 + off + 1) != '\0') ||
       (*(char *)(param_1 + 4 + off) != '\0')) {
      uVar1 = 1;
    }
  }
  else {
    mask = *(uint8_t *)(DAT_105a671c/*ROM*/ + param_2 * 8);
    fbyte = *(byte *)(off + param_1 + 4);
    uVar1 = 1;
    if ((fbyte & mask) == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
