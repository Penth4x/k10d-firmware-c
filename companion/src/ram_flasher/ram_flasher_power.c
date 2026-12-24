/* Companion RAM Flasher — Power-Switch Debounce, RLT3 Delay & ASIC Shutdown (stock 0x0F88A6..0x0F890C). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "mb91f362_io.h"
#include "ram_flasher_impl.h"
#include "bits8.h"

/* @k10d FUN_000f88a6 @ 0x000f88a6
 * name: ram_flasher_wait_power_switch_off (wait for P1.2 power switch release with RLT3 debounce)
 * @end */
void ram_flasher_wait_power_switch_off(void)
{
  byte bVar1;

  BITS8(PCR1).b2 = 1;
  BITS8(DDR1).b2 = 0;
  ram_flasher_delay_rlt3(5);
  bVar1 = IO8(PDR1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(PDR1);
  }
  ram_flasher_delay_rlt3(0x30d3);
  bVar1 = IO8(PDR1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(PDR1);
  }
  ram_flasher_delay_rlt3(0x30d3);
  bVar1 = IO8(PDR1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(PDR1);
  }
  return;
}

/* @k10d FUN_000f88e8 @ 0x000f88e8
 * name: ram_flasher_delay_rlt3 (blocking one-shot delay using Reload Timer 3)
 * @end */
void ram_flasher_delay_rlt3(undefined2 reload_val)
{
  byte bVar1;

  IO16(RLT3_TMCSR) = 0;
  IO16(RLT3_TMRLR) = reload_val;
  IO16(RLT3_TMCSR) = 0x1803;
  bVar1 = IO8(RLT3_TMCSRL);
  while ((bVar1 & RLT_TMCSRL_UF) == 0) {
    bVar1 = IO8(RLT3_TMCSRL);
  }
  IO16(RLT3_TMCSR) = 0;
  return;
}

/* @k10d FUN_000f890c @ 0x000f890c
 * name: ram_flasher_asic_write_reg_a_hi (write upper nibble of ASIC reg 0x0A via 4-bit Port 0 bus)
 * @end */
void ram_flasher_asic_write_reg_a_hi(uint reg_val)
{
  byte bVar1;
  undefined1 saved_pfr0;

  saved_pfr0 = IO8(PFR0);
  IO8(PFR0) = 0;
  IO8(0x3c00b) = IO8(0x3c00b) & 0xf | (byte)(reg_val & 0xf0);
  bVar1 = IO8(PDR0);
  IO8(PDR0) = bVar1 & 0xe0 | 0x1a;
  BITS8(PDR0).b5 = 0;
  ram_flasher_delay_rlt3(5);
  bVar1 = IO8(PDR0);
  IO8(PDR0) = bVar1 | PDR0_ASIC_REG_STB;
  bVar1 = IO8(PDR0);
  IO8(PDR0) = bVar1 & 0xe0 | (byte)((int)(reg_val & 0xf0) >> 4) | PDR0_ASIC_HI_NIB;
  bVar1 = IO8(PDR0);
  IO8(PDR0) = bVar1 & 0xbf;
  ram_flasher_delay_rlt3(5);
  bVar1 = IO8(PDR0);
  IO8(PDR0) = bVar1 | PDR0_ASIC_WR_STB;
  IO8(PFR0) = saved_pfr0;
  return;
}
