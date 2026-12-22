/* ---------------------------------------------------------------------------
 * dbg_lcd_console.c — DbgLcdConsole (640x480 YUV420 debug/service-menu LCD text console + 12x24 ROM font renderer), 24 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_blocks_b.h"
#include "gpio_pin_driver.h"
#include "rtos_heap_pool.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "dbg_lcd_console.h"
#include "service_registry.h"
#include "lcd_timing_driver.h"
#include "osd_layer_regs_driver.h"
#include "spi_reg_driver.h"

/* @k10d dbg_lcd_console_init_panel @ 0x104854fc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object at pvRam800102c4 by calling a virtual method and a series of
 *   setter functions with specific parameters.
 * summary:
 *   The function retrieves a pointer from nv_settings_subsystem_get_instance and calls nv_settings_mgr_get_module
 *   on a member at offset 4. It then performs a virtual call on the object at pvRam800102c4
 *   using a slot derived from offset 0x1c. Finally, it calls a sequence of functions
 *   (copy_bytes_into_struct_offset, init_struct_with_copy_and_flag,
 *   set_bit5_at_offset_0x2a, dispatch_on_flag_param, call_helper_with_flag_one_104436aa,
 *   clamp_and_write_byte_field) passing the object pointer and various integer constants
 *   (0x5d, 0, 1), followed by a call to check_kernel_call_success_10459fea with 100.
 * @end */
void dbg_lcd_console_init_panel(void)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar2 + 4),7);
  uVar3 = return_sram_address_10436cf4();
  (((vtbl_entry*)(*(int *)((int)pvRam800102c4 + 4)))[3].fn)
            ((int)pvRam800102c4 + (int)((vtbl_entry*)(*(int *)((int)pvRam800102c4 + 4)))[3].adj,0);
  pvVar1 = (void *)((uintptr_t)(pvRam800102c4));
  iVar2 = add_four_to_param(uVar3);
  spi_reg_driver_load_shadow((SpiRegDriver *)pvVar1, (const uint8_t *)(uintptr_t)iVar2, 0x5d);
  spi_reg_driver_upload_shadow((SpiRegDriver *)(uintptr_t)pvRam800102c4);
  spi_reg_driver_set_reg20_bit5((SpiRegDriver *)(uintptr_t)pvRam800102c4, 0);
  spi_reg_driver_set_panel_power((SpiRegDriver *)(uintptr_t)pvRam800102c4, 1);
  spi_reg_driver_panel_on((SpiRegDriver *)(uintptr_t)pvRam800102c4);
  spi_reg_driver_set_brightness_offset((SpiRegDriver *)(uintptr_t)pvRam800102c4, 1);
  check_kernel_call_success_10459fea(0x64);
  return;
}

/* @k10d dbg_lcd_console_init_fb_geom @ 0x1048559e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_init_fb_geom(void)

{
  int iVar1;
  void *pvVar2;
  
  uRam800102cc = 0x280;
  uRam800102ce = 0x1e0;
  pvVar2 = (void *)service_registry_get_instance();
  _DAT_800102bc/*SDRAM*/ = service_registry_lookup(pvVar2,0xa3);
  uRam800102b4 = osd_layer_b_read_y_base();
  uRam800102b4 = uRam800102b4 | 0x80000000/*SDRAM*/;
  _DAT_800102a0/*SDRAM*/ = uRam800102b4;
  iVar1 = ((int)(uint)uRam800102cc >> 1) * ((int)(uint)uRam800102ce >> 1);
  iRam800102a4 = uRam800102b4 + (uint)uRam800102cc * (uint)uRam800102ce;
  _DAT_800102a8/*SDRAM*/ = iRam800102a4 + iVar1;
  _DAT_800102ac/*SDRAM*/ = _DAT_800102a8/*SDRAM*/ + iVar1;
  return;
}

/* @k10d dbg_lcd_console_init_fb_pools @ 0x10485626
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes two large memory pools for image data, setting up pointers
 *   and calling initialization routines.
 * summary:
 *   The function retrieves a system object and queries it for four parameters (0xa3, 0xa2,
 *   0xa9, 0x30). It then allocates two 0x96000-byte blocks from the system heap. It
 *   initializes these blocks with a specific pattern of zeros and 0x80 bytes in 5-byte
 *   chunks. It stores the pointers and offsets in global variables (0x800102a0-0x800102e0)
 *   and calls four unknown initialization functions (clear_four_status_flags,
 *   reset_object_fields_to_defaults, call_subroutine_with_zero,
 *   dbg_lcd_console_bind_layer_b, dbg_lcd_console_flush_display). The large allocation size
 *   and pattern suggest preparation for image processing buffers.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_init_fb_pools(void)

{
  int iVar1;
  void *pvVar2;
  uint8_t *puVar3;
  
  pvVar2 = (void *)service_registry_get_instance();
  _DAT_800102bc/*SDRAM*/ = service_registry_lookup(pvVar2,0xa3);
  uRam800102c0 = service_registry_lookup(pvVar2,0xa2);
  uRam800102c4 = service_registry_lookup(pvVar2,0xa9);
  uRam800102c8 = service_registry_lookup(pvVar2,0x30);
  pvVar2 = (void *)get_system_heap();
  puRam800102e0 = (uint8_t *)mempool_get_block(pvVar2,(void *)0x96000,0);
  pvVar2 = (void *)get_system_heap();
  puVar3 = (uint8_t *)mempool_get_block(pvVar2,(void *)0x96000,0);
  iVar1 = 0xefff;
  puRam800102dc = puVar3;
  do {
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3[4] = 0;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  iVar1 = 0x3bff;
  do {
    *puVar3 = 0x80;
    puVar3[1] = 0x80;
    puVar3[2] = 0x80;
    puVar3[3] = 0x80;
    puVar3[4] = 0x80;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  iVar1 = 0x3bff;
  do {
    *puVar3 = 0x80;
    puVar3[1] = 0x80;
    puVar3[2] = 0x80;
    puVar3[3] = 0x80;
    puVar3[4] = 0x80;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  iVar1 = 0x77ff;
  do {
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3[4] = 0;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  iVar1 = 0xefff;
  puRam800102b8 = puRam800102e0;
  puVar3 = puRam800102e0;
  do {
    *puVar3 = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[3] = 0;
    puVar3[4] = 0;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  iVar1 = 0x3bff;
  do {
    *puVar3 = 0x80;
    puVar3[1] = 0x80;
    puVar3[2] = 0x80;
    puVar3[3] = 0x80;
    puVar3[4] = 0x80;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  iVar1 = 0x3bff;
  do {
    *puVar3 = 0x80;
    puVar3[1] = 0x80;
    puVar3[2] = 0x80;
    puVar3[3] = 0x80;
    puVar3[4] = 0x80;
    iVar1 = iVar1 + -1;
    puVar3 = puVar3 + 5;
  } while (-1 < iVar1);
  uRam800102cc = 0x280;
  uRam800102ce = 0x1e0;
  puRam800102b4 = puRam800102dc;
  _DAT_800102a0/*SDRAM*/ = (uintptr_t)(puRam800102dc);
  puRam800102a4 = puRam800102dc + 0x4b000;
  _DAT_800102a8/*SDRAM*/ = (uintptr_t)(puRam800102dc + 0x5dc00);
  _DAT_800102ac/*SDRAM*/ = (uintptr_t)(puRam800102dc + 0x70800);
  puRam800102b0 = puRam800102b8;
  lcd_timing_soft_reset(uRam800102c0);
  osd_layer_reset_defaults(_DAT_800102bc/*SDRAM*/);
  lcd_timing_disable_output(uRam800102c0);
  dbg_lcd_console_bind_layer_b();
  dbg_lcd_console_flush_display();
  return;
}

/* @k10d dbg_lcd_console_flush_display @ 0x10485842
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_flush_display(void)

{
  osd_layer_b_enable_default_alpha(_DAT_800102bc/*SDRAM*/);
  return;
}

/* @k10d dbg_lcd_console_bind_layer_b @ 0x10485858
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_bind_layer_b(void)

{
  osd_layer_a_set_frame(_DAT_800102bc/*SDRAM*/,uRam800102b0);
  display_set_layer_b_frame(_DAT_800102bc/*SDRAM*/,_DAT_800102a0/*SDRAM*/);
  return;
}

/* @k10d dbg_lcd_console_set_bg_color @ 0x1048588c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Indexes a 3-byte table by param_1, packs the bytes into a 32-bit value with the sign
 *   bit set, and passes it to a function pointer at 0x104454b8.
 * summary:
 *   The function takes the lower 16 bits of param_1, multiplies by 3 to index into a table
 *   at 0x105ab968. It reads three bytes from this offset, packs them into a 32-bit integer,
 *   and ORs with 0x80000000. This value is passed as the second argument to a function
 *   pointer stored at 0x104454b8, with _DAT_800102bc as the first argument. No camera-
 *   specific subsystem is identifiable from the code alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_set_bg_color(uint param_1)

{
  int iVar1;
  
  iVar1 = (param_1 & 0xffff) * 3;
  osd_layer_a_write_border_color
            (_DAT_800102bc/*SDRAM*/,
             CONCAT21(CONCAT11(*(uint8_t *)(iVar1 + 0x105ab968/*ROM*/),
                               *(uint8_t *)(iVar1 + 0x105ab96a/*ROM*/)),
                      *(uint8_t *)(iVar1 + 0x105ab969/*ROM*/)) | 0x80000000/*SDRAM*/);
  return;
}

/* @k10d dbg_lcd_console_set_mode_lcd @ 0x104858ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions, passing two RAM values and one DAT global as arguments.
 * summary:
 *   The function is a thin wrapper that calls set_flag_with_notify with pvRam800102c8,
 *   write_fixed_register_values_10446024 with uRam800102c0, and call_subroutine_with_0x8000
 *   with _DAT_800102bc. It performs no local computation or state modification beyond these
 *   calls. The specific roles of the callees and the DAT global are unknown from the
 *   provided context.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_set_mode_lcd(void)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((void *)pvRam800102c8));
  lcd_timing_configure_lcd_ntsc(uRam800102c0);
  osd_layer_latch_output_mode_8000(_DAT_800102bc/*SDRAM*/);
  return;
}

/* @k10d dbg_lcd_console_set_mode_ntsc @ 0x10485904
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions, passing two RAM values and one DAT global as arguments.
 * summary:
 *   The function performs no local computation. It calls clear_flag_with_notify with
 *   pvRam800102c8, write_fixed_register_values_10445f42 with uRam800102c0, and
 *   call_helper_with_0x4000_104453da with _DAT_800102bc. The roles of the callees and the
 *   meaning of the passed values are not known from the provided information.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_set_mode_ntsc(void)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((void *)pvRam800102c8));
  lcd_timing_configure_mode_1(uRam800102c0);
  osd_layer_latch_output_mode_4000(_DAT_800102bc/*SDRAM*/);
  return;
}

/* @k10d dbg_lcd_console_set_mode_pal @ 0x1048593a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions, passing three distinct RAM values as arguments.
 * summary:
 *   The function performs no local computation. It calls set_flag_with_notify with
 *   pvRam800102c8, write_fixed_values_to_register_block with uRam800102c0, and
 *   call_helper_with_0xc000_104453e6 with _DAT_800102bc. The specific roles of these
 *   helpers and the data they operate on are not defined in the provided context.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_set_mode_pal(void)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((void *)pvRam800102c8));
  lcd_timing_configure_mode_0(uRam800102c0);
  osd_layer_latch_output_mode_c000(_DAT_800102bc/*SDRAM*/);
  return;
}

/* @k10d dbg_lcd_console_set_output_mode @ 0x10485970
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_1 in a global and dispatches to one of three handlers based on its value.
 * summary:
 *   Writes the input parameter to uRam800102da. If the value is 1, 2, or 3, it calls
 *   dbg_lcd_console_set_mode_lcd, dbg_lcd_console_set_mode_ntsc,
 *   or dbg_lcd_console_set_mode_pal respectively. The callees are unnamed, so
 *   the specific subsystem is unknown.
 * @end */
void dbg_lcd_console_set_output_mode(int param_1)

{
  uRam800102da = (uint8_t)param_1;
  if (param_1 == 1) {
    dbg_lcd_console_set_mode_lcd();
  }
  else if (param_1 == 2) {
    dbg_lcd_console_set_mode_ntsc();
  }
  else if (param_1 == 3) {
    dbg_lcd_console_set_mode_pal();
  }
  return;
}

/* @k10d dbg_lcd_console_open @ 0x1048599c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three adjacent helper functions in sequence, passing param_1 to the middle one.
 * summary:
 *   The function is a thin wrapper that calls dbg_lcd_console_init_fb_pools with no arguments,
 *   then dbg_lcd_console_set_output_mode with param_1, and finally dbg_lcd_console_enable_panel
 *   with no arguments. No local state is modified and no return value is produced. The
 *   specific subsystem or behavior cannot be determined because none of the callees have
 *   verified names or known purposes.
 * @end */
void dbg_lcd_console_open(uint32_t param_1)

{
  dbg_lcd_console_init_fb_pools();
  dbg_lcd_console_set_output_mode(param_1);
  dbg_lcd_console_enable_panel();
  return;
}

/* @k10d dbg_lcd_console_enable_panel @ 0x104859b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from RAM, compares it to 0xc0, and conditionally calls two helper
 *   functions if the check fails and a flag is not set.
 * summary:
 *   The function first calls reset_display_layer_registers_104452ba with a pointer to RAM
 *   at 0x800102bc. It then retrieves a value from 0x800102c0 via
 *   read_display_controller_status_bits. If this value is not 0xc0, it calls
 *   call_helper_with_0x4000_10445e54 and checks if the byte at 0x800102da is not 1. If both
 *   conditions are met, it calls dbg_lcd_console_init_panel and
 *   call_single_helper_with_param_104436da with the value at 0x800102c4. The specific
 *   subsystem is not identifiable from the provided context.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_enable_panel(void)

{
  int iVar1;
  
  osd_layer_configure_progressive_640x480(_DAT_800102bc/*SDRAM*/);
  iVar1 = lcd_timing_read_output_status(uRam800102c0);
  if ((iVar1 != 0xc0) && (lcd_timing_enable_output(uRam800102c0), cRam800102da != '\x01')) {
    dbg_lcd_console_init_panel();
    spi_reg_driver_reset_pin_high((SpiRegDriver *)(uintptr_t)uRam800102c4);
  }
  return;
}

/* @k10d dbg_lcd_console_close @ 0x10485a08
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally initializes a state object and calls two setup routines based on a flag
 *   check.
 * summary:
 *   Checks if cRam800102da is not 1. If true, calls three functions on pvRam800102c4
 *   (likely initialization or reset) and check_kernel_call_success_10459fea with argument
 *   0x32. Unconditionally calls call_two_initializers_with_zero with _DAT_800102bc and
 *   call_subroutine_with_zero with uRam800102c0. The specific subsystem is not identifiable
 *   from the provided callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_close(void)

{
  if (cRam800102da != '\x01') {
    spi_reg_driver_reset_pin_low((SpiRegDriver *)(uintptr_t)pvRam800102c4);
    spi_reg_driver_panel_off((SpiRegDriver *)(uintptr_t)pvRam800102c4);
    spi_reg_driver_set_panel_power((SpiRegDriver *)(uintptr_t)pvRam800102c4, 0);
    check_kernel_call_success_10459fea(0x32);
  }
  osd_layer_disable_layers_ab(_DAT_800102bc/*SDRAM*/);
  lcd_timing_disable_output(uRam800102c0);
  return;
}

/* @k10d dbg_lcd_console_set_cursor @ 0x10485a6e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Stores two 16-bit values into the global variables uRam800102d0 and uRam800102d2.
 * summary:
 *   The function takes two 16-bit parameters and writes them directly to two adjacent
 *   global memory locations in SDRAM (0x800102d0 and 0x800102d2). It has no callees and
 *   performs no other operations. The specific role of these globals is not determinable
 *   from the provided pseudocode.
 * @end */
void dbg_lcd_console_set_cursor(uint16_t param_1,uint16_t param_2)

{
  uRam800102d2 = param_1;
  uRam800102d0 = param_2;
  return;
}

/* @k10d dbg_lcd_console_draw_glyph @ 0x10485a7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
/* WARNING: Removing unreachable block (ram,0x10485c7c) */
/* WARNING: Removing unreachable block (ram,0x10485c8e) */
/* WARNING: Removing unreachable block (ram,0x10485c84) */
/* WARNING: Removing unreachable block (ram,0x10485c96) */
/* WARNING: Removing unreachable block (ram,0x10485c88) */
/* WARNING: Removing unreachable block (ram,0x10485c9a) */
/* WARNING: Removing unreachable block (ram,0x10485c20) */
/* WARNING: Removing unreachable block (ram,0x10485c32) */
/* WARNING: Removing unreachable block (ram,0x10485c28) */
/* WARNING: Removing unreachable block (ram,0x10485c3a) */
/* WARNING: Removing unreachable block (ram,0x10485c2c) */
/* WARNING: Removing unreachable block (ram,0x10485c3e) */
/* WARNING: Removing unreachable block (ram,0x10485c72) */
/* WARNING: Removing unreachable block (ram,0x10485ccc) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_draw_glyph(int param_1,ushort param_2,uint param_3)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint uVar4;
  int iVar5;
  byte bVar6;
  uint8_t *puVar7;
  uint8_t *puVar8;
  uint8_t *puVar9;
  byte *pbVar10;
  char *pcVar11;
  char *pcVar12;
  uint8_t *puVar13;
  uint8_t uVar15;
  byte *pbVar14;
  char *pcVar16;
  int iVar17;
  uint8_t uVar18;
  uint8_t uVar19;
  int iVar20;
  uint uVar21;
  uint uVar22;
  uint uStack_30;
  uint8_t *puStack_2c;
  uint8_t *puStack_28;
  uint8_t *puStack_24;
  
  if ((0x1f < param_1) && (param_1 < 0x85)) {
    iVar20 = (uint)param_2 * 3;
    uRam800102d6 = (uint16_t)param_3;
    uVar1 = *(uint8_t *)(iVar20 + 0x105ab968/*ROM*/);
    uVar2 = *(uint8_t *)(iVar20 + 0x105ab96a/*ROM*/);
    uVar3 = *(uint8_t *)(iVar20 + 0x105ab969/*ROM*/);
    if (param_3 == 0xffff) {
      uVar15 = 0;
      uVar19 = 0x80;
      uVar18 = 0x80;
    }
    else {
      iVar20 = (param_3 & 0xffff) * 3;
      uVar15 = *(uint8_t *)(iVar20 + 0x105ab968/*ROM*/);
      uVar19 = *(uint8_t *)(iVar20 + 0x105ab96a/*ROM*/);
      uVar18 = *(uint8_t *)(iVar20 + 0x105ab969/*ROM*/);
    }
    uVar4 = (uint)uRam800102d2;
    pcVar16 = (char *)((param_1 + -0x20) * 0x120 + 0x105ab980/*ROM*/);
    uVar21 = (uint)uRam800102cc;
    uVar22 = (uint)uRam800102d0;
    puStack_24 = (uint8_t *)(uVar21 * uVar4 * 0x18 + _DAT_800102a0/*SDRAM*/ + uVar22 * 0xc);
    iVar20 = 0;
    pcVar12 = pcVar16;
    uRam800102d8 = param_2;
    do {
      iVar17 = 2;
      puVar8 = puStack_24;
      do {
        if (*pcVar12 == '\x06') {
          *puVar8 = 0;
        }
        else if (*pcVar12 == '\0') {
          *puVar8 = uVar15;
        }
        else {
          *puVar8 = uVar1;
        }
        puVar7 = puVar8 + 1;
        if (pcVar12[1] == '\x06') {
          *puVar7 = 0;
        }
        else if (pcVar12[1] == '\0') {
          *puVar7 = uVar15;
        }
        else {
          *puVar7 = uVar1;
        }
        puVar7 = puVar8 + 2;
        pcVar11 = pcVar12 + 3;
        if (pcVar12[2] == '\x06') {
          *puVar7 = 0;
        }
        else if (pcVar12[2] == '\0') {
          *puVar7 = uVar15;
        }
        else {
          *puVar7 = uVar1;
        }
        puVar7 = puVar8 + 3;
        pcVar12 = pcVar12 + 4;
        if (*pcVar11 == '\x06') {
          *puVar7 = 0;
        }
        else if (*pcVar11 == '\0') {
          *puVar7 = uVar15;
        }
        else {
          *puVar7 = uVar1;
        }
        iVar17 = iVar17 + -1;
        puVar8 = puVar8 + 4;
      } while (-1 < iVar17);
      iVar20 = iVar20 + 1;
      puStack_24 = puStack_24 + uVar21;
    } while (iVar20 < 0x18);
    iVar5 = (int)uVar21 >> 1;
    iVar20 = uVar4 * 0xc * iVar5;
    iVar17 = uVar22 * 6;
    puStack_28 = (uint8_t *)(iRam800102a4 + iVar20 + iVar17);
    puStack_2c = (uint8_t *)(iVar20 + _DAT_800102a8/*SDRAM*/ + iVar17);
    uStack_30 = 0;
    pcVar12 = pcVar16;
    do {
      if ((uStack_30 & 1) == 0) {
        pcVar12 = pcVar12 + 0xc;
      }
      else {
        iVar20 = 2;
        puVar8 = puStack_28;
        puVar7 = puStack_2c;
        do {
          if (pcVar12[1] == '\x06') {
            *puVar8 = 0x80;
            *puVar7 = 0x80;
          }
          else if (pcVar12[1] == '\0') {
            *puVar8 = uVar19;
            *puVar7 = uVar18;
          }
          else {
            *puVar8 = uVar2;
            *puVar7 = uVar3;
          }
          puVar9 = puVar8 + 1;
          puVar13 = puVar7 + 1;
          if (pcVar12[3] == '\x06') {
            *puVar9 = 0x80;
            *puVar13 = 0x80;
          }
          else if (pcVar12[3] == '\0') {
            *puVar9 = uVar19;
            *puVar13 = uVar18;
          }
          else {
            *puVar9 = uVar2;
            *puVar13 = uVar3;
          }
          puVar8 = puVar8 + 2;
          puVar7 = puVar7 + 2;
          pcVar12 = pcVar12 + 4;
          iVar20 = iVar20 + -1;
        } while (-1 < iVar20);
        puStack_28 = puStack_28 + iVar5;
        puStack_2c = puStack_2c + iVar5;
      }
      uStack_30 = uStack_30 + 1;
    } while ((int)uStack_30 < 0x18);
    pbVar14 = (byte *)(uVar4 * 0x18 * iVar5 + _DAT_800102ac/*SDRAM*/ + iVar17);
    iVar20 = 0;
    do {
      iVar17 = 1;
      pbVar10 = pbVar14;
      do {
        if (param_3 == 0xffff) {
          pcVar12 = pcVar16 + 1;
          if (*pcVar16 == '\0') {
            bVar6 = 0;
          }
          else {
            bVar6 = 0xe0;
          }
          pcVar16 = pcVar16 + 2;
          if (*pcVar12 != '\0') {
            bVar6 = bVar6 | 0xe;
          }
        }
        else {
          bVar6 = 0xee;
        }
        *pbVar10 = bVar6;
        if (param_3 == 0xffff) {
          pcVar12 = pcVar16 + 1;
          if (*pcVar16 == '\0') {
            bVar6 = 0;
          }
          else {
            bVar6 = 0xe0;
          }
          pcVar16 = pcVar16 + 2;
          if (*pcVar12 != '\0') {
            bVar6 = bVar6 | 0xe;
          }
        }
        else {
          bVar6 = 0xee;
        }
        pbVar10[1] = bVar6;
        if (param_3 == 0xffff) {
          pcVar12 = pcVar16 + 1;
          if (*pcVar16 == '\0') {
            bVar6 = 0;
          }
          else {
            bVar6 = 0xe0;
          }
          pcVar16 = pcVar16 + 2;
          if (*pcVar12 != '\0') {
            bVar6 = bVar6 | 0xe;
          }
        }
        else {
          bVar6 = 0xee;
        }
        pbVar10[2] = bVar6;
        iVar17 = iVar17 + -1;
        pbVar10 = pbVar10 + 3;
      } while (-1 < iVar17);
      iVar20 = iVar20 + 1;
      pbVar14 = pbVar14 + iVar5;
    } while (iVar20 < 0x18);
    if (uVar22 < 0x36) {
      uRam800102d0 = uRam800102d0 + 1;
    }
    else {
      uRam800102d0 = 1;
    }
  }
  return;
}

/* @k10d dbg_lcd_console_putc @ 0x10485dd8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   This function is a one-line wrapper that calls dbg_lcd_console_draw_glyph and returns
 *   immediately. It has no local variables, no arguments, and no other side effects. The
 *   role of the callee is unknown, so the wrapper's specific purpose cannot be determined
 *   beyond forwarding the call.
 * @end */
void dbg_lcd_console_putc(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)

{
  dbg_lcd_console_draw_glyph(param_x0, param_x1, param_x2);
  return;
}

/* @k10d dbg_lcd_console_putc_at @ 0x10485de0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the last three parameters to the second one.
 * summary:
 *   The function first calls dbg_lcd_console_set_cursor with no arguments. It then calls
 *   dbg_lcd_console_putc, forwarding param_3, param_4, and param_5. The specific
 *   roles of these callees are unknown, so the function acts as a simple wrapper or
 *   sequence of two operations.
 * @end */
void dbg_lcd_console_putc_at(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5)
{
  dbg_lcd_console_set_cursor((uint32_t)param_1, (uint32_t)param_2);
  dbg_lcd_console_putc(param_3,param_4,param_5);
  return;
}

/* @k10d dbg_lcd_console_puts @ 0x10485dfc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void dbg_lcd_console_puts(char *param_1,uint32_t param_2,void *param_3)

{
  char cVar1;
  
  if (*param_1 != '\0') {
    cVar1 = *param_1;
    do {
      dbg_lcd_console_putc(cVar1,param_2,(uint32_t)param_3);
      param_1 = param_1 + 1;
      cVar1 = *param_1;
    } while (cVar1 != '\0');
  }
  return;
}

/* @k10d dbg_lcd_console_puts_at @ 0x10485e22
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the last three arguments to the second one.
 * summary:
 *   The function first calls dbg_lcd_console_set_cursor with no arguments. It then calls
 *   dbg_lcd_console_puts, forwarding param_3, param_4, and param_5 (cast to a void
 *   pointer). The function returns void and performs no other operations.
 * @end */
void dbg_lcd_console_puts_at(uint32_t param_1,uint32_t param_2,char *param_3,uint32_t param_4,
                 ushort param_5)
{
  dbg_lcd_console_set_cursor((uint32_t)param_1, (uint32_t)param_2);
  dbg_lcd_console_puts(param_3,param_4,(void *)(uint)param_5);
  return;
}

/* @k10d dbg_lcd_console_printf @ 0x10485e3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a 32-byte buffer via a helper and then passes it to a second helper with an
 *   extra parameter.
 * summary:
 *   The function allocates a 32-byte stack buffer and calls
 *   format_string_to_buffer_10545140 to populate it using param_1, param_2, and param_4. It
 *   then calls dbg_lcd_console_puts, passing the populated buffer, param_3, and
 *   param_4. The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a two-stage buffer construction and application.
 * @end */
void dbg_lcd_console_printf(void *param_1,char *param_2,uint32_t param_3,void *param_4)

{
  char acStack_28 [32];
  
  format_string_to_buffer_10545140(acStack_28,param_2,param_1,param_4);
  dbg_lcd_console_puts(acStack_28,param_3,param_4);
  return;
}

/* @k10d dbg_lcd_console_printf_at @ 0x10485e6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the last four arguments to the second one.
 * summary:
 *   The function first calls dbg_lcd_console_set_cursor with no arguments. It then calls
 *   dbg_lcd_console_printf, forwarding param_3, param_4, param_5, and param_6.
 *   The first argument param_1 is unused. The specific roles of the callees are unknown, so
 *   the function acts as a simple wrapper or sequence of two operations.
 * @end */
void dbg_lcd_console_printf_at(uint32_t param_1,uint32_t param_2,void *param_3,char *param_4,
                 uint16_t param_5,uint16_t param_6)
{
  dbg_lcd_console_set_cursor((uint32_t)param_1, (uint32_t)param_2);
  dbg_lcd_console_printf((void *)(param_3),(char *)(param_4),(uint32_t)(param_5),(void *)(uintptr_t)(param_6));
  return;
}

/* @k10d dbg_lcd_console_fill_screen @ 0x10485e8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Iterates 19 times, calling a reset helper and a data helper 4 times per iteration.
 * summary:
 *   The function initializes a local counter to 0 and loops while it is less than 0x13
 *   (19). In each iteration, it calls dbg_lcd_console_set_cursor with the current counter value
 *   (masked to 16 bits) and 0, then calls dbg_lcd_console_putc four times with the
 *   three input parameters. After the loop completes, it calls dbg_lcd_console_set_cursor with 0
 *   and 0. The specific roles of the callees are unknown, so the function is named for its
 *   mechanical loop structure.
 * @end */
void dbg_lcd_console_fill_screen(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  do {
    iVar1 = 0xc;
    dbg_lcd_console_set_cursor(uStack_c & 0xffff,0);
    do {
      dbg_lcd_console_putc(param_1,param_2,param_3);
      dbg_lcd_console_putc(param_1,param_2,param_3);
      dbg_lcd_console_putc(param_1,param_2,param_3);
      dbg_lcd_console_putc(param_1,param_2,param_3);
      iVar1 = iVar1 + -1;
    } while (-1 < iVar1);
    uStack_c = uStack_c + 1;
  } while ((int)uStack_c < 0x13);
  dbg_lcd_console_set_cursor(0,0);
  return;
}

/* @k10d dbg_lcd_console_fill_line @ 0x10485ee4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void dbg_lcd_console_fill_line(uint32_t param_1,uint param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5)

{
  dbg_lcd_console_set_cursor((uint32_t)param_1, (uint32_t)param_2);
  if ((int)param_2 < 0x34) {
    do {
      dbg_lcd_console_putc(param_3,param_4,param_5);
      param_2 = param_2 + 1 & 0xffff;
    } while (param_2 < 0x34);
  }
  return;
}

/* @k10d dbg_lcd_console_clear_line @ 0x10485f16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void dbg_lcd_console_clear_line(uint32_t param_1,uint32_t param_2)

{
  dbg_lcd_console_fill_line(param_1,param_2,0x20,7,0xffff);
  return;
}
