/* @k10d read_two_words_from_buffer @ 0x1036535e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads a length byte and two 16-bit values from a buffer at an offset and passes them to
 *   a handler.
 * summary:
 *   The function takes a base pointer, adds 0x1c to form an offset. It calls
 *   read_byte_at_offset_five_1051e50e to get a length byte, then calls
 *   read_array_element_at_offset twice to retrieve pointers to data. It extracts the first
 *   16-bit word and the second 16-bit word (at offset +2) and passes the base pointer,
 *   length, and both words to dispatch_event_to_handler_103653a0. The specific subsystem is
 *   not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

void read_two_words_from_buffer(cls_105575b0 *mode_mgr)

{
  int base_offset;
  uint length;
  ushort *first_ptr;
  ushort first_word;
  int second_ptr;

  base_offset = (int)mode_mgr + 0x1c;
  length = read_byte_at_offset_five_1051e50e(base_offset);
  first_ptr = (ushort *)read_array_element_at_offset(base_offset, length);
  first_word = *first_ptr;
  second_ptr = read_array_element_at_offset(base_offset, length);
  dispatch_event_to_handler_103653a0((int)mode_mgr, length, (uint)first_word,
                                     (uint)*(ushort *)(second_ptr + 2));
  return;
}
