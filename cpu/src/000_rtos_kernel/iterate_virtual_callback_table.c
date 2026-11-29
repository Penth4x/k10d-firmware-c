/* @k10d iterate_virtual_callback_table @ 0x1000f4a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Iterates over a table of virtual function pointers and invokes each with a fixed first
 *   argument.
 * summary:
 *   The function reads a count from DAT_10011d18 and a base pointer from PTR_DAT_10011cb8.
 *   It loops through the table, calling each entry at offset 8 with arguments (2, param_1,
 *   param_2, and a value from offset 4 of the table). After the loop, it enters an infinite
 *   loop, suggesting it may be a task entry point or a blocking dispatcher. The module
 *   context indicates this is part of the RTOS kernel services.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void iterate_virtual_callback_table(uint32_t callback_arg1, uint32_t callback_arg2)

{
  int entry_index;
  int entry_byte_offset;

  entry_index = 0;
  if (0 < DAT_10011d18/*ROM*/) {
    entry_byte_offset = 0;
    do {
      /* each record is 0xc bytes; fn pointer at +8, shared arg at +4 of first record */
      (*(code *)*(uint32_t *)((char *)PTR_DAT_10011cb8 + entry_byte_offset + 8))
                (2, callback_arg1, callback_arg2,
                 *(uint32_t *)((char *)PTR_DAT_10011cb8 + 4));
      entry_index = entry_index + 1;
      entry_byte_offset = entry_byte_offset + 0xc;
    } while (entry_index < DAT_10011d18/*ROM*/);
  }
  __halt();
}
