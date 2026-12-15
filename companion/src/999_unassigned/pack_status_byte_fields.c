/* @k10d pack_status_byte_fields @ 0x000c8e90
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Packs multiple 4-bit status fields from global variables into composite byte values.
 * summary:
 *   The function reads several global variables (DAT_0003c471, DAT_0003c46d, DAT_0003c46e,
 *   DAT_0003c493, DAT_0003c492) and combines their lower 4 bits into higher-order nibbles
 *   of target globals (DAT_0003c37c, DAT_0003c384, DAT_0003c372, DAT_0003c38d,
 *   DAT_0003c38e). It applies specific conditional overrides for certain values (e.g., -1,
 *   0x12, 0x15) and sets flag bits based on other global states (DAT_0003c589,
 *   DAT_0003c193, DAT_0003c004). It also sets DAT_0003c37b to specific constants (0xf3,
 *   0x9c, 0xfc) based on the value of DAT_0003c440.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void pack_status_byte_fields(void)

{
  signed char cVar1;
  byte bVar2;
  
  IO8(0x3c37c) = IO8(0x3c471) & 0xf;
  bVar2 = IO8(0x3c384) & 0xf;
  IO8(0x3c384) = bVar2 | IO8(0x3c471) << 4;
  if ((IO8(0x3c471) == 0) &&
     ((((BITS8(0x3c127).b1 != 0) || ((BITS8(0x3c127).b0 != 0))) || (IO8(0x3c440) == 0x11)))) {
    IO8(0x3c37c) = 1;
    IO8(0x3c384) = bVar2 | 0x10;
  }
  switch(IO8(0x3c46d)) {
  case 0:
    cVar1 = '\0';
    break;
  case 1:
    cVar1 = '\x01';
    break;
  case 2:
    cVar1 = '\x02';
    break;
  case 3:
    cVar1 = '\x03';
    break;
  case 4:
    cVar1 = '\x04';
    break;
  case 5:
    cVar1 = '\x05';
    break;
  case 6:
    cVar1 = '\x06';
    break;
  case 7:
    cVar1 = '\a';
    break;
  case 8:
    cVar1 = '\b';
    break;
  case 9:
    cVar1 = '\t';
    break;
  case 10:
    cVar1 = '\n';
    if ((BITS8(0x3c129).b0 != 0)) {
      cVar1 = '\0';
    }
    break;
  default:
    cVar1 = '\0';
  }
  IO8(0x3c37c) = IO8(0x3c37c) | cVar1 << 4;
  switch(IO8(0x3c46e)) {
  case 0:
    bVar2 = 0;
    break;
  case 1:
    bVar2 = 1;
    break;
  case 2:
    bVar2 = 2;
    break;
  case 3:
    bVar2 = 3;
    break;
  case 4:
    bVar2 = 4;
    break;
  case 5:
    bVar2 = 5;
    break;
  case 6:
    bVar2 = 6;
    break;
  case 7:
    bVar2 = 7;
    break;
  case 8:
    bVar2 = 8;
    break;
  case 9:
    bVar2 = 9;
    break;
  case 10:
    bVar2 = 10;
    break;
  default:
    bVar2 = 0;
  }
  IO8(0x3c372) = IO8(0x3c471) & 0xf | bVar2 << 4;
  IO8(0x3c38d) = IO8(0x3c493) << 4;
  if (IO8(0x3c493) == 0xff) {
    IO8(0x3c38d) = 0xf0;
  }
  if (IO8(0x3c493) == '\x12') {
    IO8(0x3c38d) = 0xb0;
  }
  if (IO8(0x3c493) == '\x15') {
    IO8(0x3c38d) = 0xc0;
  }
  IO8(0x3c38d) = IO8(0x3c38d) | bVar2;
  IO8(0x3c38e) = IO8(0x3c38e) & 0xc0 | IO8(0x3c492) & 0x3f;
  if (IO8(0x3c492) == 0xff) {
    IO8(0x3c38e) = IO8(0x3c38e) | 0x3f;
  }
  if ((BITS8(0x3c589).b0 == 0)) {
    if ((BITS8(0x3c193).b0 == 0)) {
      if ((BITS8(0x3c004).b1 == 0)) {
        IO8(0x3c38e) = IO8(0x3c38e) & 0x3f;
      }
      else {
        IO8(0x3c38e) = IO8(0x3c38e) & 0x3f | 0x40;
      }
    }
    else {
      IO8(0x3c38e) = IO8(0x3c38e) & 0x3f | 0x80;
    }
  }
  else {
    IO8(0x3c38e) = IO8(0x3c38e) | 0xc0;
  }
  if (IO8(0x3c440) == 1) {
    IO8(0x3c37b) = 0xf3;
  }
  else if ((IO8(0x3c440) == 8) && ((BITS8(0x3c4df).b3 != 0))) {
    IO8(0x3c37b) = 0x9c;
  }
  else if ((IO8(0x3c440) == 0) || ((IO8(0x3c440) == 6 || (IO8(0x3c440) == 2)))) {
    IO8(0x3c37b) = 0x9c;
  }
  else if (((IO8(0x3c440) == 3) || (IO8(0x3c440) == 7)) || (IO8(0x3c440) == 8)) {
    IO8(0x3c37b) = 0x9c;
  }
  else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
    if (IO8(0x3c440) == 0x11) {
      IO8(0x3c37b) = 0xfc;
    }
    else {
      IO8(0x3c37b) = 0x9c;
    }
  }
  else {
    IO8(0x3c37b) = 0xfc;
  }
  return;
}
