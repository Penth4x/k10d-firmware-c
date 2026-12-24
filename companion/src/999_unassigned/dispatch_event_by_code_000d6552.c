/* @k10d dispatch_event_by_code_000d6552 @ 0x000d6552
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Switches on an event code and calls a handler plus a common post-processing routine.
 * summary:
 *   Takes a single integer parameter and dispatches to one of several handler functions
 *   based on its value (0x60-0x68, 99, 100). In every case, it calls FUN_000d5b38 with the
 *   same code value after the specific handler. For code 100, it also clears bit 1 of
 *   DAT_0003f3f2 and calls copy_two_byte_value. The function returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_eeprom.h"
#include "bits8.h"

uint32_t dispatch_event_by_code_000d6552(uint32_t param_1)

{
  switch(param_1) {
  case 0x60:
    copy_capped_byte_buffer();
    cc_init_globals_and_dispatch_event(0x60);
    break;
  case 0x61:
    copy_bytes_from_table();
    cc_init_globals_and_dispatch_event(0x61);
    break;
  case 0x62:
    copy_buffer_with_transform();
    cc_init_globals_and_dispatch_event(0x62);
    break;
  case 99:
    iterate_dat_table_with_callback();
    cc_init_globals_and_dispatch_event(99);
    break;
  case 100:
    initialize_buffer_pair();
    BITS8(0x3f3f2).b1 = 0;
    copy_two_byte_value();
    cc_init_globals_and_dispatch_event(100);
    break;
  case 0x65:
    call_ea000_with_3fa_zero();
    cc_init_globals_and_dispatch_event(0x65);
    break;
  case 0x66:
    clear_state_block_and_set_defaults();
    cc_init_globals_and_dispatch_event(0x66);
    break;
  case 0x67:
    lens_eeprom_cmd_0x67_read();
    cc_init_globals_and_dispatch_event(0x67);
    break;
  case 0x68:
    lens_eeprom_cmd_0x68_write();
    cc_init_globals_and_dispatch_event(0x68);
    break;
  default:
    break;
  }
  return 0;
}
