/* Target #112 Phase B: PrimeJpegCodecDriver (cls_105a2450, 0x14 B, 52 methods).
 * 0x10452a78..0x104536e2 — Milbeaut PRIME JPEG codec DMA, I/F control, and core driver.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "prime_jpeg_codec_driver.h"

/* @k10d cls_105a2450_new @ 0x10452a78
 * name: verified (PrimeJpegCodecDriver ctor; 0x14 B, vtables 0x105a2450 / 0x105a2480)
 * unit: hardware
 * @end */
PrimeJpegCodecDriver *prime_jpeg_codec_driver_new(PrimeJpegCodecDriver *self)
{
    if ((self != (PrimeJpegCodecDriver *)0) ||
        (self = (PrimeJpegCodecDriver *)heap_alloc((void *)sizeof(PrimeJpegCodecDriver)),
         self != (PrimeJpegCodecDriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a2450U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2480U/*ROM*/;
    }
    return self;
}

/* @k10d cls_105a2450_delete @ 0x10452ab8
 * name: verified (PrimeJpegCodecDriver dtor; vtables 0x105a2450 / 0x105a2480)
 * unit: hardware
 * @end */
void prime_jpeg_codec_driver_delete(PrimeJpegCodecDriver *self, uint flags)
{
    if (self != (PrimeJpegCodecDriver *)0) {
        self->base.base.vtable = 0x105a2450U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2480U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d virtual_slot_two_stub @ 0x10452afa
 * name: verified (PrimeJpegCodecDriver vslot ret 1 a)
 * unit: hardware
 * @end */
uint32_t prime_jpeg_codec_driver_vslot_ret1_a(void)
{
    return 1U;
}

/* @k10d return_constant_one_10452afe @ 0x10452afe
 * name: verified (PrimeJpegCodecDriver vslot ret 1 b)
 * unit: hardware
 * @end */
uint32_t prime_jpeg_codec_driver_vslot_ret1_b(void)
{
    return 1U;
}

/* @k10d empty_stub_10452b02 @ 0x10452b02
 * name: verified (PrimeJpegCodecDriver vslot bare-ret nop)
 * unit: hardware
 * @end */
uint32_t prime_jpeg_codec_driver_vslot_nop(uint32_t arg)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return arg;
}

/* @k10d call_virtual_slot_two_on_member_10452b04 @ 0x10452b04
 * name: verified (PrimeJpegCodecDriver IRQ dispatch to irq_slot)
 * unit: hardware
 * @end */
void prime_jpeg_codec_driver_on_irq(PrimeJpegCodecDriver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
}

/* @k10d FUN_10452b14 @ 0x10452b14
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452b14(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = DAT_40030f00;
  uVar2 = DAT_40030f20;
  if (param_2 == 0) {
    DAT_40030f00 = uVar1 & 0x3fd;
    DAT_40030f20 = uVar2 & 0xf;
  }
  else {
    DAT_40030f00 = uVar1 & 0x3fd | 0x4000;
    DAT_40030f20 = uVar2 & 0xf | 0x4000;
  }
  return;
}


/* @k10d FUN_10452bc4 @ 0x10452bc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452bc4(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f00;
  uVar1 = uVar1 & 0xc0fd;
  if (param_2 == 0) {
    DAT_40030f00 = uVar1 | 0x200;
  }
  else if (param_2 == 1) {
    DAT_40030f00 = uVar1;
  }
  else if (param_2 == 2) {
    DAT_40030f00 = uVar1 | 0x100;
  }
  return;
}


/* @k10d FUN_10452c52 @ 0x10452c52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452c52(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f00;
  uVar1 = uVar1 & 0xc33d;
  if (param_2 == 2) {
    DAT_40030f00 = uVar1 | 0x80;
  }
  else if (param_2 == 3) {
    DAT_40030f00 = uVar1 | 0xc0;
  }
  else {
    DAT_40030f00 = uVar1;
  }
  return;
}


/* @k10d FUN_10452ce6 @ 0x10452ce6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452ce6(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f00;
  uVar1 = uVar1 & 0xc3cd;
  if (param_2 == 0) {
    DAT_40030f00 = uVar1;
  }
  else if (param_2 == 1) {
    DAT_40030f00 = uVar1 | 0x10;
  }
  else if (param_2 == 2) {
    DAT_40030f00 = uVar1 | 0x20;
  }
  else if (param_2 == 3) {
    DAT_40030f00 = uVar1 | 0x30;
  }
  return;
}


/* @k10d FUN_10452d50 @ 0x10452d50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_jpeg_dma_10452d50(PrimeJpegCodecDriver *param_x0)
{
  ushort uVar1;
  ushort uVar2;
  uint32_t uVar3;
  
  uVar1 = DAT_40030f00;
  uVar2 = uVar1 & 0x30;
  uVar3 = 0;
  if ((uVar1 & 0x30) == 0) {
    uVar3 = 0;
  }
  else if (uVar2 == 0x10) {
    uVar3 = 1;
  }
  else if (uVar2 == 0x20) {
    uVar3 = 2;
  }
  else if (uVar2 == 0x30) {
    uVar3 = 3;
  }
  return uVar3;
}


/* @k10d FUN_10452d86 @ 0x10452d86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452d86(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f00;
  uVar1 = uVar1 & 0xc3f1;
  if (param_2 == 0) {
    DAT_40030f00 = uVar1;
  }
  else if (param_2 == 1) {
    DAT_40030f00 = uVar1 | 4;
  }
  else if (param_2 == 2) {
    DAT_40030f00 = uVar1 | 8;
  }
  else if (param_2 == 3) {
    DAT_40030f00 = uVar1 | 0xc;
  }
  return;
}


/* @k10d FUN_10452e22 @ 0x10452e22
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452e22(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = DAT_40030f00;
  uVar2 = DAT_40030f20;
  if (param_2 == 0) {
    DAT_40030f00 = uVar1 & 0xc3fc | 1;
    DAT_40030f20 = uVar2 & 0xc00e | 1;
  }
  else {
    DAT_40030f00 = uVar1 & 0xc3fc;
    DAT_40030f20 = uVar2 & 0xc00e;
  }
  return;
}


/* @k10d FUN_10452eae @ 0x10452eae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452eae(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f20;
  uVar1 = uVar1 & 0xc003;
  if (param_2 == 0) {
    DAT_40030f20 = uVar1;
  }
  else if (param_2 == 1) {
    DAT_40030f20 = uVar1 | 4;
  }
  else if (param_2 == 2) {
    DAT_40030f20 = uVar1 | 8;
  }
  else if (param_2 == 3) {
    DAT_40030f20 = uVar1 | 0xc;
  }
  return;
}


/* @k10d FUN_10452f4a @ 0x10452f4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452f4a(PrimeJpegCodecDriver *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f20;
  uVar1 = uVar1 & 0xc00d;
  if (param_2 != 0) {
    uVar1 = uVar1 | 2;
  }
  DAT_40030f20 = uVar1;
  return;
}


/* @k10d FUN_10452f92 @ 0x10452f92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452f92(PrimeJpegCodecDriver *param_1, ushort param_2)
{
  DAT_40030f02 = param_2 & 0x1ff0;
  return;
}


/* @k10d FUN_10452fb4 @ 0x10452fb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452fb4(PrimeJpegCodecDriver *param_1, ushort param_2)
{
  DAT_40030f08 = param_2 & 0x1ff0;
  return;
}


/* @k10d FUN_10452fd6 @ 0x10452fd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452fd6(PrimeJpegCodecDriver *param_1, ushort param_2)
{
  DAT_40030f04 = param_2 & 0x1ff0;
  return;
}


/* @k10d FUN_10452ff8 @ 0x10452ff8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10452ff8(PrimeJpegCodecDriver *param_1, ushort param_2)
{
  DAT_40030f06 = param_2 & 0xff8;
  return;
}


/* @k10d FUN_1045302c @ 0x1045302c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_1045302c(PrimeJpegCodecDriver *param_1, uint param_2)
{
  DAT_40030f10 = param_2 & 0x3ffffff0;
  return;
}


/* @k10d FUN_10453050 @ 0x10453050
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10453050(PrimeJpegCodecDriver *param_1, uint param_2)
{
  DAT_40030f14 = param_2 & 0x3ffffff0;
  return;
}


/* @k10d FUN_10453074 @ 0x10453074
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10453074(PrimeJpegCodecDriver *param_1, uint param_2)
{
  DAT_40030f18 = param_2 & 0x3ffffff0;
  return;
}


/* @k10d FUN_10453098 @ 0x10453098
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_10453098(PrimeJpegCodecDriver *param_1, ushort param_2)
{
  DAT_40030f24 = param_2 & 0x7fff;
  return;
}


/* @k10d FUN_104530a8 @ 0x104530a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort prime_jpeg_dma_104530a8(PrimeJpegCodecDriver *param_x0)
{
  ushort uVar1;
  
  uVar1 = DAT_40030f24;
  return uVar1 & 0x7fff;
}


/* @k10d FUN_104530cc @ 0x104530cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10452b04 0x10452b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_dma_104530cc(PrimeJpegCodecDriver *param_1, uint param_2)
{
  DAT_40030f28 = param_2 & 0x3ffffff0;
  return;
}


/* @k10d set_bit_14_in_ram40030400 @ 0x104530f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_jpeg_if_set_bit14(PrimeJpegIfCtrl *param_1, int param_2)
{
  uRam40030400 = uRam40030400 & 0x383f;
  if (param_2 != 0) {
    uRam40030400 = uRam40030400 | 0x4000;
  }
  return;
}


/* @k10d FUN_1045312e @ 0x1045312e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_jpeg_if_1045312e(PrimeJpegIfCtrl *param_x0)
{
  ushort uVar1;
  uint32_t uVar2;
  
  uVar1 = (*(volatile ushort *)0x40030400);
  uVar2 = 0;
  if ((uVar1 & 0xc000) == 0x8000) {
    uVar2 = 0;
  }
  else if ((uVar1 & 0xc000) == 0xc000) {
    uVar2 = 1;
  }
  return uVar2;
}


/* @k10d FUN_10453156 @ 0x10453156
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_if_10453156(PrimeJpegIfCtrl *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = (*(volatile uint16_t *)0x40030400);
  uVar1 = uVar1 & 0xd83f;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  (*(volatile uint16_t *)0x40030400) = uVar1;
  return;
}


/* @k10d FUN_1045318c @ 0x1045318c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool prime_jpeg_if_1045318c(PrimeJpegIfCtrl *param_x0)
{
  ushort uVar1;
  
  uVar1 = (*(volatile uint16_t *)0x40030400);
  return (uVar1 & 0x2000) != 0;
}


/* @k10d FUN_104531a2 @ 0x104531a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_if_104531a2(PrimeJpegIfCtrl *param_1, int param_2)
{
  ushort uVar1;
  
  uVar1 = (*(volatile uint16_t *)0x40030400);
  uVar1 = uVar1 & 0xe83f;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x1000;
  }
  (*(volatile uint16_t *)0x40030400) = uVar1;
  return;
}


/* @k10d FUN_104532f4 @ 0x104532f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_104532f4(PrimeJpegCore *param_1, uint32_t param_2)
{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0xf8;
  switch(param_2) {
  case 0:
    DAT_40030000 = bVar1;
    break;
  case 1:
    DAT_40030000 = bVar1 | 1;
    break;
  case 2:
    DAT_40030000 = bVar1 | 2;
    break;
  case 3:
    DAT_40030000 = bVar1 | 3;
    break;
  case 4:
    DAT_40030000 = bVar1 | 4;
    break;
  case 6:
    DAT_40030000 = bVar1 | 6;
  default:
    break;
  }
  return;
}


/* @k10d FUN_1045334e @ 0x1045334e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_jpeg_core_1045334e(PrimeJpegCore *param_x0)
{
  byte bVar1;
  uint32_t uVar2;
  
  bVar1 = DAT_40030000;
  uVar2 = 0;
  switch(bVar1 & 7) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    uVar2 = 2;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 6:
    uVar2 = 6;
  }
  return uVar2;
}


/* @k10d FUN_10453384 @ 0x10453384
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_10453384(PrimeJpegCore *param_1, int param_2)
{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0xf7;
  if (param_2 == 0) {
    bVar1 = bVar1 | 8;
  }
  DAT_40030000 = bVar1;
  return;
}


/* @k10d FUN_104533bc @ 0x104533bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_104533bc(PrimeJpegCore *param_1, int param_2)
{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0xef;
  if (param_2 != 0) {
    bVar1 = bVar1 | 0x10;
  }
  DAT_40030000 = bVar1;
  return;
}


/* @k10d FUN_104533f4 @ 0x104533f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_104533f4(PrimeJpegCore *param_1, int param_2)
{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  if (param_2 == 0) {
    DAT_40030000 = bVar1 & 0x9f;
  }
  else {
    DAT_40030000 = bVar1 & 0x9f | 0x20;
  }
  return;
}


/* @k10d FUN_1045342e @ 0x1045342e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_bit_14_in_ram40030400 0x104530f0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_1045342e(PrimeJpegCore *param_1, int param_2)
{
  byte bVar1;
  
  bVar1 = DAT_40030000;
  bVar1 = bVar1 & 0x7f;
  if (param_2 != 0) {
    bVar1 = bVar1 | 0x80;
  }
  DAT_40030000 = bVar1;
  return;
}


/* @k10d set_ram_flag_40030001 @ 0x10453466
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_jpeg_core_set_start_flag(PrimeJpegCore *param_1, int param_2)
{
  if (param_2 == 0) {
    bRam40030001 = 0;
  }
  else {
    bRam40030001 = 1;
  }
  return;
}


/* @k10d FUN_10453492 @ 0x10453492
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_10453492(PrimeJpegCore *param_1, int param_2)
{
  if (param_2 == 0) {
    (*(volatile uint8_t *)0x40030001) = 0;
  }
  else {
    (*(volatile uint8_t *)0x40030001) = 4;
  }
  return;
}


/* @k10d FUN_104534a8 @ 0x104534a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_104534a8(PrimeJpegCore *param_1, int param_2)
{
  if (param_2 == 0) {
    (*(volatile uint8_t *)0x40030001) = 0;
  }
  else {
    (*(volatile uint8_t *)0x40030001) = 0x80;
  }
  return;
}


/* @k10d FUN_104534d2 @ 0x104534d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_104534d2(PrimeJpegCore *param_1, byte param_2, byte param_3, byte param_4, char param_5)
{
  DAT_40030003 = param_2 & 3 | (param_3 & 3) << 2 | (param_4 & 3) << 4 | param_5 << 6;
  return;
}


/* @k10d FUN_1045350a @ 0x1045350a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_1045350a(PrimeJpegCore *param_1, byte param_2, byte param_3, byte param_4, byte param_5)
{
  byte bVar1;
  
  bVar1 = DAT_40030004;
  DAT_40030004 = bVar1 & 0xaa |
                 param_2 & 1 | (param_3 & 1) << 2 | (param_4 & 1) << 4 | (param_5 & 1) << 6;
  return;
}


/* @k10d FUN_10453546 @ 0x10453546
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_10453546(PrimeJpegCore *param_1, byte param_2, byte param_3, byte param_4, char param_5)
{
  byte bVar1;
  
  bVar1 = DAT_40030004;
  DAT_40030004 = bVar1 & 0x55 |
                 (param_2 & 1) << 1 | (param_3 & 1) << 3 | (param_4 & 1) << 5 | param_5 << 7;
  return;
}


/* @k10d FUN_104535dc @ 0x104535dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_104535dc(PrimeJpegCore *param_1, uint32_t param_2)
{
  DAT_40030005 = (char)((uint)param_2 >> 8);
  DAT_40030006 = (char)param_2;
  return;
}


/* @k10d FUN_10453606 @ 0x10453606
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_10453606(PrimeJpegCore *param_1, uint32_t param_2)
{
  DAT_40030007 = (char)((uint)param_2 >> 8);
  DAT_40030008 = (char)param_2;
  return;
}


/* @k10d FUN_1045361a @ 0x1045361a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10453606 0x10453606)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t prime_jpeg_core_1045361a(PrimeJpegCore *param_x0)
{
  uint32_t hi;
  /* two byte registers, read high byte first as stock does (ldub 0x40030007, then ldub 0x40030008) */
  hi = *(volatile uint8_t *)0x40030007;
  return (uint16_t)((hi << 8) | *(volatile uint8_t *)0x40030008);
}


/* @k10d FUN_10453630 @ 0x10453630
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_10453630(PrimeJpegCore *param_1, uint32_t param_2)
{
  DAT_40030009 = (char)((uint)param_2 >> 8);
  DAT_4003000a = (char)param_2;
  return;
}


/* @k10d FUN_10453644 @ 0x10453644
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10453630 0x10453630)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t prime_jpeg_core_10453644(PrimeJpegCore *param_x0)
{
  uint32_t hi;
  /* two byte registers, read high byte first as stock does (ldub 0x40030009, then ldub 0x4003000a) */
  hi = *(volatile uint8_t *)0x40030009;
  return (uint16_t)((hi << 8) | *(volatile uint8_t *)0x4003000a);
}


/* @k10d FUN_1045365a @ 0x1045365a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint prime_jpeg_core_1045365a(PrimeJpegCore *param_x0)
{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar1 = DAT_4003000b;
  bVar2 = DAT_4003000c;
  bVar3 = DAT_4003000d;
  return (uint)bVar1 << 0x10 | (uint)bVar2 << 8 | (uint)bVar3;
}


/* @k10d FUN_10453676 @ 0x10453676
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
byte prime_jpeg_core_10453676(PrimeJpegCore *param_x0)
{
  byte bVar1;
  
  bVar1 = DAT_40030010;
  return bVar1 & 0xf;
}


/* @k10d FUN_10453698 @ 0x10453698
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_jpeg_core_10453698(PrimeJpegCore *param_1, int param_2)
{
  if (param_2 == 2) {
    DAT_40030012 = 2;
  }
  else {
    DAT_40030012 = 1;
  }
  return;
}


/* @k10d FUN_104536d8 @ 0x104536d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t prime_jpeg_core_104536d8(PrimeJpegCore *param_x0)
{
  uint8_t uVar1;
  
  uVar1 = DAT_40030013;
  return uVar1;
}


/* @k10d FUN_104536e2 @ 0x104536e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 114 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_jpeg_core_104536e2(PrimeJpegCore *param_1, uint32_t param_2)
{
  volatile void *puVar1;
  
  puVar1 = (volatile void *)0x0;
  switch(param_2) {
  case 0:
    puVar1 = (volatile void *)&DAT_40030100;
    break;
  case 1:
    puVar1 = (volatile void *)&DAT_40030140;
    break;
  case 2:
    puVar1 = (volatile void *)&DAT_40030180;
    break;
  case 3:
    puVar1 = (volatile void *)&DAT_400301c0;
    break;
  case 4:
    puVar1 = (volatile void *)&DAT_40030200;
    break;
  case 5:
    puVar1 = (volatile void *)&DAT_40030210;
    break;
  case 6:
    puVar1 = (volatile void *)&DAT_40030220;
    break;
  case 7:
    puVar1 = (volatile void *)&DAT_40030230;
    break;
  case 8:
    puVar1 = (volatile void *)&DAT_40030300;
    break;
  case 9:
    puVar1 = (volatile void *)&DAT_40030310;
    break;
  case 10:
    puVar1 = (volatile void *)&DAT_40030320;
    break;
  case 0xb:
    puVar1 = (volatile void *)&DAT_40030330;
  default:
    break;
  }
  return puVar1;
}
