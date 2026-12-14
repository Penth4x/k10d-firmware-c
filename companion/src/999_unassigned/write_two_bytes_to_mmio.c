/* @k10d write_two_bytes_to_mmio @ 0x000f2870
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Writes two bytes to an MMIO register via a busy-wait handshake on DAT_00000060.
 * summary:
 *   The function performs a multi-step write to DAT_0003c215, using DAT_00000061 as a
 *   staging register and polling DAT_00000060 for bits 3 and 4 to clear/set. It
 *   conditionally writes a second byte from param_2 if bit 7 of DAT_0003c140 is set.
 *   wait_if_flag_is_two is called between steps, likely to trigger or synchronize the MMIO
 *   transaction.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void write_two_bytes_to_mmio(byte param_1,uint param_2)

{
  byte bVar1;
  
  wait_if_flag_is_two();
  if ((IO8(0x3c140) & 0x80) == 0) {
    param_1 = param_1 | (byte)((param_2 & 0x100) >> 5);
  }
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = param_1;
  wait_if_flag_is_two();
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  if ((IO8(0x3c140) & 0x80) != 0) {
    IO8(0x61) = (signed char)(param_2 >> 8);
    wait_if_flag_is_two();
    bVar1 = IO8(0x60);
    while ((bVar1 & 0x10) == 0) {
      bVar1 = IO8(0x60);
    }
  }
  IO8(0x3c215) = IO8(0x61);
  IO8(0x61) = (signed char)param_2;
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  wait_if_flag_is_two();
  return;
}
