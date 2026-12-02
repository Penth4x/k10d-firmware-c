/* @k10d initialize_0x80_byte_record @ 0x10537b7c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates and initializes a 0x80-byte record structure from a global buffer, setting
 *   fields and calling a completion routine.
 * summary:
 *   Checks a global pointer (_DAT_80014980) for a valid record. If the first byte is 0x01,
 *   it calls compare_null_terminated_strings to process the data. Otherwise, it initializes
 *   the record structure by calling copy_null_terminated_string, copying 8 bytes via
 *   memcpy_bytes, and setting a parameter at offset 0x60. Finally, it calls
 *   run_sequential_update_steps to complete the initialization. Returns error codes
 *   0xfffffd9d, 0xfffffd9e, or 0xfffffda7 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t initialize_0x80_byte_record(void *expected_name, void *payload_src,
                                     uint32_t record_word, int *record_out)

{
  uint32_t result;
  int name_match;
  char *rec;
  uint slot;
  int slot_off;
  uint first_mismatch;

  first_mismatch = 2;
  if (_DAT_80014980/*SDRAM*/ == 0) {
    result = 0xfffffda7;
  }
  else {
    slot = 0;
    slot_off = 0;
    do {
      rec = (char *)((char *)_DAT_80014980/*SDRAM*/ + slot_off);
      *record_out = (int)rec;
      if (*rec == '\x01') {
        name_match = compare_null_terminated_strings(expected_name, rec + 1);
        if (name_match == 0) {
          return 0xfffffd9d;
        }
      }
      else if (slot < first_mismatch) {
        first_mismatch = slot;
      }
      slot = slot + 1;
      slot_off = slot_off + 0x80;
    } while (slot < 2);
    if (first_mismatch == 2) {
      result = 0xfffffd9e;
    }
    else {
      *record_out = (uintptr_t)((char *)_DAT_80014980/*SDRAM*/ + first_mismatch * 0x80);
      copy_null_terminated_string((char *)(*record_out + 1), expected_name);
      *(short *)(*record_out + 10) = (short)first_mismatch;
      memcpy_bytes((char *)(*record_out + 0x58), payload_src, 8);
      *(uint32_t *)(*record_out + 0x60) = record_word;
      result = run_sequential_update_steps((char *)(*record_out));
    }
  }
  return result;
}
