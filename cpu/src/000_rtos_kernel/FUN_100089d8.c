/* @k10d FUN_100089d8 @ 0x100089d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 1040 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10008de6) overlaps instruction at (ram,0x10008de4)
    */
/* WARNING: Removing unreachable block (ram,0x100091d0) */
/* WARNING: Removing unreachable block (ram,0x100091e8) */
/* WARNING: Removing unreachable block (ram,0x100091f0) */
/* WARNING: Removing unreachable block (ram,0x10009214) */
/* WARNING: Removing unreachable block (ram,0x10009200) */
/* WARNING: Removing unreachable block (ram,0x1000921e) */
/* WARNING: Removing unreachable block (ram,0x10008de6) */
/* WARNING: Removing unreachable block (ram,0x10008e0c) */
/* WARNING: Removing unreachable block (ram,0x10008e1a) */
/* WARNING: Removing unreachable block (ram,0x10008eba) */
/* WARNING: Removing unreachable block (ram,0x10008ed2) */
/* WARNING: Removing unreachable block (ram,0x10008f14) */
/* WARNING: Removing unreachable block (ram,0x10008fda) */
/* WARNING: Removing unreachable block (ram,0x10008f22) */
/* WARNING: Removing unreachable block (ram,0x10008f38) */
/* WARNING: Removing unreachable block (ram,0x10008fc0) */
/* WARNING: Removing unreachable block (ram,0x10008fdc) */
/* WARNING: Removing unreachable block (ram,0x10008fee) */
/* WARNING: Removing unreachable block (ram,0x10009018) */
/* WARNING: Removing unreachable block (ram,0x10009020) */
/* WARNING: Removing unreachable block (ram,0x10009022) */
/* WARNING: Removing unreachable block (ram,0x10009032) */
/* WARNING: Removing unreachable block (ram,0x1000902a) */
/* WARNING: Removing unreachable block (ram,0x10009034) */
/* WARNING: Removing unreachable block (ram,0x1000903a) */
/* WARNING: Removing unreachable block (ram,0x10009040) */
/* WARNING: Removing unreachable block (ram,0x10009046) */
/* WARNING: Removing unreachable block (ram,0x1000904a) */
/* WARNING: Removing unreachable block (ram,0x1000904e) */
/* WARNING: Removing unreachable block (ram,0x10009052) */
/* WARNING: Removing unreachable block (ram,0x10009054) */
/* WARNING: Removing unreachable block (ram,0x10009062) */
/* WARNING: Removing unreachable block (ram,0x1000906a) */
/* WARNING: Removing unreachable block (ram,0x1000906c) */
/* WARNING: Removing unreachable block (ram,0x10009070) */
/* WARNING: Removing unreachable block (ram,0x10009078) */
/* WARNING: Removing unreachable block (ram,0x10009080) */
/* WARNING: Removing unreachable block (ram,0x10009084) */
/* WARNING: Removing unreachable block (ram,0x1000908a) */
/* WARNING: Removing unreachable block (ram,0x1000908e) */
/* WARNING: Removing unreachable block (ram,0x10009092) */
/* WARNING: Removing unreachable block (ram,0x10009096) */
/* WARNING: Removing unreachable block (ram,0x10009098) */
/* WARNING: Removing unreachable block (ram,0x100090ac) */
/* WARNING: Removing unreachable block (ram,0x100090b4) */
/* WARNING: Removing unreachable block (ram,0x100090b6) */
/* WARNING: Removing unreachable block (ram,0x100090c6) */
/* WARNING: Removing unreachable block (ram,0x100090be) */
/* WARNING: Removing unreachable block (ram,0x100090c8) */
/* WARNING: Removing unreachable block (ram,0x100090ce) */
/* WARNING: Removing unreachable block (ram,0x100090d4) */
/* WARNING: Removing unreachable block (ram,0x100090da) */
/* WARNING: Removing unreachable block (ram,0x100090de) */
/* WARNING: Removing unreachable block (ram,0x100090e2) */
/* WARNING: Removing unreachable block (ram,0x100090e6) */
/* WARNING: Removing unreachable block (ram,0x100090e8) */
/* WARNING: Removing unreachable block (ram,0x100090f6) */
/* WARNING: Removing unreachable block (ram,0x100090fe) */
/* WARNING: Removing unreachable block (ram,0x10009100) */
/* WARNING: Removing unreachable block (ram,0x10009104) */
/* WARNING: Removing unreachable block (ram,0x1000910c) */
/* WARNING: Removing unreachable block (ram,0x10009114) */
/* WARNING: Removing unreachable block (ram,0x10009118) */
/* WARNING: Removing unreachable block (ram,0x1000911e) */
/* WARNING: Removing unreachable block (ram,0x10009122) */
/* WARNING: Removing unreachable block (ram,0x10009126) */
/* WARNING: Removing unreachable block (ram,0x1000912a) */
/* WARNING: Removing unreachable block (ram,0x1000912c) */
/* WARNING: Removing unreachable block (ram,0x10009140) */
/* WARNING: Removing unreachable block (ram,0x10009148) */
/* WARNING: Removing unreachable block (ram,0x1000914a) */
/* WARNING: Removing unreachable block (ram,0x1000915a) */
/* WARNING: Removing unreachable block (ram,0x10009152) */
/* WARNING: Removing unreachable block (ram,0x1000915c) */
/* WARNING: Removing unreachable block (ram,0x10009162) */
/* WARNING: Removing unreachable block (ram,0x10009168) */
/* WARNING: Removing unreachable block (ram,0x1000916e) */
/* WARNING: Removing unreachable block (ram,0x10009172) */
/* WARNING: Removing unreachable block (ram,0x10009176) */
/* WARNING: Removing unreachable block (ram,0x1000917a) */
/* WARNING: Removing unreachable block (ram,0x1000917c) */
/* WARNING: Removing unreachable block (ram,0x1000918a) */
/* WARNING: Removing unreachable block (ram,0x10009192) */
/* WARNING: Removing unreachable block (ram,0x10009194) */
/* WARNING: Removing unreachable block (ram,0x10009198) */
/* WARNING: Removing unreachable block (ram,0x100091a0) */
/* WARNING: Removing unreachable block (ram,0x100091a8) */
/* WARNING: Removing unreachable block (ram,0x100091ac) */
/* WARNING: Removing unreachable block (ram,0x100091b2) */
/* WARNING: Removing unreachable block (ram,0x100091b6) */
/* WARNING: Removing unreachable block (ram,0x100091ba) */
/* WARNING: Removing unreachable block (ram,0x100091be) */
/* WARNING: Removing unreachable block (ram,0x100091c0) */

void FUN_100089d8(int param_1,uint32_t param_2,uint param_3)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  uintptr_t sp;
  /* stock frame offsets 0x918..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_918;
    uint32_t uStack_914;
    char acStack_910[2316];
  } frame_;
  if (param_1 < 0x20) {
    (*(code *)0x80001512/*SDRAM*/)();
    return;
  }
  if (0xb0 < param_1) {
    (*(code *)0x80001512/*SDRAM*/)();
    return;
  }
  if (param_3 == 0xffff) {
    frame_.uStack_914 = 0;
    frame_.uStack_918 = 0x80;
  }
  else {
    iVar5 = (param_3 & 0xffff) * 3;
    frame_.uStack_914 = (uint)*(byte *)(iVar5 + -0x7fffbe0c);
    frame_.uStack_918 = (uint)*(byte *)(iVar5 + -0x7fffbe0a);
  }
  pcVar3 = frame_.acStack_910;
  cVar1 = *(char *)(*(int *)((param_1 + -0x20) * 4 + -0x7fffbfac) + -0x7fffe604);
  if (cVar1 == '\x0f') {
    iVar5 = 2;
    do {
      *pcVar3 = '\0';
      pcVar3[1] = '\0';
      pcVar3[2] = '\0';
      pcVar3[3] = '\0';
      iVar5 = iVar5 + -1;
      pcVar3 = pcVar3 + 4;
    } while (-1 < iVar5);
    (*(code *)0x800010aa/*SDRAM*/)();
    return;
  }
  if (cVar1 == '\f') {
    iVar5 = 1;
    do {
      *pcVar3 = '\0';
      pcVar3[1] = '\0';
      pcVar3[2] = '\0';
      iVar5 = iVar5 + -1;
      pcVar3 = pcVar3 + 3;
    } while (-1 < iVar5);
    (*(code *)0x800010aa/*SDRAM*/)();
    return;
  }
  if (cVar1 == '\x03') {
    frame_.acStack_910[0] = '\0';
    frame_.acStack_910[1] = 0;
    frame_.acStack_910[2] = 0;
    (*(code *)0x800010ae/*SDRAM*/)();
    return;
  }
  if (cVar1 == -0x34) {
    frame_.acStack_910[0] = -0x56;
    frame_.acStack_910[1] = 0xaa;
    frame_.acStack_910[2] = 0xaa;
    (*(code *)0x800010aa/*SDRAM*/)();
    return;
  }
  if (cVar1 == -0x40) {
    frame_.acStack_910[0] = 'U';
    frame_.acStack_910[1] = 0x55;
    frame_.acStack_910[2] = 0x55;
    (*(code *)0x800010ae/*SDRAM*/)();
    return;
  }
  if (cVar1 == -4) {
    frame_.acStack_910[0] = -0x56;
    frame_.acStack_910[1] = 0xaa;
    (*(code *)0x800010ae/*SDRAM*/)();
    return;
  }
  if (cVar1 != -0xd) {
    if (cVar1 == -0x10) {
      frame_.acStack_910[0] = '\0';
      frame_.acStack_910[1] = 0;
      (*(code *)0x800010ae/*SDRAM*/)();
      return;
    }
    if (cVar1 == -1) {
      pcVar4 = (char *)((int)&frame_.uStack_918 + 2);
      iVar5 = 2;
      do {
        *pcVar3 = *pcVar4;
        pcVar3[1] = pcVar4[1];
        pcVar3[2] = pcVar4[2];
        pcVar3[3] = pcVar4[3];
        pcVar3 = pcVar3 + 4;
        iVar5 = iVar5 + -1;
        pcVar4 = pcVar4 + 4;
      } while (-1 < iVar5);
      uVar2 = 0xc;
    }
    else if (cVar1 == -0x31) {
      pcVar4 = (char *)((int)&frame_.uStack_918 + 2);
      iVar5 = 1;
      do {
        *pcVar3 = *pcVar4;
        pcVar3[1] = pcVar4[1];
        pcVar3[2] = pcVar4[2];
        pcVar3 = pcVar3 + 3;
        iVar5 = iVar5 + -1;
        pcVar4 = pcVar4 + 3;
      } while (-1 < iVar5);
      uVar2 = 6;
    }
    else if (cVar1 == '?') {
      frame_.acStack_910[0] = '\0';
      frame_.acStack_910[0] = '\0';
      frame_.acStack_910[1] = (uint8_t)frame_.uStack_918;
      frame_.acStack_910[2] = 0;
      uVar2 = 3;
    }
    else if (cVar1 == '<') {
      frame_.acStack_910[0] = '\0';
      frame_.acStack_910[0] = '\0';
      frame_.acStack_910[1] = (uint8_t)frame_.uStack_918;
      uVar2 = 2;
    }
    else if (cVar1 == -0x3d) {
      pcVar4 = (char *)((int)&frame_.uStack_918 + 2);
      iVar5 = 1;
      do {
        *pcVar3 = *pcVar4;
        pcVar3[1] = pcVar4[1];
        pcVar3[2] = pcVar4[2];
        pcVar3 = pcVar3 + 3;
        iVar5 = iVar5 + -1;
        pcVar4 = pcVar4 + 3;
      } while (-1 < iVar5);
      uVar2 = 6;
    }
    else if (cVar1 == '3') {
      frame_.acStack_910[0] = '\0';
      frame_.acStack_910[1] = 0;
      frame_.acStack_910[2] = (uint8_t)frame_.uStack_914;
      uVar2 = 3;
    }
    else {
      frame_.acStack_910[0] = cVar1;
      uVar2 = 1;
    }
    if (5 < uVar2) {
      (*(code *)0x80000e16/*SDRAM*/)();
      return;
    }
    (*(code *)0x80000e20/*SDRAM*/)();
    return;
  }
  frame_.acStack_910[0] = 'U';
  frame_.acStack_910[1] = 0x55;
  (*(code *)0x800010ae/*SDRAM*/)();
  return;
}
