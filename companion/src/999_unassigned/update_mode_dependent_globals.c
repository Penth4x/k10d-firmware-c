/* @k10d update_mode_dependent_globals @ 0x000d32ca
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a set of global bytes based on a mode code and associated data fields.
 * summary:
 *   The function reads a mode identifier from DAT_0003c12b and uses it to index into lookup
 *   tables to update global variables DAT_0003cd62, DAT_0003cd63, and _DAT_0003cd68. It
 *   then performs a large switch statement on the mode identifier to calculate and write
 *   specific values into a block of global bytes (DAT_0003c115 through DAT_0003c118) using
 *   bitwise operations on other global data fields. It calls lookup_next_byte_in_table with
 *   pointers to these global data structures.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Instruction at (ram,0x000d3368) overlaps instruction at (ram,0x000d3366)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_mode_dependent_globals(void)

{
  uint uVar1;
  signed char cVar2;
  
  IO8(0x3cd63) = IO8(0x3c12b);
  IO8(0x3cd62) = 0x16;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb11c);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c117);
  uVar1 = 0;
  do {
    if ((&DAT_000fb28e)[uVar1] == IO8(0x3c12b)) {
      IO8(0x3cd62) = (&DAT_000fb27e)[uVar1];
      IO32(0x3cd68) = (uint32_t)((&PTR_DAT_000fb238)[uVar1]);
      if (IO8(0x3c12b) == 0xf) {
        IO8(0x3cd63) = IO8(0x3c104);
        lookup_next_byte_in_table((volatile void *)&DAT_0003c115);
      }
      else {
        IO8(0x3cd63) = IO8(0x3c106);
        lookup_next_byte_in_table((volatile void *)&DAT_0003c117);
      }
      break;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x10);
  switch(IO8(0x3c12b)) {
  case 0xc:
    if ((IO8(0x3c106) & 0xf) < 3) {
      cVar2 = '\a';
    }
    else if ((IO8(0x3c106) & 0xf) < 8) {
      cVar2 = '\x05';
    }
    else {
      cVar2 = '\x04';
    }
    IO8(0x3c115) = (IO8(0x3c104) & 0xf0) + cVar2;
    break;
  case 0xd:
    if (IO8(0x3c106) == 0x2f) {
      cVar2 = '\x0f';
    }
    else if (IO8(0x3c106) == 0x4f) {
      cVar2 = '\x0e';
    }
    else if (IO8(0x3c106) == 0x6f) {
      cVar2 = '\f';
    }
    else if (IO8(0x3c106) == 0x70) {
      cVar2 = '\v';
    }
    else {
      cVar2 = '\n';
    }
    IO8(0x3c116) = (IO8(0x3c105) & 0xe0) + cVar2;
    break;
  case 0xe:
  case 0x10:
  case 0x12:
  case 0x15:
  case 0x17:
  case 0x1a:
  case 0x1e:
  case 0x20:
  case 0x21:
  case 0x22:
    break;
  case 0xf:
    if ((IO8(0x3c104) == 0x65) && (IO8(0x3c106) == 0xee)) {
      IO8(0x3c115) = 'h';
    }
    break;
  case 0x11:
    IO8(0x3c115) = '`';
    break;
  case 0x13:
  case 0x1b:
    IO8(0x3c115) = (IO8(0x3c104) & 0xf) + 0x60;
    break;
  case 0x14:
    IO8(0x3c115) = 'e';
    break;
  case 0x16:
    IO8(0x3c115) = 's';
    IO8(0x3c117) = (IO8(0x3c106) & 0xe0) + 0x10;
    break;
  case 0x18:
    if (IO8(0x3c105) == 0xb) {
      IO8(0x3c117) = '\x12';
    }
    break;
  case 0x19:
    if (IO8(0x3c103) == 'I') {
      IO8(0x3c117) = '\r';
    }
    if (IO8(0x3c103) == 0x85) {
      IO8(0x3c117) = '\t';
    }
    break;
  case 0x1c:
    IO8(0x3c115) = 'c';
    if (IO8(0x3c10a) == '8') {
      IO8(0x3c117) = -0x6f;
    }
    break;
  case 0x1d:
  case 0x23:
  case 0x24:
    IO8(0x3c115) = 's';
    break;
  case 0x1f:
    IO8(0x3c115) = (IO8(0x3c104) & 0xf) + 0x50;
    break;
  default:
  }
  if (IO8(0x3c12b) == 0x33) {
    IO8(0x3c115) = -0x6e;
    IO8(0x3c116) = '\x03';
    IO8(0x3c118) = 0xc0;
    if (IO8(0x3c104) == 0x82) {
      IO8(0x3c117) = '\x12';
    }
    else {
      IO8(0x3c117) = '\x13';
    }
  }
  return;
}
