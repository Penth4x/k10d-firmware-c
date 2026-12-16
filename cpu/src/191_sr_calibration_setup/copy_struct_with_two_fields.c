/* @k10d copy_struct_with_two_fields @ 0x1048e42e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 210 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after dispatch_on_flag_byte 0x1048e410)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_struct_with_two_fields(int param_1,uint16_t *param_2)

{
  /* stock 0x1048e42e, frame: a = r14-32 (pair), w = r14-24 (4-word widget), b = r14-8 (pair),
     s = r14-48 (snapshot of w). The result is w as it stands after both copies, returned through
     param_1 (16 bytes); it is snapshotted to s before the temporaries are released. Ghidra lost s and
     wrote it as apuStack_40 / &stack0xfffffff4 offsets, which only hold in stock's frame. */
  uint32_t a[2];
  uint32_t w[4];
  uint32_t b[2];
  uint32_t s[4];
  short *t;
  int k;

  alloc_and_zero_two_words_1045bc0e(a);
  store_two_words_to_memory(a,(uint32_t)param_2[0],(uint32_t)param_2[1]);
  allocate_and_init_widget(w);
  copy_eight_bytes_1045bf68(w,a);
  t = search_short_table_for_value((int)param_2);
  alloc_and_zero_two_words_1045c3bc(b);
  write_two_words_to_memory(b,(uint32_t)*(uint16_t *)((int)t + 0x14),(uint32_t)*(uint16_t *)((int)t + 0x16));
  copy_four_words(w,b);
  for (k = 3; k >= 0; k--) s[k] = w[k];
  free_heap_if_flagged_1045c402(b,2);
  destroy_text_widget(w,2);
  free_heap_block_if_flagged_1045bc54(a,2);
  for (k = 3; k >= 0; k--) ((uint32_t *)param_1)[k] = s[k];
  return;
}
