/* @k10d process_buffer_state_transition_1053f676 @ 0x1053f676
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates input, processes a data buffer, and transitions its state from 0x11 to 0x01
 *   on success.
 * summary:
 *   The function checks for null pointer or zero length, then calls
 *   validate_alphanumeric_string to validate the first parameter. It invokes
 *   initialize_0x80_byte_record to process the buffer, and if the resulting state is 0x11,
 *   it calls process_block_range to finalize the operation. On success, it updates the
 *   state to 0x01; on failure, it calls init_lens_update_context_10537c34 to clean up.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "path_str_utils.h"

int process_buffer_state_transition_1053f676(char *name_str, void *payload_src, int record_word)

{
  int result;
  char *record_ptr;

  if ((payload_src == 0) || (record_word == 0)) {
    result = -0x16;
  }
  else {
    result = validate_alphanumeric_string(name_str);
    if ((result == 0) &&
        (result = initialize_0x80_byte_record(name_str, payload_src, record_word, (int *)&record_ptr),
         result == 0)) {
      if (*record_ptr == '\x11') {
        result = process_block_range(record_ptr);
        if (result == 0) {
          *record_ptr = '\x01';
        }
        else if (result == -0x390) {
          result = -0x38e;
        }
      }
      if (result != 0) {
        init_lens_update_context_10537c34(record_ptr, 0);
      }
    }
  }
  return result;
}
