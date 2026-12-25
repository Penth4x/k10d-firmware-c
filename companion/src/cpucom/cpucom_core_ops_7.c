/* cpucom_core_ops_7.c - Companion CPUCOM Core Part 7 (0xd6522..0xd7f5c)
 * Consolidated from 30 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (cc_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"
#include "lens_eeprom.h"

/* @k10d set_bit2_if_param_is_0x50 @ 0x000d6522
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 2 of DAT_0003c086, calls update_state_flags_and_dispatch, then clears bit 2,
 *   only when param_1 equals 0x50.
 * summary:
 *   The function checks if its single argument is 0x50. If so, it sets bit 2 (value 4) of
 *   the global DAT_0003c086, invokes the unverified callee update_state_flags_and_dispatch,
 *   and then clears bit 2 by masking with 0xfb. The role of DAT_0003c086 and
 *   update_state_flags_and_dispatch is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_set_bit2_if_param_is_0x50(int param_1)

{
  if (param_1 == 0x50) {
    BITS8(0x3c086).b2 = 1;
    update_state_flags_and_dispatch();
    IO8(0x3c086) = IO8(0x3c086) & 0xfb;
  }
  return;
}


/* @k10d dispatch_event_by_code_000d6552 @ 0x000d6552
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Switches on an event code and calls a handler plus a common post-processing routine.
 * summary:
 *   Takes a single integer parameter and dispatches to one of several handler functions
 *   based on its value (0x60-0x68, 99, 100). In every case, it calls FUN_000d5b38 with the
 *   same code value after the specific handler. For code 100, it also clears bit 1 of
 *   DAT_0003f3f2 and calls ae_copy_two_byte_value. The function returns 0.
 * @end */
uint32_t __attribute__((noinline, noipa)) cc_dispatch_event_by_code(uint32_t param_1)

{
  switch(param_1) {
  case 0x60:
    cc_copy_capped_byte_buffer();
    cc_init_globals_and_dispatch_event(0x60);
    break;
  case 0x61:
    cc_copy_bytes_from_table();
    cc_init_globals_and_dispatch_event(0x61);
    break;
  case 0x62:
    cc_copy_buffer_with_transform();
    cc_init_globals_and_dispatch_event(0x62);
    break;
  case 99:
    cc_iterate_dat_table_with_callback();
    cc_init_globals_and_dispatch_event(99);
    break;
  case 100:
    initialize_buffer_pair();
    BITS8(0x3f3f2).b1 = 0;
    ae_copy_two_byte_value();
    cc_init_globals_and_dispatch_event(100);
    break;
  case 0x65:
    cc_call_ea000_with_3fa_zero();
    cc_init_globals_and_dispatch_event(0x65);
    break;
  case 0x66:
    cc_clear_state_block_and_set_defaults();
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


/* @k10d call_function_from_table_000d65f4 @ 0x000d65f4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Indirectly calls a function pointer selected by an index from a global table.
 * summary:
 *   The function takes an integer index, adjusts it by -0x70, and uses it to index into the
 *   global table PTR_LAB_000fbd0c. It then calls the function pointer at that location. No
 *   other side effects or data manipulation are visible.
 * @end */
void __attribute__((noinline, noipa)) cc_call_function_from_table(int param_1)

{
  (*(code *)TBL_000fbd0c[param_1 + -0x70])();
  return;
}


/* @k10d call_function_from_table_000d671a @ 0x000d671a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Indirectly calls a function pointer selected by an index from a global table.
 * summary:
 *   The function takes an integer index, adjusts it by -0x70, and uses it to index into the
 *   global table PTR_LAB_000fbd0c. It then calls the function pointer at that location. No
 *   other side effects or data manipulation are visible.
 * @end */
void __attribute__((noinline, noipa)) cc_call_function_from_table_1(int param_1)

{
  (*(code *)TBL_000fbd0c[param_1 + -0x70])();
  return;
}


/* @k10d call_function_from_table_000d6732 @ 0x000d6732
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Indirectly calls a function pointer selected by an index from a global table.
 * summary:
 *   The function takes an integer index, adjusts it by -0xc0, and uses it to index into the
 *   global table PTR_LAB_000fbe4c. It then calls the function pointer found at that
 *   location. No other side effects or data manipulation are visible.
 * @end */
void __attribute__((noinline, noipa)) cc_call_function_from_table_2(int param_1)

{
  (*(code *)TBL_000fbe4c[param_1 + -0xc0])();
  return;
}


/* @k10d copy_capped_byte_buffer @ 0x000d6792
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies up to 0x40 bytes from a source buffer to a destination buffer, clamping the
 *   length to 64.
 * summary:
 *   The function reads a length from _DAT_0003c328 and clamps it to 0x40 (64) if it exceeds
 *   that value. It stores the source pointer and clamped length into _DAT_0003c2ca and
 *   _DAT_0003c2ce respectively. It then performs a byte-wise copy loop from the source
 *   buffer to the destination buffer for the clamped number of bytes.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_capped_byte_buffer(void)

{
  uint uVar1;
  int iVar2;
  
  if (0x40 < IO16(0x3c328)) {
    IO16(0x3c328) = 0x40;
  }
  IO32(0x3c2ca) = IO32(0x3c324);
  IO16(0x3c2ce) = IO16(0x3c328);
  uVar1 = 0;
  if (IO16(0x3c328) != 0) {
    iVar2 = 6;
    do {
      (&DAT_0003c2ca)[iVar2] = *(undefined1 *)(uVar1 + IO32(0x3c324));
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 1;
    } while (uVar1 < IO16(0x3c328));
  }
  return;
}


/* @k10d copy_bytes_from_table @ 0x000d67d6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies a variable number of bytes from a static table to a destination buffer.
 * summary:
 *   Reads a count from _DAT_0003c328 and a destination pointer from _DAT_0003c324. If the
 *   count is non-zero, it iterates up to that count, copying bytes from the table at
 *   DAT_0003c284 (starting at offset 6) into the destination buffer. No other side effects
 *   or callees are present.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_bytes_from_table(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (IO16(0x3c328) != 0) {
    iVar2 = 6;
    do {
      *(undefined1 *)(uVar1 + IO32(0x3c324)) = (&DAT_0003c284)[iVar2];
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 1;
    } while (uVar1 < IO16(0x3c328));
  }
  return;
}


/* @k10d process_pending_event_flags_000d6bf2 @ 0x000d6bf2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a global flag and dispatches to various handler functions based on a set of
 *   pending event bits.
 * summary:
 *   The function first checks bit 0 of DAT_0003c332. If set, it calls initialization
 *   routines and then enters a loop that processes specific event flags stored in
 *   DAT_0003c334 through DAT_0003c33c. Each non-zero flag triggers a corresponding handler
 *   function (e.g., dispatch_first_pending_callback,
 *   dispatch_pending_event_flags_000d6e60). The loop continues until a specific bit in
 *   DAT_00000001 is set or a termination condition in DAT_0003c332 is met. It also
 *   manipulates bits in DAT_00000401 and DAT_00000501 during the process.
 * @end */
void __attribute__((noinline, noipa)) cc_process_pending_event_flags(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  
  if ((IO16(0x3c332) & 1) != 0) {
    call_subroutine_with_arg_9();
    check_state_and_dispatch();
    IO8(0x3c054) = 0xff;
    IO8(0x96) = 0xff;
    if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((BITS8(0x3c395).b5 == 0))) {
      BITS8(0x3c05d).b4 = 1;
      IO16(0x3c332) = IO16(0x3c332) & 0xfffc;
      cc_toggle_bit_and_dispatch_k();
      uVar2 = IO8(0x401);
      uVar3 = IO8(0x501);
      BITS8(0x501).b2 = 1;
      BITS8(0x401).b2 = 0;
      cc_call_subroutine_with_0x40();
      bVar1 = IO8(0x1);
      while (((bVar1 & 4) == 0 && ((IO16(0x3c332) & 2) == 0))) {
        if ((IO16(0x3c332) & 0xfffd) != 0) {
          cc_dispatch_pending_flag_handlers();
        }
        if (IO16(0x3c334) != 0) {
          sm_dispatch_first_pending_callback();
        }
        if (IO16(0x3c336) != 0) {
          cc_dispatch_pending_event_flags();
        }
        if (IO16(0x3c338) != 0) {
          cc_dispatch_two_bitmask_handler_arrays();
        }
        if (IO16(0x3c33a) != 0) {
          cc_dispatch_pending_event_flags_1();
        }
        if (IO16(0x3c33c) != 0) {
          cc_dispatch_two_bitmask_handler_arrays();
        }
        bVar1 = IO8(0x1);
      }
      IO8(0x501) = uVar3;
      IO8(0x401) = uVar2;
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        BITS8(0x3c030).b2 = 0;
      }
      else {
        BITS8(0x3c030).b2 = 1;
      }
    }
    clear_state_flags_and_notify();
    if ((IO16(0x3c332) & 2) != 0) {
      IO16(0x3c332) = IO16(0x3c332) & 0xfffd;
      cc_call_subroutine_with_0x81();
    }
    BITS8(0x3c05d).b4 = 0;
  }
  return;
}


/* @k10d dispatch_pending_flag_handlers @ 0x000d6d2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks two 8-bit flag words and calls a handler for each set bit, clearing the bit
 *   before the call.
 * summary:
 *   The function tests bits 0-7 of DAT_0003c333 and DAT_0003c332 sequentially. For each set
 *   bit, it clears that bit in the global flag word and invokes a corresponding handler
 *   function (some bits trigger two calls). No arguments are passed to the handlers. The
 *   role of the individual handlers and the meaning of the flags are not determinable from
 *   the provided pseudocode and unverified callee names.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_pending_flag_handlers(void)

{
  if ((IO8(0x3c333) & 1) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xfe;
    cc_toggle_bit_and_dispatch_k();
  }
  if ((IO8(0x3c333) & 4) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xfb;
    cc_branch_on_flag_and_call_two_routines();
    cc_toggle_bit_and_dispatch_l();
  }
  if ((IO8(0x3c333) & 8) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xf7;
    cc_dispatch_state_to_handler();
    cc_toggle_bit_and_dispatch_m();
  }
  if ((IO8(0x3c333) & 0x10) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xef;
    cc_dispatch_on_state_byte();
    cc_toggle_bit_and_dispatch_n();
  }
  if ((IO8(0x3c333) & 0x20) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xdf;
    cc_dispatch_on_byte_flag();
    cc_toggle_bit_and_dispatch_o();
  }
  if ((IO8(0x3c333) & 0x40) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xbf;
    cc_set_bits_4_and_5_of_global();
    cc_toggle_bit_and_dispatch_p();
  }
  if ((IO8(0x3c333) & 0x80) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0x7f;
    cc_write_byte_to_ram_and_notify();
    cc_toggle_bit_and_dispatch_q();
  }
  if ((IO8(0x3c332) & 1) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xfe;
    cc_empty_stub();
    cc_toggle_bit_and_dispatch_r();
  }
  if ((IO8(0x3c332) & 2) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xfd;
    cc_call_d5afc_with_0x89();
  }
  if ((IO8(0x3c332) & 4) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xfb;
    cc_dispatch_on_state_variable();
    cc_call_d5afc_with_0x8a();
  }
  if ((IO8(0x3c332) & 8) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xf7;
    cc_dispatch_on_state_index();
    cc_call_d5afc_with_0x8b();
  }
  if ((IO8(0x3c332) & 0x10) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xef;
    cc_dispatch_on_byte_flag_1();
    cc_call_d5afc_with_0x8c();
  }
  if ((IO8(0x3c332) & 0x20) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xdf;
    cc_dispatch_on_byte_flag_2();
    cc_toggle_bit_and_dispatch_s();
  }
  if ((IO8(0x3c332) & 0x40) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0xbf;
    cc_unpack_and_write_byte_pairs();
    cc_toggle_bit_and_dispatch_t();
  }
  if ((IO8(0x3c332) & 0x80) != 0) {
    IO8(0x3c332) = IO8(0x3c332) & 0x7f;
    cc_call_d5afc_with_0x8f();
  }
  return;
}


/* @k10d dispatch_pending_event_flags_000d6e60 @ 0x000d6e60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks two 8-bit flag words and calls a handler for each set bit, clearing the bit
 *   before dispatch.
 * summary:
 *   The function iterates over bits 0-7 of DAT_0003c337 and bits 0-1 of DAT_0003c336. For
 *   each set bit, it clears the bit in the flag word and invokes a corresponding handler
 *   function (e.g., FUN_000d6266 for bit 0). The bit 1 handler in DAT_0003c336 includes
 *   additional logic involving verify_buffer_checksum and polling loops on DAT_00000001. No
 *   verified callee names are available to identify the specific subsystem.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_pending_event_flags(void)

{
  byte bVar1;
  int iVar2;
  
  if ((IO8(0x3c337) & 1) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xfe;
    cc_toggle_bit_and_dispatch_ac();
  }
  if ((IO8(0x3c337) & 2) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xfd;
    cc_toggle_bit_and_dispatch_ad();
  }
  if ((IO8(0x3c337) & 4) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xfb;
    cc_toggle_bit_and_dispatch_ae();
  }
  if ((IO8(0x3c337) & 8) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xf7;
    me_set_3_b4();
    cc_toggle_bit_and_dispatch_af();
  }
  if ((IO8(0x3c337) & 0x10) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xef;
    me_set_a_b7(IO8(0x3c340));
    cc_call_d5afc_with_0xa4();
  }
  if ((IO8(0x3c337) & 0x20) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xdf;
    cc_call_d5afc_with_0xa5();
  }
  if ((IO8(0x3c337) & 0x40) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xbf;
    cc_toggle_bit_and_dispatch_ag();
  }
  if ((IO8(0x3c337) & 0x80) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0x7f;
    IO8(0x3c13c) = IO8(0x3c083);
    lens_check_dispatch_state_flags();
    cc_toggle_bit_and_dispatch_ah();
  }
  if ((IO8(0x3c336) & 1) != 0) {
    IO8(0x3c336) = IO8(0x3c336) & 0xfe;
    cc_dispatch_mode_state_machine();
    if ((IO8(0x3c336) & 1) != 0) {
      IO8(0x3c336) = IO8(0x3c336) & 0xfe;
      cc_toggle_bit_and_dispatch_ai();
    }
  }
  if ((((IO8(0x3c336) & 2) != 0) && (IO8(0x3c336) = IO8(0x3c336) & 0xfd, (BITS8(0x3c126).b5 != 0))
      ) && ((BITS8(0x3c143).b6 != 0))) {
    BITS8(0xa).b7 = 0;
    cc_call_d5afc_with_0xa9();
    iVar2 = cc_poll_and_store_byte_stream();
    if (iVar2 == 0) {
      iVar2 = verify_buffer_checksum(0x3d000);
      if (iVar2 == 1) {
        cc_wait_and_copy_byte_to_dat(1);
      }
      else {
        cc_wait_and_copy_byte_to_dat(0);
      }
      BITS8(0xa).b7 = 0;
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        bVar1 = IO8(0x1);
        if ((bVar1 & 4) != 0) {
          bVar1 = IO8(0x1);
          if ((bVar1 & 7) >> 2 == 0) {
            IO8(0x3c030) = IO8(0x3c030) & 0xfb;
          }
          else {
            IO8(0x3c030) = IO8(0x3c030) | 4;
          }
          cc_toggle_bit_and_dispatch_a();
          break;
        }
        bVar1 = IO8(0x5);
      }
      do {
        bVar1 = IO8(0x1);
      } while ((bVar1 & 4) == 0);
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        IO8(0x3c030) = IO8(0x3c030) & 0xfb;
      }
      else {
        IO8(0x3c030) = IO8(0x3c030) | 4;
      }
      cc_toggle_bit_and_dispatch_a();
      initialize_buffer_pair();
      BITS8(0x3f3f2).b1 = 0;
      ae_copy_two_byte_value();
    }
  }
  return;
}


/* @k10d poll_and_store_byte_stream @ 0x000d7000
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Waits for a status flag, then reads a byte from a register and optionally copies a
 *   0x1bfe-byte buffer.
 * summary:
 *   The function polls DAT_00000005 and _DAT_00000001 for specific bit conditions. If a
 *   condition is met, it updates a flag in DAT_0003c030 and calls FUN_000d5fbe. Otherwise,
 *   it waits for DAT_00000005 bit 0, calls initialize_several_globals, and reads a byte
 *   from _DAT_000000c1 into DAT_0003c31a. If that byte is 0xf1, it loops 0x1bfe times,
 *   reading bytes from _DAT_000000c1 and writing them to memory at 0x3d000.
 * @end */
int __attribute__((noinline, noipa)) cc_poll_and_store_byte_stream(void)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  bVar1 = IO8(0x5);
  do {
    if ((bVar1 & 2) != 0) {
LAB_000d7044:
      if (iVar4 == 0) {
        __DI();
        BITS8(0xd1).b0 = 0;
        BITS8(0xa).b7 = 1;
        bVar1 = IO8(0x5);
        while ((bVar1 & 1) == 0) {
          bVar1 = IO8(0x5);
        }
        cc_initialize_several_globals();
        BITS8(0xa).b6 = 1;
        IO8(0xc1) = 0;
        BITS8(0xa).b6 = 0;
        bVar1 = IO8(0xc0);
        while ((bVar1 & 0x10) == 0) {
          bVar1 = IO8(0xc0);
        }
        IO8(0x3c31a) = IO8(0xc1);
        bVar1 = IO8(0x5);
        while ((bVar1 & 1) != 0) {
          bVar1 = IO8(0x5);
        }
        if (IO8(0x3c31a) == 0xf1) {
          uVar3 = 0;
          do {
            BITS8(0xa).b6 = 1;
            bVar1 = IO8(0x5);
            while ((bVar1 & 1) == 0) {
              bVar1 = IO8(0x5);
            }
            IO8(0xc1) = 0;
            BITS8(0xa).b6 = 0;
            bVar1 = IO8(0xc0);
            while ((bVar1 & 0x10) == 0) {
              bVar1 = IO8(0xc0);
            }
            uVar2 = IO8(0xc1);
            *(undefined1 *)(uVar3 + 0x3d000) = uVar2;
            bVar1 = IO8(0x5);
            while ((bVar1 & 1) != 0) {
              bVar1 = IO8(0x5);
            }
            uVar3 = uVar3 + 1;
          } while (uVar3 < 0x1bfe);
        }
      }
      return iVar4;
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 4) != 0) {
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        BITS8(0x3c030).b2 = 0;
      }
      else {
        BITS8(0x3c030).b2 = 1;
      }
      cc_toggle_bit_and_dispatch_a();
      iVar4 = 1;
      goto LAB_000d7044;
    }
    bVar1 = IO8(0x5);
  } while( true );
}


/* @k10d wait_and_copy_byte_to_dat @ 0x000d710e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Polls two status bits in DAT_00000005 and DAT_000000c0, then copies a byte from
 *   DAT_000000c2 into two DAT globals.
 * summary:
 *   The function busy-waits until bit 0 of DAT_00000005 is set and bit 4 of DAT_000000c0 is
 *   set. It stores the byte at DAT_000000c2 into DAT_0003c31a, waits for bit 0 of
 *   DAT_00000005 to clear then set again, and writes param_1 into the low byte of
 *   DAT_000000c1. It clears bit 6 of DAT_0000000a, waits for bit 4 of DAT_000000c0 to be
 *   set again, stores DAT_000000c2 into DAT_0003c284, and waits for bit 0 of DAT_00000005
 *   to clear. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_wait_and_copy_byte_to_dat(uint8_t param_1)

{
  byte bVar1;
  
  BITS8(0xa).b6 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x5);
  }
  IO8(0xc1) = 0xf1;
  BITS8(0xa).b6 = 0;
  bVar1 = IO8(0xc0);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0xc0);
  }
  IO8(0x3c31a) = IO8(0xc1);
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) != 0) {
    bVar1 = IO8(0x5);
  }
  BITS8(0xa).b6 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x5);
  }
  IO8(0xc1) = param_1;
  BITS8(0xa).b6 = 0;
  bVar1 = IO8(0xc0);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0xc0);
  }
  IO8(0x3c284) = IO8(0xc1);
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) != 0) {
    bVar1 = IO8(0x5);
  }
  return;
}


/* @k10d dispatch_pending_event_flags_000d71a6 @ 0x000d71a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Checks two 8-bit flag registers and calls a specific handler for each set bit, clearing
 *   the bit before dispatch.
 * summary:
 *   The function iterates through bits 0-7 of DAT_0003c33b and DAT_0003c33a. For each set
 *   bit, it clears the bit in the register and invokes a corresponding callee function
 *   (e.g., FUN_000d6396 for bit 0 of the first register). Some branches also update state
 *   variables like _DAT_0003c2ca or manipulate stack ae_values before calling the handler. The
 *   pattern is consistent with a software interrupt or event queue dispatcher.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_pending_event_flags_1(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined4 uVar7;
  
  if ((IO8(0x3c33b) & 1) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xfe;
    cc_toggle_bit_and_dispatch_aw();
  }
  if ((IO8(0x3c33b) & 2) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xfd;
    cc_call_d5afc_with_0xc1();
  }
  if ((IO8(0x3c33b) & 4) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xfb;
    clear_low_nibble_and_write();
    uVar2 = IO16(0x3c2ca);
    IO16(0x3c2ca) = IO16(0x3c2ca) & 0xff;
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x20) != 0) {
      IO8(0x3c2cb) = (undefined1)uVar2;
      IO16(0x3c2ca) = CONCAT11(2,IO8(0x3c2cb));
    }
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x40) == 0) {
      IO16(0x3c2ca) = IO16(0x3c2ca) | 0x100;
    }
    cc_toggle_bit_and_dispatch_ax();
  }
  if ((IO8(0x3c33b) & 8) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xf7;
    IO16(0x3c2ca) = IO16(0x3c404);
    cc_call_subroutine_with_arg_0xc3();
  }
  if ((IO8(0x3c33b) & 0x10) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xef;
    update_low_address_byte_state();
    configure_timer_channels();
    update_two_counter_deltas();
    cc_toggle_bit_and_dispatch_ay();
  }
  if ((IO8(0x3c33b) & 0x20) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xdf;
    lens_update_state_machine_flags();
    afs_dispatch_state_transition_3();
    cc_call_d5afc_with_0xc5();
  }
  if ((IO8(0x3c33b) & 0x40) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0xbf;
    afs_dispatch_status_and_write_nibbles();
    ae_process_camera_state_flags();
    cc_call_subroutine_with_ten();
    afs_dispatch_mode_transition_sequence();
    cc_call_subroutine_with_ten();
    afs_dispatch_status_and_write_nibbles();
    ae_process_camera_state_flags();
    cc_call_subroutine_with_ten();
    afs_dispatch_mode_transition_sequence();
    cc_toggle_bit_and_dispatch_az();
  }
  if ((IO8(0x3c33b) & 0x80) != 0) {
    IO8(0x3c33b) = IO8(0x3c33b) & 0x7f;
    lens_call_four_helpers_seq1();
    cc_toggle_bit_and_dispatch_ba();
  }
  if ((IO8(0x3c33a) & 1) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xfe;
    uVar3 = lens_set_0_b6(IO8(0x3c40b));
    IO16(0x3c2ca) = CONCAT11(uVar3,IO8(0x3c2cb));
    cc_toggle_bit_and_dispatch_bb();
  }
  if ((IO8(0x3c33a) & 2) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xfd;
    IO16(0x3c21e) = (ushort)IO8(0x3c40c);
    me_set_79_b7();
    IO16(0x3c2ca) = IO16(0x3c210);
    cc_toggle_bit_and_dispatch_bc();
  }
  if ((IO8(0x3c33a) & 4) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xfb;
    uVar7 = companion_read_ps();
    __DI();
    IO16(0x3c2ca) = afs_dispatch_command_by_index(IO8(0x3c40d));
    companion_write_ps(uVar7);
    cc_toggle_bit_and_dispatch_bd();
  }
  if ((IO8(0x3c33a) & 8) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xf7;
    cc_read_status_and_dispatch_mode();
    cc_call_d5afc_with_0xcb();
  }
  if ((IO8(0x3c33a) & 0x10) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0xef;
    lens_set_6_b6_1();
    ae_process_camera_state_flags();
    IO16(0x3c2ca) = *(ushort *)((uint)IO8(0x3c40f) * 4 + 0x3c500);
    IO16(0x3c2cc) = *(undefined2 *)(((uint)IO8(0x3c40f) * 2 + 1) * 2 + 0x3c500);
    cc_toggle_bit_and_dispatch_be();
  }
  if ((IO8(0x3c33a) & 0x80) != 0) {
    IO8(0x3c33a) = IO8(0x3c33a) & 0x7f;
    IO16(0x3c2ca) = CONCAT11(IO8(0x3c3ca),IO8(0x3c2cb));
    cc_toggle_bit_and_dispatch_bf();
  }
  return;
}


/* @k10d poll_flag_in_loop @ 0x000d739e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets and clears bits in DAT_0003ce62 while looping until bit 5 of DAT_0003cf0e is set.
 * summary:
 *   The function calls FUN_000cdaa4, sets bit 0 of DAT_0003ce62, clears DAT_0003ce63, and
 *   clears bit 3 of DAT_0003cf0e. It then enters a do-while loop that sets bit 1 of
 *   DAT_0003ce62, calls process_buffered_value_with_scaling and FUN_000d5642 with
 *   DAT_0003ce17, clears DAT_0003ce17 and bit 1 of DAT_0003ce08, and repeats until bit 5 of
 *   DAT_0003cf0e is set. Finally it calls clear_flag_and_set_state and FUN_000cdaa4, and
 *   clears bit 1 of DAT_0003ce62.
 * @end */
void __attribute__((noinline, noipa)) cc_poll_flag_in_loop(void)

{
  sm_dispatch_transition_and_clear_fields();
  IO8(0x3ce62) = IO8(0x3ce62) | 1;
  IO8(0x3ce63) = 0;
  IO8(0x3cf0e) = IO8(0x3cf0e) & 0xdf;
  do {
    IO8(0x3ce62) = IO8(0x3ce62) | 2;
    process_buffered_value_with_scaling();
    cc_wait_for_mode_flag_and_toggle(IO8(0x3ce17));
    IO8(0x3ce17) = 0;
    BITS8(0x3ce08).b1 = 0;
  } while ((IO8(0x3cf0e) & 0x20) == 0);
  clear_flag_and_set_state();
  sm_dispatch_transition_and_clear_fields();
  IO8(0x3ce62) = IO8(0x3ce62) & 0xfd;
  return;
}


/* @k10d FUN_000d73f2 @ 0x000d73f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_read_status_and_dispatch_mode(void)

{
  byte bVar1;
  
  IO8(0x3c48a) = 0x40;
  IO8(0x3c483) = 0x18;
  IO8(0x3f324) = 3;
  ae_process_camera_state_flags();
  call_e31d6_with_0x1b_and_low_nibble();
  IO16(0x3c010) = IO16(0x3c56c) & 0x3ff;
  call_e30ec_with_e_and_dat_3c010();
  cc_wait_for_mode_flag_and_toggle(10);
  if (IO8(0x3c40e) == '\x01') {
    IO8(0x3c00d) = 0x23;
  }
  else {
    IO8(0x3c00d) = 3;
  }
  write_byte_to_ram_and_call_two_routines(0xc,IO8(0x3c00d));
  if ((IO8(0x3f3e1) & 0x10) != 0) {
    write_masked_field_and_call_two_routines(0xf,4);
    me_read_3c00b_1();
  }
  IO8(0xd7) = 0x19;
  IO16(0xd4) = 0;
  IO16(0xee) = 1;
  IO16(0xe6) = 0xffff;
  IO8(0xd7) = 9;
  write_byte_to_ram_and_call_two_routines(0xb,0xa7);
  BITS8(0x57).b0 = 1;
  do {
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x40) != 0) {
      IO8(0xd7) = 0x19;
      IO16(0x3c2ca) = IO16(0xd4);
      goto LAB_000d74de;
    }
    bVar1 = IO8(0xef);
  } while ((bVar1 & 0x40) == 0);
  IO8(0xd7) = 0x19;
  IO16(0x3c2ca) = 0xffff;
LAB_000d74de:
  if ((IO8(0x3f3e1) & 0x10) != 0) {
    me_read_3c00b_2();
  }
  call_e31d6_with_0x1b_and_low_nibble();
  return;
}


/* @k10d branch_on_flag_and_call_two_routines @ 0x000d74f4
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Checks a global flag and calls two helper functions with different argument pairs
 *   depending on its value.
 * summary:
 *   Reads DAT_0003c3ec; if zero it calls write_masked_field_and_call_two_routines three
 *   times with (0x1d,0x280), (0x1d,0), and (0xd,0). Otherwise it calls
 *   write_byte_to_ram_and_call_two_routines(0xd,0x289) then
 *   write_masked_field_and_call_two_routines(0x1d,0x2c0). No other side effects are visible
 *   in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_branch_on_flag_and_call_two_routines(void)

{
  if (IO8(0x3c3ec) == '\0') {
    write_masked_field_and_call_two_routines(0x1d,0x280);
    write_masked_field_and_call_two_routines(0x1d,0);
    write_masked_field_and_call_two_routines(0xd,0);
  }
  else {
    write_byte_to_ram_and_call_two_routines(0xd,0x289);
    write_masked_field_and_call_two_routines(0x1d,0x2c0);
  }
  return;
}


/* @k10d dispatch_state_to_handler @ 0x000d753e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a state byte and calls a handler with 0, 1, or 2 based on its value.
 * summary:
 *   Checks the global DAT_0003c3ed. If it is 1, calls
 *   pa_read_3c008(1); if 2, calls
 *   pa_read_3c008(2); otherwise calls
 *   pa_read_3c008(0). The specific meaning of the state ae_values and
 *   the handler's role are unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_state_to_handler(void)

{
  if (IO8(0x3c3ed) == '\x01') {
    pa_read_3c008(1);
  }
  else if (IO8(0x3c3ed) == '\x02') {
    pa_read_3c008(2);
  }
  else {
    pa_read_3c008(0);
  }
  return;
}


/* @k10d dispatch_on_state_byte_000d7570 @ 0x000d7570
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls a common preamble then branches on a state byte to invoke one of several handler
 *   functions.
 * summary:
 *   The function first calls call_subroutine_with_arg_9 unconditionally. It then reads the
 *   byte at DAT_0003c3ee and dispatches to different callees based on its value: 0 calls
 *   two functions, 1 calls one, 2 sets a bit in DAT_0003c00a and calls
 *   write_byte_to_ram_and_call_two_routines, 3 calls another, and ae_values 10-21 call
 *   update_value_if_flags_set, set a bit in DAT_0003c023, and call forward_byte_with_flag
 *   with a value from a table. No verified names are available for the callees or the state
 *   variable, so the specific subsystem is unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_state_byte(void)

{
  call_subroutine_with_arg_9();
  if (IO8(0x3c3ee) == 0) {
    pa_write_6_3();
    clear_three_status_bits();
  }
  else if (IO8(0x3c3ee) == 1) {
    update_nibble_via_callback();
  }
  else if (IO8(0x3c3ee) == 2) {
    BITS8(0x3c00a).b1 = 1;
    write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  }
  else if (IO8(0x3c3ee) == 3) {
    pa_write_6_2();
  }
  else if ((9 < IO8(0x3c3ee)) && (IO8(0x3c3ee) < 0x16)) {
    update_value_if_flags_set();
    BITS8(0x3c023).b2 = 1;
    forward_byte_with_flag(*(const ushort *)(0xfc5e0 + (IO8(0x3c3ee) - 10) * 2) & 0x7fff);
  }
  return;
}


/* @k10d dispatch_on_byte_flag_000d7604 @ 0x000d7604
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls a common routine, then branches to one of four handlers based on the value of
 *   DAT_0003c3ef, and clears bits 1 and 4 of DAT_00000006.
 * summary:
 *   The function first invokes process_state_flags_and_dispatch_000cb0c6 unconditionally.
 *   It then reads the byte at DAT_0003c3ef and dispatches to one of four callees
 *   (clear_sixteen_byte_block, clear_sixteen_byte_buffer, fill_sixteen_bytes_with_0xf, or
 *   fill_sixteen_bytes_with_0xf0) depending on whether the value is 0, 1, 2, or 3. Finally,
 *   it clears bits 1 and 4 of the global DAT_00000006 by ANDing it with 0xcf. The specific
 *   roles of the callees and the meaning of the flag byte are not determinable from the
 *   provided information.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_byte_flag(void)

{
  byte bVar1;
  
  sm_process_state_flags_and_dispatch();
  if (IO8(0x3c3ef) == '\0') {
    clear_sixteen_byte_block();
  }
  else if (IO8(0x3c3ef) == '\x01') {
    clear_sixteen_byte_buffer();
  }
  else if (IO8(0x3c3ef) == '\x02') {
    fill_sixteen_bytes_with_0xf();
  }
  else if (IO8(0x3c3ef) == '\x03') {
    fill_sixteen_bytes_with_0xf0();
  }
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0xcf;
  return;
}


/* @k10d set_bits_4_and_5_of_global_000d7654 @ 0x000d7654
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bits 4 and 5 of the global variable at address 0x6.
 * summary:
 *   The function performs a bitwise OR operation on the global variable DAT_00000006 with
 *   the constant 0x30. This action sets bit 4 and bit 5 of the variable to 1 while leaving
 *   other bits unchanged. No other operations or side effects are present.
 * @end */
void __attribute__((noinline, noipa)) cc_set_bits_4_and_5_of_global(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x30;
  return;
}


/* @k10d FUN_000d765c @ 0x000d765c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_write_byte_to_ram_and_notify(void)

{
  write_byte_to_ram_and_call_two_routines(IO8(0x3c3f2),IO16(0x3c3f0));
  return;
}


/* @k10d empty_stub_000d7674 @ 0x000d7674
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is likely a placeholder
 *   or a no-op hook.
 * @end */
void __attribute__((noinline, noipa)) cc_empty_stub(void)

{
  return;
}


/* @k10d dispatch_on_state_variable @ 0x000d7676
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Switches on DAT_0003c3f4 to call one of several unverified functions and toggle bits in
 *   nearby globals.
 * summary:
 *   The function reads DAT_0003c3f4 and branches on ae_values 0,1,4,5,6,7,8,9. Each case calls
 *   an unverified callee (e.g. run_timed_polling_loop, wait_for_status_flag) and often sets
 *   then clears a bit in a nearby global (DAT_0003c214, DAT_0003c1ed, DAT_0003c1ea) or
 *   clears bit 0 of DAT_00000002. No callee names are verified, so the subsystem is
 *   unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_state_variable(void)

{
  byte bVar1;
  
  switch(IO8(0x3c3f4)) {
  case 0:
    run_timed_polling_loop();
    BITS8(0x2).b0 = 0;
    break;
  case 1:
    wait_for_status_flag();
    break;
  case 4:
    IO8(0x3c214) = IO8(0x3c214) | 2;
    run_timed_polling_loop();
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    IO8(0x3c214) = IO8(0x3c214) & 0xfd;
    break;
  case 5:
    me_set_3c1eb_b4();
    break;
  case 6:
    run_timed_wait_loop();
    break;
  case 7:
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x20;
    me_run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xdf;
    break;
  case 8:
    IO8(0x3c1e6) = IO8(0x3c3f5);
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x40;
    me_run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xbf;
    me_read_3c00b_2();
    break;
  case 9:
    IO8(0x3c1ea) = IO8(0x3c1ea) | 2;
    me_set_3c4bf_b3();
    IO8(0x3c1ea) = IO8(0x3c1ea) & 0xfd;
  }
  return;
}


/* @k10d dispatch_on_state_index_000d771a @ 0x000d771a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Switches on the value of DAT_0003c3f6 and calls one of eight handler functions.
 * summary:
 *   Reads the global DAT_0003c3f6 and branches on its value (0-7) to invoke a corresponding
 *   callee from me_set_f_b3 through me_write_5_5. No arguments are passed to the callees
 *   and no return value is used. The role of DAT_0003c3f6 and the specific behavior of each
 *   callee are not determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_state_index(void)

{
  switch(IO8(0x3c3f6)) {
  case 0:
    me_set_f_b3();
    break;
  case 1:
    me_write_5_1();
    break;
  case 2:
    me_write_5_2();
    break;
  case 3:
    clear_bit_23_after_call();
    break;
  case 4:
    me_write_f_1();
    break;
  case 5:
    me_write_5_3();
    break;
  case 6:
    me_write_5_4();
    break;
  case 7:
    me_write_5_5();
  }
  return;
}


/* @k10d dispatch_on_byte_flag_000d7774 @ 0x000d7774
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a one-byte flag and branches to clear or set low bits of a global, or calls one
 *   of two helpers.
 * summary:
 *   The function inspects DAT_0003c3f7. If it is 0, it clears the low two bits of
 *   DAT_00000002 and calls clear_bit_3_of_global_a. If 1 or 2, it sets bit 0 or bit 1 of
 *   DAT_00000002 respectively. If 3, it calls set_bit5_in_global_flag. No other ae_values are
 *   handled.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_byte_flag_1(void)

{
  byte bVar1;
  
  if (IO8(0x3c3f7) == '\0') {
    BITS8(0x2).b0 = 0;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfd;
    clear_bit_3_of_global_a();
  }
  else if (IO8(0x3c3f7) == '\x01') {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 1;
  }
  else if (IO8(0x3c3f7) == '\x02') {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 2;
  }
  else if (IO8(0x3c3f7) == '\x03') {
    set_bit5_in_global_flag();
  }
  return;
}


/* @k10d dispatch_on_byte_flag_000d77c2 @ 0x000d77c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Branches on the value of DAT_0003c3f8 (0, 1, or 2) to perform distinct state updates
 *   and call helper functions.
 * summary:
 *   The function reads the byte at DAT_0003c3f8 and executes one of three code paths. If
 *   the value is 0, it calls me_read_3c00b_2, modifies several global flags
 *   (clearing/setting bits in DAT_0003c00c, DAT_0000000b, DAT_00000424, DAT_00000404,
 *   DAT_00000004), and calls write_masked_field_and_call_two_routines and
 *   pa_fn_0e7944. If the value is 1, it calls me_read_3c00b_1. If the
 *   value is 2, it sets bit 6 of DAT_0003c00c and calls
 *   write_masked_field_and_call_two_routines. The specific roles of the globals and callees
 *   are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_byte_flag_2(void)

{
  byte bVar1;
  
  if (IO8(0x3c3f8) == '\0') {
    me_read_3c00b_2();
    BITS8(0x3c00c).b6 = 0;
    write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
    BITS8(0xb).b1 = 0;
    BITS8(0xb).b0 = 0;
    IO16(0x13e) = 0;
    bVar1 = IO8(0x424);
    IO8(0x424) = bVar1 & 0xf7;
    BITS8(0x404).b3 = 1;
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xf7;
    pa_check_bit6_and_call_helper();
  }
  else if (IO8(0x3c3f8) == '\x01') {
    me_read_3c00b_1();
  }
  else if (IO8(0x3c3f8) == '\x02') {
    BITS8(0x3c00c).b6 = 1;
    write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
  }
  return;
}


/* @k10d unpack_and_write_byte_pairs @ 0x000d784c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decodes 16-bit packed ae_values into separate high/low byte arrays and writes them to
 *   memory via a helper.
 * summary:
 *   The function branches on a flag (DAT_0003c3f9) to select one of two source/destination
 *   buffer pairs. It iterates through 16-bit words, extracting the upper 14 bits (shifted
 *   right by 2) and the lower 2 bits into separate byte arrays. It then calls
 *   check_and_run_two_routines to write these reconstructed byte pairs to specific memory
 *   addresses (0x1b0, 0x1a0/0x1a8, or 0x190/0x198 depending on the branch).
 * @end */
void __attribute__((noinline, noipa)) cc_unpack_and_write_byte_pairs(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  
  if (IO8(0x3c3f9) == '\0') {
    IO8(0x3f321) = IO8(0x3c3fa);
    check_and_run_two_routines(0x1b0,(uint)IO8(0x3f320) * 0x100 + (uint)IO8(0x3c3fa));
    iVar1 = 0;
    iVar3 = 4;
    iVar2 = 0;
    do {
      *(signed char *)(iVar1 + 0x3f300) = (signed char)((int)(uint)*(ushort *)(iVar2 + 0x3c500) >> 2);
      *(byte *)(iVar1 + 0x3f310) = (byte)*(undefined2 *)(iVar2 + 0x3c500) & 3;
      (&DAT_0003f301)[iVar1] = (signed char)((int)(uint)*(ushort *)(iVar2 + 0x3c502) >> 2);
      ((volatile uint8_t *)&DAT_0003f311)[iVar1] = (byte)*(undefined2 *)(iVar2 + 0x3c502) & 3;
      *(signed char *)(iVar1 + 0x3f302) = (signed char)((int)(uint)IO16(0x3c504 + iVar2) >> 2);
      *(byte *)(iVar1 + 0x3f312) = (byte)IO16(0x3c504 + iVar2) & 3;
      (&DAT_0003f303)[iVar1] = (signed char)((int)(uint)*(ushort *)(iVar2 + 0x3c506) >> 2);
      ((volatile uint8_t *)&DAT_0003f313)[iVar1] = (byte)*(undefined2 *)(iVar2 + 0x3c506) & 3;
      iVar2 = iVar2 + 8;
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + -1;
    } while (0 < iVar3);
    iStack_28 = 2;
    sVar5 = 0x1a0;
    iStack_24 = 0;
    iVar1 = 1;
    sVar4 = 0x1a8;
    do {
      check_and_run_two_routines(sVar5,(uint)*(byte *)(iStack_24 + 0x3f300) * 0x100 +
                         (uint)*(byte *)(iVar1 + 0x3f300));
      check_and_run_two_routines(sVar4,(uint)*(byte *)(iStack_24 + 0x3f310) * 0x100 +
                         (uint)*(byte *)(iVar1 + 0x3f310));
      check_and_run_two_routines(sVar5 + 1,
                   (uint)*(byte *)(iStack_24 + 0x3f302) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f302));
      check_and_run_two_routines(sVar4 + 1,
                   (uint)*(byte *)(iStack_24 + 0x3f312) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f312));
      check_and_run_two_routines(sVar5 + 2,
                   (uint)IO8(0x3f304 + iStack_24) * 0x100 +
                   (uint)IO8(0x3f304 + iVar1));
      check_and_run_two_routines(sVar4 + 2,
                   (uint)*(byte *)(iStack_24 + 0x3f314) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f314));
      check_and_run_two_routines(sVar5 + 3,
                   (uint)*(byte *)(iStack_24 + 0x3f306) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f306));
      check_and_run_two_routines(sVar4 + 3,
                   (uint)*(byte *)(iStack_24 + 0x3f316) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f316));
      sVar4 = sVar4 + 4;
      sVar5 = sVar5 + 4;
      iVar1 = iVar1 + 8;
      iStack_24 = iStack_24 + 8;
      iStack_28 = iStack_28 + -1;
    } while (0 < iStack_28);
  }
  else if (IO8(0x3c3f9) == '\x01') {
    IO8(0x3f320) = IO8(0x3c3fa);
    check_and_run_two_routines(0x1b0,(uint)IO8(0x3c3fa) * 0x100 + (uint)IO8(0x3f321));
    iVar1 = 0;
    iVar3 = 4;
    iVar2 = 0;
    do {
      *(signed char *)(iVar1 + 0x3f2e0) = (signed char)((int)(uint)*(ushort *)(iVar2 + 0x3c500) >> 2);
      *(byte *)(iVar1 + 0x3f2f0) = (byte)*(undefined2 *)(iVar2 + 0x3c500) & 3;
      (&DAT_0003f2e1)[iVar1] = (signed char)((int)(uint)*(ushort *)(iVar2 + 0x3c502) >> 2);
      (&DAT_0003f2f1)[iVar1] = (byte)*(undefined2 *)(iVar2 + 0x3c502) & 3;
      *(signed char *)(iVar1 + 0x3f2e2) = (signed char)((int)(uint)IO16(0x3c504 + iVar2) >> 2);
      *(byte *)(iVar1 + 0x3f2f2) = (byte)IO16(0x3c504 + iVar2) & 3;
      (&DAT_0003f2e3)[iVar1] = (signed char)((int)(uint)*(ushort *)(iVar2 + 0x3c506) >> 2);
      (&DAT_0003f2f3)[iVar1] = (byte)*(undefined2 *)(iVar2 + 0x3c506) & 3;
      iVar2 = iVar2 + 8;
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + -1;
    } while (0 < iVar3);
    iStack_20 = 2;
    sVar5 = 400;
    iStack_1c = 0;
    iVar1 = 1;
    sVar4 = 0x198;
    do {
      check_and_run_two_routines(sVar5,(uint)*(byte *)(iStack_1c + 0x3f2e0) * 0x100 +
                         (uint)*(byte *)(iVar1 + 0x3f2e0));
      check_and_run_two_routines(sVar4,(uint)*(byte *)(iStack_1c + 0x3f2f0) * 0x100 +
                         (uint)*(byte *)(iVar1 + 0x3f2f0));
      check_and_run_two_routines(sVar5 + 1,
                   (uint)*(byte *)(iStack_1c + 0x3f2e2) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f2e2));
      check_and_run_two_routines(sVar4 + 1,
                   (uint)*(byte *)(iStack_1c + 0x3f2f2) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f2f2));
      check_and_run_two_routines(sVar5 + 2,
                   (uint)*(byte *)(iStack_1c + 0x3f2e4) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f2e4));
      check_and_run_two_routines(sVar4 + 2,
                   (uint)*(byte *)(iStack_1c + 0x3f2f4) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f2f4));
      check_and_run_two_routines(sVar5 + 3,
                   (uint)*(byte *)(iStack_1c + 0x3f2e6) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f2e6));
      check_and_run_two_routines(sVar4 + 3,
                   (uint)*(byte *)(iStack_1c + 0x3f2f6) * 0x100 + (uint)*(byte *)(iVar1 + 0x3f2f6));
      sVar4 = sVar4 + 4;
      sVar5 = sVar5 + 4;
      iVar1 = iVar1 + 8;
      iStack_1c = iStack_1c + 8;
      iStack_20 = iStack_20 + -1;
    } while (0 < iStack_20);
  }
  return;
}


/* @k10d dispatch_mode_state_machine @ 0x000d7c8a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution based on the value of DAT_0003c084, invoking different sequences of
 *   sub-functions for each state.
 * summary:
 *   The function acts as a central dispatcher, checking the state variable DAT_0003c084
 *   (ae_values 0, 1, 2, -0x80) to determine which set of operations to perform. For states 0,
 *   1, and 2, it calls various initialization or update functions (e.g.,
 *   clear_flag_bit1_in_global, clear_bit7_and_call_helper) and concludes with FUN_000d62b6.
 *   For state -0x80, it enters a loop that repeatedly calls update_low_address_byte_state,
 *   configure_timer_channels, and others until a termination condition is met, suggesting a
 *   polling or wait state. The function also manipulates flags in DAT_0003c336 and
 *   DAT_000000ed.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_mode_state_machine(void)

{
  byte bVar1;
  int iVar2;
  
  if (IO8(0x3c084) == '\0') {
    clear_flag_bit1_in_global();
    clear_bit2_and_bit7_flags();
    cc_toggle_bit_and_dispatch_ai();
  }
  else if (IO8(0x3c084) == '\x01') {
    if ((IO8(0x3c02f) & 1) == 0) {
      bVar1 = IO8(0xb);
      if ((bVar1 & 4) == 0) {
        afs_clear_bit7_and_call_helper();
        if ((BITS8(0x3c00f).b6 == 0)) {
          call_subroutine_with_arg_9();
          update_state_flags_and_dispatch();
        }
        if ((IO8(0x3c02f) & 1) == 0) {
          lens_set_8_b1();
        }
      }
    }
    else {
      clear_bit2_and_bit7_flags();
    }
    cc_toggle_bit_and_dispatch_ai();
  }
  else if (IO8(0x3c084) == '\x02') {
    if ((IO8(0x3c02f) & 1) == 0) {
      bVar1 = IO8(0x8);
      if ((bVar1 & 2) == 0) {
        afs_clear_bit7_and_call_helper();
        if ((BITS8(0x3c00f).b6 == 0)) {
          call_subroutine_with_arg_9();
          update_state_flags_and_dispatch();
        }
        if ((IO8(0x3c02f) & 1) == 0) {
          wait_for_flag_clear();
        }
      }
    }
    else {
      clear_flag_bit1_in_global();
    }
    cc_toggle_bit_and_dispatch_ai();
  }
  else if (IO8(0x3c084) == 0x80) {
    iVar2 = afs_set_flag_and_call_helper();
    if (iVar2 != 0) {
      cc_call_d5642_with_100();
    }
    clear_three_status_bits();
    cc_toggle_bit_and_dispatch_ai();
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while( true ) {
      update_low_address_byte_state();
      configure_timer_channels();
      cc_toggle_bit_and_dispatch_a();
      cc_call_subroutine_with_ten();
      if ((IO8(0x3c084) == 0xff) || ((IO8(0x3c030) & 4) != 0)) break;
      if (IO8(0x3c084) == '\0') {
        clear_flag_bit1_in_global();
        clear_bit2_and_bit7_flags();
        if ((IO8(0x3c336) & 1) != 0) {
          IO8(0x3c336) = IO8(0x3c336) & 0xfe;
          cc_toggle_bit_and_dispatch_ai();
        }
      }
      else if (IO8(0x3c084) == '\x01') {
        lens_set_8_b1();
        if ((IO8(0x3c336) & 1) != 0) {
          IO8(0x3c336) = IO8(0x3c336) & 0xfe;
          cc_toggle_bit_and_dispatch_ai();
        }
      }
      else if ((IO8(0x3c084) == '\x02') && (wait_for_flag_clear(), (IO8(0x3c336) & 1) != 0)) {
        IO8(0x3c336) = IO8(0x3c336) & 0xfe;
        cc_toggle_bit_and_dispatch_ai();
      }
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
      increment_state_counters();
    }
    if ((IO8(0x3c030) & 4) != 0) {
      cc_toggle_bit_and_dispatch_a();
    }
    if ((IO8(0x3c336) & 1) != 0) {
      IO8(0x3c336) = IO8(0x3c336) & 0xfe;
      cc_toggle_bit_and_dispatch_ai();
    }
    clear_flag_bit1_in_global();
    clear_bit2_and_bit7_flags();
  }
  else if ((IO8(0x3c336) & 1) != 0) {
    IO8(0x3c336) = IO8(0x3c336) & 0xfe;
    cc_toggle_bit_and_dispatch_ai();
  }
  return;
}


/* @k10d write_32_shorts_via_mmio @ 0x000d7e60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes 32 short ae_values into a buffer at param_1 by reading them from MMIO registers in
 *   a 4x8 loop.
 * summary:
 *   The function iterates 4 times over an outer loop and 8 times over an inner loop. In
 *   each iteration, it polls DAT_00000079 and _DAT_00000082 for bit 6, then writes the low
 *   16 bits of _DAT_00000082 and _DAT_00000088 to offsets calculated from param_1, iVar2,
 *   and the outer loop index. It also updates DAT_00000078, DAT_0000007a, DAT_00000086, and
 *   _DAT_00000004, and calls busy_wait_on_mode_flag with arguments 0x96 and 7.
 * @end */
void __attribute__((noinline, noipa)) cc_write_32_shorts_via_mmio(int param_1)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  short sStack_1a;
  
  cc_busy_wait_on_mode_flag(0x96);
  sStack_1a = 0;
  do {
    iVar4 = 0;
    do {
      IO16(0x78) = 0x3000;
      IO16(0x7a) = 0xd88c;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      IO16(0x84) = 0;
      IO16(0x86) = 0xd88c;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      iVar3 = (uint)(byte)(&DAT_000fbf60)[iVar4] * 4 + sStack_1a * 0x40;
      uVar2 = IO16(0x82);
      *(undefined2 *)(iVar3 + param_1) = uVar2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      uVar2 = IO16(0x88);
      *(undefined2 *)(param_1 + iVar3 + 2) = uVar2;
      IO16(0x78) = 0x3000;
      IO16(0x7a) = 0xd88c;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      IO16(0x84) = 0;
      IO16(0x86) = 0xd88c;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      uVar2 = IO16(0x82);
      *(undefined2 *)(param_1 + iVar3 + 0x20) = uVar2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      uVar2 = IO16(0x88);
      *(undefined2 *)(param_1 + iVar3 + 0x22) = uVar2;
      bVar1 = IO8(0x4);
      IO8(0x4) = bVar1 & 0x8f | (&DAT_000fbf68)[iVar4] << 4;
      cc_busy_wait_on_mode_flag(7);
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 8);
    sStack_1a = sStack_1a + 1;
  } while (sStack_1a < 4);
  return;
}


/* @k10d poll_and_average_status_bytes @ 0x000d7f5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls status registers 32 times, stores byte pairs, and writes 16 averaged ae_values to
 *   memory.
 * summary:
 *   The function iterates 4 times, reading 8 samples per iteration by polling bit 6 of
 *   DAT_00000079 and _DAT_00000082. It stores the low and high bytes of these registers
 *   into a local buffer indexed by a lookup table. After collecting all samples, it sums
 *   the ae_values for each of 16 columns and stores the averaged results ((sum + 4) >> 3) to
 *   memory at 0x3c500. The function calls busy_wait_on_mode_flag with arguments 2 and 7,
 *   likely to configure the hardware for reading.
 * @end */
void __attribute__((noinline, noipa)) cc_poll_and_average_status_bytes(void)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ushort local_118 [128];
  
  iVar5 = 0;
  do {
    iVar4 = 0;
    do {
      cc_busy_wait_on_mode_flag(2);
      IO16(0x78) = 0x3000;
      IO16(0x7a) = 0xd88c;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      IO16(0x84) = 0;
      IO16(0x86) = 0xd88c;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 2;
      uVar3 = (uint)(byte)(&DAT_000fbf60)[iVar4];
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      uVar2 = IO16(0x82);
      local_118[iVar5 * 0x20 + uVar3 * 2] = uVar2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      uVar2 = IO16(0x88);
      local_118[iVar5 * 0x20 + uVar3 * 2 + 1] = uVar2;
      IO16(0x78) = 0x3000;
      IO16(0x7a) = 0xd88c;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      IO16(0x84) = 0;
      IO16(0x86) = 0xd88c;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      uVar2 = IO16(0x82);
      local_118[iVar5 * 0x20 + uVar3 * 2 + 0x10] = uVar2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      uVar2 = IO16(0x88);
      local_118[iVar5 * 0x20 + uVar3 * 2 + 0x11] = uVar2;
      bVar1 = IO8(0x4);
      IO8(0x4) = bVar1 & 0x8f | (&DAT_000fbf68)[iVar4] << 4;
      cc_busy_wait_on_mode_flag(7);
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 8);
    iVar5 = (int)(short)((short)iVar5 + 1);
  } while (iVar5 < 4);
  iVar5 = 0;
  do {
    uVar3 = 0;
    iVar4 = 0;
    do {
      uVar3 = uVar3 + local_118[iVar4 * 0x10 + iVar5] & 0xffff;
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 8);
    *(short *)(iVar5 * 2 + 0x3c500) = (short)(uVar3 + 4 >> 3);
    iVar5 = (int)(short)((short)iVar5 + 1);
  } while (iVar5 < 0x10);
  return;
}


/* @k10d copy_buffer_with_transform @ 0x000d6800
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a variable-length buffer from DAT_0003c324 to DAT_0003c2ce, applying a per-word
 *   transformation via me_fn_0e9fd2.
 * summary:
 *   Clamps the length stored in DAT_0003c328 to a maximum of 0x21 (33). Writes the source
 *   pointer and clamped length to DAT_0003c2ca and DAT_0003c2cc. Iterates through the
 *   source buffer, calling me_fn_0e9fd2 on each 16-bit word and storing the result
 *   sequentially into the destination buffer starting at DAT_0003c2ce.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_buffer_with_transform(void)

{
  undefined2 uVar1;
  uint uVar2;
  int iVar3;
  
  if (0x21 < IO16(0x3c328)) {
    IO16(0x3c328) = 0x21;
  }
  IO16(0x3c2ca) = (undefined2)IO32(0x3c324);
  IO16(0x3c2cc) = IO16(0x3c328);
  uVar2 = 0;
  if (IO16(0x3c328) != 0) {
    iVar3 = 0;
    do {
      uVar1 = me_clear_flags_update_status_reverse_bits(IO32(0x3c324) + uVar2 & 0xffff);
      IO16(0x3c2ce + iVar3) = uVar1;
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 2;
    } while (uVar2 < IO16(0x3c328));
  }
  return;
}


/* @k10d iterate_dat_table_with_callback @ 0x000d685a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Loops through a count in _DAT_0003c328, calling check_and_run_two_routines with a
 *   masked index and a value from DAT_0003c288.
 * summary:
 *   Checks if _DAT_0003c328 is non-zero. If so, iterates from 0 to that count, calling
 *   check_and_run_two_routines with the low 16 bits of (_DAT_0003c324 + index) and the
 *   16-bit value at DAT_0003c288 + (index*2). The specific role of the data or the callback
 *   is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_iterate_dat_table_with_callback(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (IO16(0x3c328) != 0) {
    iVar2 = 0;
    do {
      check_and_run_two_routines(IO32(0x3c324) + uVar1 & 0xffff, IO16(0x3c288 + iVar2));
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 2;
    } while (uVar1 < IO16(0x3c328));
  }
  return;
}

