/* @k10d hw_init_runner @ 0x10008098
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed call_peripheral_init_table)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Sets two config words then invokes each function pointer in a small table before
 *   calling one final routine.
 * summary:
 *   Writes 0x10 to DAT_00000448 and 0xe7/0x1b to DAT_00000048/0x0000004e, then iterates
 *   over the function-pointer table starting at PTR_FUN_10011f6c up to 0x10011fe4, calling
 *   each entry with no arguments. After the loop it calls noop_stub. The table entries and
 *   the final callee are not named, so the specific subsystems initialized are not
 *   determinable from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void hw_init_runner(void)

{
  void (*init_func)(void);
  void **table_ptr;
  void **table_end;

  DAT_00000448 = 0x10;
  /* B-12 width + truncated value: the ORIGINAL (0x100080a2) writes the Milbeaut reload-timer reload
   * register (0x48) and its CSR (0x4e) as 16-bit HALFWORDS: `ldi:20 #0x80e7,r13; sth r13,@0x48` and
   * `ldi:8 #0x1b,r13; sth r13,@0x4e`. The decompiler emitted BYTE stores and truncated the reload to
   * 0xe7 (dropped the 0x80 high byte). So the candidate wrote 0x48=0xe7 (wrong reload) and 0x4e=0x1b
   * into the HIGH byte of the 16-bit CSR, which `frn_timer_reg_written` reads as CSR=(0x4e<<8)|0x4f =
   * 0x1b00 -> cnte=bit1=0, trg=bit0=0 -> the reload timer never started -> vec24 (the system tick that
   * decrements dly_tsk timeouts) never fired -> every timed wait (the cpucom poll's dly_tsk(1)) blocked
   * forever -> set_flg(0x37) never fired -> mode-pump/menu deadlock. Write both as 16-bit halfwords so
   * CSR=0x001b (cnte+trg set) and reload=0x80e7, exactly as stock. */
  *(volatile uint16_t *)0x48 = 0x80e7;
  *(volatile uint16_t *)0x4e = 0x001b;

  table_ptr = (void **)&PTR_FUN_10011f6c;
  table_end = (void **)0x10011fe4;

  do {
    init_func = (void (*)(void))*table_ptr;
    table_ptr++;
    init_func();
  } while (table_ptr < table_end);

  noop_stub(0);
}
