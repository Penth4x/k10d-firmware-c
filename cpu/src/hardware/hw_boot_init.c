/* Target #133 Phase A: HwBootInit (app_main_task1 + SPI/DMA boot init) verbatim consolidation (44 -> 1).
 * 0x104393f2..0x1043cf9e consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "app_main_boot_mgr.h"
#include "syscall_traps.h"
#include "gpio_pin_driver.h"

/* @k10d free_object_if_flag_set_104393f2 @ 0x104393f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_104393f2(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x105a01fc/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_spi_register_table_15 @ 0x10439414
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_register_bank_0x50000000)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of initialization values to memory-mapped registers in the
 *   0x50000000 block.
 * summary:
 *   The function performs a series of direct writes to global variables mapped to the
 *   0x50000000 address range, setting specific values for registers at offsets 0x100-0x10f,
 *   0x200-0x20f, and 0x300-0x30f. It does not call any other functions and returns void.
 *   The specific hardware role of this register block is not identified in the project
 *   brief or pseudocode.
 * @end */

void init_spi_register_table_15(void)
{
  byte strap;

  /* SPI/CCD timing IC register table: each slot XX has an address byte (0x1XX),
     a data byte (0x2XX), and a control byte (0x3XX). */

  /* slot 0x9 */
  DAT_50000109 = 0;
  DAT_50000209 = 5;
  DAT_50000309 = 4;

  /* slot 0x0 */
  DAT_50000100 = 0;
  DAT_50000200 = 0;
  /* Read hardware board-revision strap pins (bits 4-7 of PDR9; DDR9=0x05 -> inputs),
     matching stock 0x1043944a..0x1043944e. */
  strap = DAT_50000109 & 0xf0;
  DAT_50000301 = 0xf;
  DAT_50000201 = 0x70;
  DAT_50000101 = 0;

  /* slot 0x2 */
  DAT_50000102 = 0;
  DAT_50000202 = 0xef;
  DAT_50000302 = 0xf7;

  /* slot 0x3 */
  DAT_50000103 = 0;
  DAT_50000203 = 0xff;
  DAT_50000303 = 0;

  /* slot 0x4 */
  DAT_50000104 = 0;
  DAT_50000204 = 0x7f;
  DAT_50000304 = 0;

  /* slot 0x5 */
  DAT_50000105 = 0;
  DAT_50000205 = 0xfe;
  DAT_50000305 = 0xec;

  /* slot 0x6 */
  DAT_50000106 = 0;
  DAT_50000206 = 0xe0;
  DAT_50000306 = 0x10;

  /* slot 0x7 */
  DAT_50000107 = 0;
  DAT_50000207 = 0x1f;

  /* slot 0x8 */
  DAT_50000108 = 0;
  DAT_50000208 = 0x7e;
  DAT_50000308 = 0xfe;

  /* slot 0xa */
  DAT_5000010a = 0;
  DAT_5000020a = 0xff;

  /* slot 0xb */
  DAT_5000010b = 0;
  DAT_5000020b = 0xff;

  /* slot 0xc */
  DAT_5000010c = 0;
  DAT_5000020c = 0xf3;
  DAT_5000030c = 0;

  /* slot 0xd: board-revision strap check (stock 0x104394d0..0x104394e8). */
  if ((strap == 0xf0) || (strap == 0x10)) {
    DAT_5000010d = 0x40;
  }
  else {
    DAT_5000010d = 0;
  }
  DAT_5000020d = 0xff;

  /* slot 0xe */
  pdr_e = 4;
  ddr_e = 0xff;

  /* slot 0xf */
  DAT_5000010f = 0;
  DAT_5000020f = 1;
}

/* @k10d init_dma_buffer_pointers @ 0x104394fc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_dma_buffer_pointers)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes four fixed 32-bit values to global variables at 0x518, 0x51c, 0x520, and 0x530.
 * summary:
 *   The function sets four global variables to specific hexadecimal constants: 0x20000000,
 *   0x1fc0000, 0x1f000000, and 0x73200000. These values appear to be memory addresses or
 *   configuration parameters, but their specific role (e.g., DMA buffers, memory regions)
 *   cannot be confirmed from the pseudocode alone as there are no callees or context
 *   linking them to a specific subsystem. The function returns void.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_dma_buffer_pointers(void)

{
  _DAT_00000518 = 0x20000000;
  _DAT_0000051c = 0x1fc0000;
  _DAT_00000520 = 0x1f000000;
  _DAT_00000530 = 0x73200000;
}

/* @k10d init_dma_config_16 @ 0x10439534
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_dma_control_registers)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes specific 32-bit values to a block of memory at 0x6b000000 and clears four low-
 *   address globals.
 * summary:
 *   The function sets four global variables at addresses 0x38-0x41 to zero. It then writes
 *   a sequence of seven 32-bit constants (0x7000000, 0x3000000, 0x1f000000) to consecutive
 *   4-byte offsets starting at 0x6b000000. The address 0x6b000000 is not listed in the Tier
 *   1 memory map, so the specific hardware block is unknown, but the pattern suggests
 *   initializing DMA or peripheral control registers.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_dma_config_16(void)

{
  /* Clear four low-address status/flag bytes (0x38..0x41). */
  DAT_00000041 = 0;
  DAT_00000040 = 0;
  DAT_00000039 = 0;
  DAT_00000038 = 0;

  /* Program the DMA channel control register block at 0x6b000000:
     +0x00  0x07000000  channel control / source config
     +0x04  0x03000000  destination address or transfer size
     +0x08  0x03000000  (same value as +0x04)
     +0x0C  0x07000000  (same value as +0x00)
     +0x10  0x1F000000  transfer length / burst count
     +0x14  0x07000000  (same value as +0x00)
  */
  _DAT_6b000000 = 0x7000000;
  _DAT_6b000004 = 0x3000000;
  _DAT_6b000008 = 0x3000000;
  _DAT_6b00000c = 0x7000000;
  _DAT_6b000010 = 0x1f000000;
  _DAT_6b000014 = 0x7000000;
}

/* @k10d init_mmio_ctrl_regs @ 0x1043957a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_four_bytes_to_mmio_block)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes four 16-bit values (0, 0x30, 0, 0) to consecutive MMIO addresses starting at
 *   0x40080000.
 * summary:
 *   The function performs four 16-bit MMIO writes to the 0x40080000-0x40080006 range. The
 *   address 0x40080000 is not listed in the Tier 1 memory map, so the specific hardware
 *   block is unknown. It is called from 0x10008000, likely during early initialization. No
 *   other side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_mmio_ctrl_regs(void)
{
  _DAT_40080000 = 0;
  _DAT_40080002 = 0x30;
  _DAT_40080004 = 0;
  _DAT_40080006 = 0;
}

/* @k10d halt_loop_infinite @ 0x10439594
 * name: earlier (carried from an earlier Ghidra session, not re-verified)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * note: the "halt/infinite loop" name is a decompiler misnomer (B-7). The decompiler collapsed
 *   the companion-SPI init's completion poll into __halt() and dropped the whole body
 *   ("Removing unreachable block 0x10439610"). It actually programs the SPI block at 0x40070000,
 *   issues a start (bit7 of +0x0e), waits for ready (bit7 of +0x0c), then returns.
 * @end */

void halt_loop_infinite(void)

{
  volatile unsigned short *spi_regs = (volatile unsigned short *)0x40070000;

  spi_regs[0x10] = 0x0405;  /* +0x20 */
  spi_regs[0x01] = 0x043a;  /* +0x02 */
  spi_regs[0x02] = 0x0400;  /* +0x04 */
  spi_regs[0x03] = 0x0000;  /* +0x06 */
  spi_regs[0x04] = 0x0000;  /* +0x08 */
  spi_regs[0x05] = 0x0090;  /* +0x0a */
  spi_regs[0x06] = 0x0000;  /* +0x0c */
  *(volatile unsigned int *)(spi_regs + 0x0a) = 0x07ffffff;  /* +0x14, 32-bit store */
  spi_regs[0x0d] = 0x554d;  /* +0x1a */
  spi_regs[0x0e] = 0x554f;  /* +0x1c */
  spi_regs[0x0f] = 0x8888;  /* +0x1e */
  spi_regs[0x11] = 0x8888;  /* +0x22 */
  spi_regs[0x08] = 0x6a80;  /* +0x10 */
  spi_regs[0x07] = 0x0080;  /* +0x0e: assert start bit */

  /* wait for companion-SPI ready: poll bit7 of status register at +0x0c */
  while ((spi_regs[0x06] & 0x0080) != 0x0080)
    ;
}

/* @k10d init_dma_status_regs @ 0x10439612
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_three_mmio_registers)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes specific constant values to three distinct MMIO addresses.
 * summary:
 *   The function performs three direct memory writes to addresses 0x40040000, 0x400403f2,
 *   and 0x40060000. It sets 0x40040000 to 0x8000, 0x400403f2 to 0, and 0x40060000 to 0. No
 *   other operations or function calls are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_dma_status_regs(void)
{
  _DAT_40040000 = 0x8000;
  _DAT_400403f2 = 0;
  _DAT_40060000/*KEYPAD*/ = 0;
}

/* @k10d init_ctrl_block_17 @ 0x10439638
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_three_byte_state)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes three specific constant values to three consecutive memory locations.
 * summary:
 *   The function sets DAT_000003e0 to 0xc0, DAT_000003e7 to 3, and DAT_000003e3 to 0. It
 *   has no arguments and no return value. The specific role of these memory locations is
 *   not determinable from the pseudocode alone.
 * @end */

uint32_t init_ctrl_block_17(uint32_t param_1)

{
  /* Initialize three control bytes: 0xc0 at 0x3e0, 3 at 0x3e7, 0 at 0x3e3. */
  DAT_000003e0 = 0xc0;
  DAT_000003e7 = 3;
  DAT_000003e3 = 0;
  return param_1;
}

/* @k10d noop_stub @ 0x10439672
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed empty_noop_stub)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns immediately without performing any operations.
 * summary:
 *   The function contains only a return statement and no executable logic. It has no
 *   callees and no side effects. It is called from 0x10008098.
 * @end */

uint32_t noop_stub(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d app_main_task1 @ 0x10439674
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_three_object_methods)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a singleton object and invokes three virtual methods on it with specific
 *   arguments.
 * summary:
 *   The function calls app_main_boot_mgr_get_instance three times to obtain a pointer to an object.
 *   It then performs virtual calls to slots 2, 3, and 5 (offsets 0x14, 0x1c, 0x2c) of the
 *   object's vtable, passing the adjusted object pointer and integer arguments (0, 0, and
 *   none respectively). Finally, it calls rtos_sched_start_gate. The prior notes suggest
 *   this is an initialization sequence for a main application task or subsystem.
 * @end */

void app_main_task1(void)

{
  int *piVar1;
  
  piVar1 = (int *)app_main_boot_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)app_main_boot_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)app_main_boot_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  __trap_rtos_sched_start_gate();
  return;
}

/* @k10d call_helper_with_fixed_flag @ 0x1043c510
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_helper_with_fixed_flag(void *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  configure_object_with_five_params(param_1,param_2,0x80,param_3,param_4);
  return;
}

/* @k10d call_helper_with_0x100_arg @ 0x1043c526
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its four arguments to configure_object_with_five_params, inserting 0x100 as
 *   the third parameter.
 * summary:
 *   A thin wrapper that calls configure_object_with_five_params with param_1, param_2, the
 *   constant 0x100, param_3, and param_4. No other logic, state changes, or side effects
 *   are visible in this function itself. The role of the callee is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_0x100_arg(void *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  configure_object_with_five_params(param_1,param_2,0x100,param_3,param_4);
  return;
}

/* @k10d call_helper_with_0x180_arg @ 0x1043c53e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its four arguments to configure_object_with_five_params, inserting the
 *   constant 0x180 as the third parameter.
 * summary:
 *   Thin wrapper that calls configure_object_with_five_params with param_1, param_2, the
 *   fixed value 0x180, param_3, and param_4. No local state is modified and no other side
 *   effects are visible. The role of configure_object_with_five_params is unknown, so the
 *   camera subsystem cannot be inferred.
 * @end */

void call_helper_with_0x180_arg(void *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  configure_object_with_five_params(param_1,param_2,0x180,param_3,param_4);
  return;
}

/* @k10d call_virtual_slot_12 @ 0x1043c55e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_virtual_slot_12(int param_1)

{
  (((vtbl_entry*)(*(int *)(param_1 + 4)))[12].fn)(((vtbl_entry*)(*(int *)(param_1 + 4)))[12].adj + param_1);
  return;
}

/* @k10d free_pointer_at_offset_0x10_1043c578 @ 0x1043c578
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x10 of the object if it is non-null.
 * summary:
 *   Reads the pointer at param_1 + 0x10 and, if it is not NULL, passes it to
 *   clear_flag_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional call on a member pointer. No other side effects are
 *   visible.
 * @end */

void free_pointer_at_offset_0x10_1043c578(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_pointer_at_offset_0x10_1043c58e @ 0x1043c58e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10 of the given object if it is non-null.
 * summary:
 *   Reads the pointer at param_1 + 0x10 and, if it is not NULL, passes it to
 *   set_flag_with_notify. The callee's role is unknown, but the pattern is a conditional
 *   release/dispose of a sub-object. No other side effects are visible.
 * @end */

void free_pointer_at_offset_0x10_1043c58e(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_pointer_at_offset_0x10_1043c5a4 @ 0x1043c5a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x10; if non-null, passes it to clear_flag2_with_notify
 *   (callee role unknown) and returns. No other side effects are visible.
 * @end */

void free_pointer_at_offset_0x10_1043c5a4(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_pointer_at_offset_0x10_1043c5ba @ 0x1043c5ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_pointer_at_offset_0x10_1043c5ba(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d release_object_at_offset_0x14_1043c5d0 @ 0x1043c5d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x14 of the input object if it is non-
 *   null.
 * summary:
 *   Reads the pointer at param_1 + 0x14 and, if it is not NULL, passes it to
 *   clear_flag_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional release/dispatch on a sub-object pointer. No other side
 *   effects are visible.
 * @end */

void release_object_at_offset_0x14_1043c5d0(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d release_object_at_offset_0x14_1043c5e6 @ 0x1043c5e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x14 of the given object if it is non-
 *   null.
 * summary:
 *   Reads the pointer at param_1 + 0x14 and, if it is not NULL, passes it to
 *   set_flag_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional release/dispose of a sub-object. No other side effects
 *   are visible.
 * @end */

void release_object_at_offset_0x14_1043c5e6(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_field_at_offset_0x14_1043c5fc @ 0x1043c5fc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14 and, if non-null, passes it to
 *   clear_flag2_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional release of a single object field. No camera subsystem is
 *   indicated by the code or callees.
 * @end */

void free_object_field_at_offset_0x14_1043c5fc(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_field_at_offset_0x14_1043c612 @ 0x1043c612
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, calls set_flag2_with_notify with
 *   that pointer as the argument. The callee's role is unknown, so the operation is
 *   described mechanically as a conditional free/dispose of a sub-object. No other side
 *   effects are visible.
 * @end */

void free_object_field_at_offset_0x14_1043c612(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_at_offset_0x14_1043c628 @ 0x1043c628
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, calls clear_flag3_with_notify with
 *   that pointer as its argument. The callee name is unknown, but the pattern (null-check
 *   then single call with the dereferenced pointer) is consistent with a deallocation or
 *   release operation on a sub-object. No other side effects are visible.
 * @end */

void free_object_at_offset_0x14_1043c628(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_at_offset_0x14_1043c63e @ 0x1043c63e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, calls set_flag3_with_notify on it.
 *   set_flag3_with_notify is not named, so the exact deallocation semantics are unknown,
 *   but the pattern is a conditional release of a sub-object. No other side effects are
 *   visible.
 * @end */

void free_object_at_offset_0x14_1043c63e(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d call_helper_with_0x1000 @ 0x1043c654
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to update_status_word_bits_1043c816, appending a fixed
 *   0x1000 third argument.
 * summary:
 *   A one-line wrapper that calls update_status_word_bits_1043c816(param_1, param_2,
 *   0x1000). No local state is touched and no return value is used. The role of
 *   update_status_word_bits_1043c816 is unknown, so the camera subsystem cannot be
 *   inferred.
 * @end */

void call_helper_with_0x1000(void *param_1,ushort param_2)

{
  update_status_word_bits_1043c816(param_1,param_2,0x1000);
  return;
}

/* @k10d set_flag_with_default @ 0x1043c662
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls update_status_word_bits_1043c816 with a flag value of 0x10 or 0 based on param_2.
 * summary:
 *   The function selects a 16-bit value (0x10 if param_2 is non-zero, 0 otherwise) and
 *   passes it as the second argument to update_status_word_bits_1043c816 along with param_1
 *   and a constant third argument of 0x10. It acts as a simple wrapper or setter for the
 *   callee.
 * @end */

void set_flag_with_default(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 0x10;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  update_status_word_bits_1043c816(param_1,uVar1,0x10);
  return;
}

/* @k10d call_helper_with_0x380 @ 0x1043c676
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to update_status_word_bits_1043c816 with a fixed third
 *   argument of 0x380.
 * summary:
 *   A one-line wrapper that calls update_status_word_bits_1043c816(param_1, param_2, 0x380)
 *   and returns. The callee's role is unknown, so the subsystem cannot be inferred; the
 *   only observable behavior is the fixed 0x380 constant passed as the third parameter.
 * @end */

void call_helper_with_0x380(void *param_1,ushort param_2)

{
  update_status_word_bits_1043c816(param_1,param_2,0x380);
  return;
}

/* @k10d call_helper_with_0xc00_flag @ 0x1043c684
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to update_status_word_bits_1043c816 with a third constant
 *   argument of 0xc00.
 * summary:
 *   A thin wrapper that invokes update_status_word_bits_1043c816(param_1, param_2, 0xc00).
 *   No local state is modified and no other side effects are visible. The role of
 *   update_status_word_bits_1043c816 is unknown, so the camera subsystem cannot be
 *   inferred.
 * @end */

void call_helper_with_0xc00_flag(void *param_1,ushort param_2)

{
  update_status_word_bits_1043c816(param_1,param_2,0xc00);
  return;
}

/* @k10d clear_or_set_flag_18 @ 0x1043c692
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_or_set_flag_18(void *param_1,int param_2)

{
  if (param_2 == 0) {
    **(ushort **)((int)param_1 + 0x18) = **(ushort **)((int)param_1 + 0x18) & 0xfff3;
  }
  else {
    update_status_word_bits_1043c816(param_1,8,8);
  }
  return;
}

/* @k10d call_helper_with_flag_mask_1043c6b4 @ 0x1043c6b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Selects a 16-bit mask (0x20 or 0) based on param_2 and passes it to a helper.
 * summary:
 *   The function sets a local ushort to 0x20, or to 0 if param_2 is zero. It then calls
 *   update_status_word_bits_1043c816 with param_1, the selected mask, and the constant
 *   0x20. The specific role of the mask and the helper is unknown.
 * @end */

void call_helper_with_flag_mask_1043c6b4(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 0x20;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  update_status_word_bits_1043c816(param_1,uVar1,0x20);
  return;
}

/* @k10d clear_bit_2_of_word_at_offset_0x18_1043c6c8 @ 0x1043c6c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_bit_2_of_word_at_offset_0x18_1043c6c8(int param_1)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xfffb;
  return;
}

/* @k10d clear_bit_2_of_word_at_offset_0x18_1043c6d8 @ 0x1043c6d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_bit_2_of_word_at_offset_0x18_1043c6d8(int param_1)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xfffb;
  return;
}

/* @k10d set_two_byte_state_flag @ 0x1043c6e8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Converts a boolean parameter into a 0 or 2 value and passes it to a helper function.
 * summary:
 *   The function takes a pointer and an integer flag. It maps the integer to 0 if it is
 *   zero, otherwise to 2. It then calls update_status_word_bits_1043c816 with the pointer,
 *   the mapped value, and the constant 2. The specific role of the state or the helper
 *   function is not determinable from the provided context.
 * @end */

void set_two_byte_state_flag(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 2;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  update_status_word_bits_1043c816(param_1,uVar1,2);
  return;
}

/* @k10d set_flag_on_object_1043c6fc @ 0x1043c6fc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Converts a boolean parameter to 0/1 and passes it to a callee with a fixed third
 *   argument.
 * summary:
 *   The function takes an object pointer and an integer, converts the integer to a boolean
 *   (1 if non-zero, else 0), and calls update_status_word_bits_1043c816 with the object,
 *   the boolean, and the constant 1. The specific role of the flag or the object is not
 *   determinable from the pseudocode alone.
 * @end */

void set_flag_on_object_1043c6fc(void *param_1,int param_2)

{
  update_status_word_bits_1043c816(param_1,(ushort)(param_2 != 0),1);
  return;
}

/* @k10d check_bit2_of_vtable_offset_0x18 @ 0x1043c712
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 2 of the 16-bit value at offset 0x18 of the object is set.
 * summary:
 *   The function dereferences the pointer at offset 0x18 of param_1 and tests bit 2 (value
 *   4) of the resulting 16-bit word. It has no callees and performs no side effects. The
 *   specific meaning of the flag is not determinable from the pseudocode alone.
 * @end */

bool check_bit2_of_vtable_offset_0x18(void *param_1)

{
  return (**(ushort **)((int)param_1 + 0x18) & 4) != 0;
}

/* @k10d call_helper_with_fixed_size @ 0x1043c748
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls update_status_word_bits_1043c816 with the given parameters and a fixed third
 *   argument of 0x380.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   update_status_word_bits_1043c816, adding a constant third parameter of 0x380 (896
 *   decimal). It is called by configure_object_with_five_params. The specific role of
 *   update_status_word_bits_1043c816 is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_size(void *param_1,ushort param_2)

{
  update_status_word_bits_1043c816(param_1,param_2,0x380);
  return;
}

/* @k10d configure_object_with_five_params @ 0x1043c756
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void configure_object_with_five_params(void *param_1,uint32_t param_2,uint32_t param_3,int param_4,byte param_5)

{
  (((vtbl_entry*)(*(int *)((int)param_1 + 4)))[5].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_1 + 4)))[5].adj + (int)param_1,param_2,param_3,param_4);
  call_helper_with_0x1000(param_1,0x1000);
  **(uint32_t **)((int)param_1 + 0x1c) = param_2;
  call_helper_with_0x1000(param_1,0);
  call_helper_with_0xc00_flag(param_1,0xc00);
  call_helper_with_fixed_size(param_1,param_3);
  set_flag_with_default(param_1,(uint)param_5);
  set_two_byte_state_flag(param_1,1);
  clear_or_set_flag_18(param_1,param_4);
  set_flag_on_object_1043c6fc(param_1,1);
  return;
}

/* @k10d timer_delay_busywait @ 0x1043c7b8
 * name: verified (structural evidence: decomp; 0x5c002000-0x5c00203f is a bank of four reload timers (timer class vtable 0x105a05a0))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Blocking delay on a reload timer: writes ctrl|0x1002 and the count, starts the timer,
 *   spins until the underflow bit (ctrl bit 2) sets, then stops it.
 * summary:
 *   VERIFIED: decomp; 0x5c002000-0x5c00203f is a bank of four reload timers (timer class
 *   vtable 0x105a05a0)
 * @end */

void timer_delay_busywait(void *param_1,uint32_t param_2,ushort param_3)

{
  ushort uVar1;
  
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r6, r0; sth r0, @r1) before the write. */
  volatile ushort *ctrl = *(volatile ushort **)((int)param_1 + 0x18);
  (void)*ctrl;
  *ctrl = param_3 | 0x1002;
  **(volatile uint32_t **)((int)param_1 + 0x1c) = param_2;
  update_status_word_bits_1043c816(param_1,0,0x1000);
  update_status_word_bits_1043c816(param_1,1,1);
  uVar1 = **(volatile ushort **)((int)param_1 + 0x18);
  while ((uVar1 & 4) == 0) {
    uVar1 = **(volatile ushort **)((int)param_1 + 0x18);
  }
  update_status_word_bits_1043c816(param_1,0,1);
  return;
}

/* @k10d update_status_word_bits_1043c816 @ 0x1043c816
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void update_status_word_bits_1043c816(void *param_1,ushort param_2,ushort param_3)

{
  **(ushort **)((int)param_1 + 0x18) =
       **(ushort **)((int)param_1 + 0x18) & ((param_3 | 4) ^ 0xffff) | (param_2 | 4) & (param_3 | 4)
  ;
  return;
}

/* @k10d alloc_and_zero_struct_1043c836 @ 0x1043c836
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_1043c836(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_1043c874 @ 0x1043c874
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_if_flag_set_1043c874(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_true_stub_1043cf96 @ 0x1043cf96
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 unconditionally.
 * summary:
 *   This function is a trivial stub that returns 1. It is virtual method slot 2 of class
 *   cls_105a0774, which derives from cls_1059e330. No side effects, memory accesses, or
 *   callees are present.
 * @end */

uint32_t return_true_stub_1043cf96(void)

{
  return 1;
}

/* @k10d return_true_stub_1043cf9a @ 0x1043cf9a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 1. It is virtual slot
 *   3 of class cls_105a0774, but the pseudocode provides no context to determine its
 *   semantic role within the class hierarchy. No memory accesses, register manipulations,
 *   or calls are present.
 * @end */

uint32_t return_true_stub_1043cf9a(void)

{
  return 1;
}

/* @k10d empty_stub_1043cf9e @ 0x1043cf9e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1043cf9a 0x1043cf9a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043cf9e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
