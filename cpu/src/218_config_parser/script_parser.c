#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "script_display_helper.h"
#include "script_parser.h"

/* @k10d get_or_init_ram_buffer_104b590a @ 0x104b590a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Returns a fixed SDRAM address, initializing it once via two unknown callees on first
 *   call.
 * summary:
 *   Checks the global iRam80049570; if zero, sets it to 1 and calls
 *   allocate_and_init_0x21c_struct with the return address 0x80049354 and
 *   prepend_to_singly_linked_list with 0x80010750. Always returns 0x80049354. The callees
 *   are unnamed, so the specific subsystem role is not determinable.
 * @end */
uint32_t script_parser_get_instance(void)

{
  if (iRam80049570 == 0) {
    iRam80049570 = 1;
    script_parser_new((void*)0x80049354/*SDRAM*/);
    prepend_to_singly_linked_list((void*)0x80010750/*SDRAM*/);
  }
  return 0x80049354/*SDRAM*/;
}

/* @k10d FUN_104b5942 @ 0x104b5942
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 217_error_display_handler (address-natural: after get_or_init_ram_buffer_104b590a 0x104b590a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void script_parser_reset(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  *(uint8_t *)(param_1 + 0x214) = 0;
  *(uint8_t *)(param_1 + 0x215) = 0;
  *(uint8_t *)(param_1 + 0x18) = 0;
  *(uint8_t *)(param_1 + 0x1e4) = 0;
  *(uint32_t *)(param_1 + 0x28) = 0;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint32_t *)(param_1 + 0x1e0) = 0;
  *(uint32_t *)(param_1 + 0x1e8) = 0;
  *(uint32_t *)(param_1 + 0x1ec) = 0;
  *(uint32_t *)(param_1 + 0x1f0) = 0;
  *(uint16_t *)(param_1 + 0x24) = 7;
  *(uint16_t *)(param_1 + 0x22) = 0xff;
  *(uint8_t *)(param_1 + 0x20) = 0;
  *(uint32_t *)(param_1 + 0x2c) = 0x32;
  *(uint32_t *)(param_1 + 0x30) = 0x32;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    iVar3 = param_1 + 0xa0;
    *(uint32_t *)(iVar1 + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar1 + 4 + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar1 + 8 + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar1 + 0xc + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar3 + iVar1 + 0x10) = 0xffffffff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x14;
  } while (-1 < iVar2);
  return;
}

/* @k10d call_helper_with_second_field_104b59ec @ 0x104b59ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 4 of the object pointed to by param_1 to
 *   call_single_helper_with_arg.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the word at offset +4, and
 *   forwards it as the sole argument to call_single_helper_with_arg. No other state is
 *   touched and no return value is used. The caller is release_object_resources_104b4bdc.
 * @end */
void script_parser_disable_display(int param_1)

{
  script_display_helper_disable((ScriptDisplayHelper *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 4))));
  return;
}

/* @k10d clear_field_and_call_helper @ 0x104b59fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_parser_clear_screen(int param_1)

{
  script_display_helper_clear_fb((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 4))));
  *(uint32_t *)(param_1 + 0x28) = 0;
  return;
}

/* @k10d iterate_three_step_range @ 0x104b5a1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a helper repeatedly over a range derived from three values, processing in chunks
 *   of three then one.
 * summary:
 *   The function calls parse_numeric_expression three times with the same arguments to
 *   obtain three values (uVar1, uVar2, uVar3). It stores uVar3 at offset 0x28 in param_1.
 *   It then computes a count based on uVar1 and uVar2 and loops, calling
 *   build_and_dispatch_parameter_block with an incrementing index (masked to 16 bits) and a
 *   fixed set of parameters (7, 0xff, 0) derived from a local struct. The loop processes
 *   indices in groups of three, then handles the remainder one by one.
 *   format_string_to_buffer_10545140 is called at the start to initialize a local buffer.
 * @end */
void script_parser_draw_lines(int param_1,char *param_2,void *r6_in,void *r7_in)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint32_t *puVar4;
  uint8_t *puVar5;
  uint16_t *puVar5_h;
  /* stock frame offsets 0x84..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_84[3];
    uint8_t pad_0_[20];
    int iStack_64;
    uint8_t pad_1_[8];
    uint8_t auStack_58[80];
  } frame_;
  puVar5 = (uint8_t *)frame_.auStack_84;
  puVar5_h = (uint16_t *)frame_.auStack_84;
  format_string_to_buffer_10545140(frame_.auStack_58,&DAT_105b88f4/*ROM*/,r6_in,r7_in);
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  uVar2 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  uVar3 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  *(uint *)(param_1 + 0x28) = uVar3;
  if (uVar1 < uVar2 + uVar1) {
    frame_.iStack_64 = ((uVar2 + uVar1) - uVar1) + -3;
    if (2 < frame_.iStack_64) {
      do {
        puVar4 = *(uint32_t **)(param_1 + 4);
        puVar5_h[1] = 7;
        puVar5_h[3] = 0xff;
        puVar5[0xb] = 0;
        script_display_helper_draw_text((ScriptDisplayHelper *)(uintptr_t)(puVar4),uVar1 & 0xffff,0,frame_.auStack_58,puVar5_h[1],
                     puVar5_h[3],puVar5[0xb]);
        puVar4 = *(uint32_t **)(param_1 + 4);
        puVar5_h[1] = 7;
        puVar5_h[3] = 0xff;
        puVar5[0xb] = 0;
        script_display_helper_draw_text((ScriptDisplayHelper *)(uintptr_t)(puVar4),uVar1 + 1 & 0xffff,0,frame_.auStack_58,puVar5_h[1],
                     puVar5_h[3],puVar5[0xb]);
        puVar4 = *(uint32_t **)(param_1 + 4);
        puVar5_h[1] = 7;
        puVar5_h[3] = 0xff;
        puVar5[0xb] = 0;
        script_display_helper_draw_text((ScriptDisplayHelper *)(uintptr_t)(puVar4),uVar1 + 2 & 0xffff,0,frame_.auStack_58,puVar5_h[1],
                     puVar5_h[3],puVar5[0xb]);
        frame_.iStack_64 = frame_.iStack_64 + -3;
        uVar1 = uVar1 + 3;
      } while (-1 < frame_.iStack_64);
    }
    frame_.iStack_64 = frame_.iStack_64 + 2;
    if (-1 < frame_.iStack_64) {
      do {
        puVar4 = *(uint32_t **)(param_1 + 4);
        puVar5_h[1] = 7;
        puVar5_h[3] = 0xff;
        puVar5[0xb] = 0;
        script_display_helper_draw_text((ScriptDisplayHelper *)(uintptr_t)(puVar4),uVar1 & 0xffff,0,frame_.auStack_58,puVar5_h[1],
                     puVar5_h[3],puVar5[0xb]);
        frame_.iStack_64 = frame_.iStack_64 + -1;
        uVar1 = uVar1 + 1;
      } while (-1 < frame_.iStack_64);
    }
  }
  return;
}

/* @k10d increment_and_call_with_struct_fields @ 0x104b5b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_parser_print_line(int param_1,void *param_2)

{
  if (9 < *(uint *)(param_1 + 0x28)) {
    *(uint32_t *)(param_1 + 0x28) = 0;
  }
  script_display_helper_draw_text((ScriptDisplayHelper *)(uintptr_t)(*(uint32_t **)(param_1 + 4)),*(uint *)(param_1 + 0x28) & 0xffff,0,param_2,
               *(uint16_t *)(param_1 + 0x24),*(uint16_t *)(param_1 + 0x22),
               *(char *)(param_1 + 0x20));
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 1;
  return;
}

/* @k10d store_byte_at_offset_0x20 @ 0x104b5bb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_parser_set_text_mode(int param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  *(char *)(param_1 + 0x20) = (char)uVar1;
  return;
}

/* @k10d store_result_at_offset_0x24 @ 0x104b5bd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_parser_set_fg_color(int param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  *(short *)(param_1 + 0x24) = (short)uVar1;
  return;
}

/* @k10d call_helper_with_value_0x91 @ 0x104b5bec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+4 to cmd_error_report along with the constant 0x91.
 * summary:
 *   This function is a thin wrapper that reads a 32-bit value from offset 4 of the object
 *   pointer in param_1 and forwards it, along with the immediate constant 0x91, to the
 *   callee cmd_error_report. It performs no other operations or side effects. The specific
 *   role of cmd_error_report is unknown, so the camera subsystem context cannot be
 *   determined.
 * @end */
void script_parser_report_too_large(int param_1)

{
  script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(uint32_t)(*(uint32_t *)(param_1 + 4))),0x91);
  return;
}

/* @k10d clear_struct_field_at_0x6c @ 0x104b5c00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_parser_clear_timer_flag(int param_1)

{
  *(uint32_t *)(param_1 + 0x6c) = 0;
  return;
}

/* @k10d FUN_104b5c0c @ 0x104b5c0c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 217_error_display_handler (address-natural: after clear_struct_field_at_0x6c 0x104b5c00)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void script_parser_set_timer_flag(int param_1)

{
  *(uint32_t *)(param_1 + 0x6c) = 1;
  return;
}

/* @k10d set_shutter_trigger_state @ 0x104b5c18
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Sets two struct fields to 0 or 1 based on a boolean parameter and calls a notification
 *   function.
 * summary:
 *   The function takes a pointer to a structure and an integer parameter. If the parameter
 *   is zero, it sets fields at offsets 0x78 and 0x80 to 0; otherwise, it sets them to 1. It
 *   then calls camera_shutter_trigger with the first field of the structure, the boolean
 *   result of the parameter check, and 0. The specific subsystem is not identifiable from
 *   the code alone.
 * @end */
void script_parser_set_status_reg(uint32_t *param_1,int param_2)

{
  if (param_2 == 0) {
    param_1[0x1e] = 0;
    param_1[0x20] = 0;
  }
  else {
    param_1[0x1e] = 1;
    param_1[0x20] = 1;
  }
  camera_shutter_trigger(*param_1,param_2 != 0,0);
  return;
}

/* @k10d FUN_104b5c4e @ 0x104b5c4e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 217_error_display_handler (address-natural: after set_shutter_trigger_state 0x104b5c18)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void script_parser_set_buffer(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  *(uint32_t *)(param_1 + 0xc) = param_3;
  return;
}

/* @k10d parse_colon_delimited_fields @ 0x104b5c58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_parser_scan_labels(int param_1)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  bool bVar8;
  int iVar9;
  uint uVar10;
  
  uVar10 = 0;
  uVar5 = 0;
  bVar8 = false;
  if (*(int *)(param_1 + 0xc) != 0) {
    iVar7 = -1;
    iVar2 = 1;
    iVar9 = 0;
    iVar3 = 0;
    do {
      iVar4 = iVar3;
      if (bVar8) {
        if ((*(char *)(*(int *)(param_1 + 8) + iVar7) == '\r') &&
           (*(char *)(*(int *)(param_1 + 8) + uVar5) == '\n')) {
          bVar8 = false;
          iVar4 = iVar2;
        }
      }
      else {
        iVar6 = *(int *)(param_1 + 8);
        cVar1 = *(char *)(iVar6 + uVar5);
        if (((cVar1 == ' ') || (cVar1 == '\t')) || ((cVar1 == '/') && (*(char *)(iVar6 + iVar2) == '/'))) {
          bVar8 = true;
        }
        else if (((*(char *)(iVar6 + iVar7) != '\r') || (iVar4 = iVar2, cVar1 != '\n')) &&
                (iVar4 = iVar3, cVar1 == ':')) {
          *(int *)(param_1 + 0xa0 + iVar9) = iVar3;
          uVar10 = uVar10 + 1;
          iVar9 = iVar9 + 4;
        }
      }
      if (0x50 < uVar10) {
        script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 4))),(uint32_t)(0x91));
        return;
      }
      iVar2 = iVar2 + 1;
      uVar5 = uVar5 + 1;
      iVar7 = iVar7 + 1;
      iVar3 = iVar4;
    } while (uVar5 < *(uint *)(param_1 + 0xc));
  }
  return;
}

/* @k10d FUN_104b5d02 @ 0x104b5d02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 217_error_display_handler (address-natural: after parse_colon_delimited_fields 0x104b5c58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void script_parser_seek_start(int param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  uVar2 = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    do {
      cVar1 = *(char *)(*(int *)(param_1 + 8) + uVar3);
      if ((cVar1 == '/') && (uVar2 < 2)) {
        uVar2 = uVar2 + 1;
      }
      else if ((uVar2 < 2) || ((cVar1 == '\n') || (cVar1 == '\r'))) {
        uVar2 = 0;
      }
      else {
        *(uint8_t *)(*(int *)(param_1 + 8) + uVar3) = 0x20;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < *(uint *)(param_1 + 0xc));
  }
  return;
}

/* @k10d match_verb_in_table @ 0x104b5d4a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Checks if a verb string matches any entry in a table of pointers, returning true and
 *   storing the match offset.
 * summary:
 *   Iterates through an array of string pointers located at param_1 + 0xa0, comparing each
 *   against the input string param_2. If a match is found, it calculates the end offset of
 *   the matched string and stores it in param_1 + 0x1e0. If no match is found, it calls
 *   cmd_error_report with a constant argument. The function returns a boolean indicating
 *   whether a match was successful.
 * @end */
bool script_parser_goto_label(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  int iVar7;
  
  bVar6 = false;
  if (*(int *)(param_1 + 0xa0) != -1) {
    iVar5 = *(int *)(param_1 + 8);
    iVar7 = 0;
    do {
      iVar4 = *(int *)(param_1 + 0xa0 + iVar7);
      if (*(char *)(iVar5 + iVar4) != '\0') {
        iVar2 = 0;
        iVar3 = iVar4;
        do {
          if (*(char *)(iVar5 + iVar3) == ':') {
            cVar1 = *(char *)(param_2 + iVar2);
            if (((cVar1 == '\0') || (cVar1 == ' ')) || (cVar1 == '\t')) {
              bVar6 = true;
            }
            if ((cVar1 == '/') || (*(char *)(param_2 + iVar2 + 1) == '/')) {
              bVar6 = true;
            }
            break;
          }
          if (*(char *)(param_2 + iVar2) != *(char *)(iVar5 + iVar3)) break;
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + 1;
        } while (*(char *)(iVar5 + iVar3) != '\0');
      }
      if (bVar6) {
        iVar3 = iVar4 + -1;
        iVar7 = iVar4;
        for (; ((iVar7 = iVar7 + 1, *(char *)(iVar5 + iVar3) != '\r' ||
                (*(char *)(iVar5 + iVar4) != '\n')) && (*(char *)(iVar5 + iVar4) != '\0'));
            iVar4 = iVar4 + 1) {
          iVar3 = iVar3 + 1;
        }
        *(int *)(param_1 + 0x1e0) = iVar7;
        break;
      }
      iVar7 = iVar7 + 4;
    } while (*(int *)(param_1 + 0xa0 + iVar7) != -1);
  }
  if (!bVar6) {
    script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 4))),(uint32_t)(0x90));
  }
  return bVar6;
}

/* @k10d check_condition_then_call_helper @ 0x104b5e12
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a status check fails, otherwise returns the result of a helper call.
 * summary:
 *   Calls read_offset_0x70 with param_1 to check a condition. If the result is non-zero, it
 *   immediately returns 1. If the result is zero, it calls match_verb_in_table with param_1
 *   and param_2 and returns that boolean result as an integer. The specific subsystem is
 *   unknown as the callees are not named.
 * @end */
uint script_parser_goto_if_true(int param_1,int param_2)

{
  int iVar1;
  bool bVar3;
  uint uVar2;
  
  iVar1 = script_parser_get_result_reg(param_1);
  if (iVar1 == 0) {
    bVar3 = script_parser_goto_label(param_1,param_2);
    uVar2 = (uint)bVar3;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d check_condition_then_evaluate @ 0x104b5e36
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Checks a primary condition, and if it fails, checks a secondary condition before
 *   evaluating a third predicate.
 * summary:
 *   The function first calls read_offset_0x70 with param_1. If that returns non-zero, it
 *   immediately returns 1. If it returns 0, it calls push_entry_to_ring_buffer with
 *   param_1. If that also returns 0, it returns 0. Otherwise, it calls match_verb_in_table
 *   with param_1 and param_2, returning the boolean result of that call. The logic
 *   implements a short-circuit evaluation of three dependent conditions.
 * @end */
uint script_parser_gosub_if_true(int param_1,int param_2)

{
  int iVar1;
  bool bVar3;
  uint uVar2;
  
  iVar1 = script_parser_get_result_reg(param_1);
  if (iVar1 == 0) {
    iVar1 = script_parser_push_call_stack(param_1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      bVar3 = script_parser_goto_label(param_1,param_2);
      uVar2 = (uint)bVar3;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d push_entry_to_ring_buffer @ 0x104b5e66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Appends a value to an 8-slot ring buffer and signals completion when full.
 * summary:
 *   Reads a count at offset 0x1f0. If less than 8, copies the value from offset 0x1e0 into
 *   the array at offset 500 (0x1f4) indexed by the count, increments the count, and returns
 *   true. If the count is 8 or more, calls cmd_error_report with the pointer at offset 4
 *   and argument 0x90, then returns false. The structure appears to be a fixed-size queue
 *   or buffer.
 * @end */
bool script_parser_push_call_stack(int param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(param_1 + 0x1f0);
  if (uVar1 < 8) {
    *(uint32_t *)(param_1 + 500 + uVar1 * 4) = *(uint32_t *)(param_1 + 0x1e0);
    *(int *)(param_1 + 0x1f0) = *(int *)(param_1 + 0x1f0) + 1;
  }
  else {
    script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 4))),0x90);
  }
  return uVar1 < 8;
}

/* @k10d pop_next_line_from_buffer @ 0x104b5ea6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Decrement a line counter and return the next line pointer from a buffer, or free the
 *   buffer when empty.
 * summary:
 *   Reads a counter at offset 0x1f0 of the object pointed to by param_1. If non-zero, it
 *   decrements the counter and copies the pointer at offset 0x1e0 + (counter-1)*4 into
 *   offset 0x1e0, effectively popping the next entry from a stack-like array. If the
 *   counter is zero, it calls cmd_error_report with the pointer at offset 4 and size 0x90,
 *   likely freeing or resetting the buffer. Returns true if a line was popped, false
 *   otherwise.
 * @end */
bool script_parser_pop_call_stack(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x1f0);
  if (iVar1 != 0) {
    *(int *)(param_1 + 0x1f0) = iVar1 + -1;
    *(uint32_t *)(param_1 + 0x1e0) = *(uint32_t *)(param_1 + 500 + (iVar1 + -1) * 4);
  }
  else {
    script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 4))),0x90);
  }
  return iVar1 != 0;
}

/* @k10d parse_and_store_error_code @ 0x104b5ee4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Parses a numeric error code from a string buffer, stores the value in an output
 *   pointer, and updates an internal state object.
 * summary:
 *   The function first checks a status via read_byte_at_offset_0x18_104b5ff2. If
 *   successful, it updates fields in the object pointed to by param_1 (offsets 0x14, 0x1e0,
 *   0x1e8, 0x1ec) and calls strip_whitespace_and_check_comment. It then scans the string in
 *   param_2 for a sequence of up to 9 digits (handling case conversion for hex-like
 *   characters), extracts the numeric value into *param_3, and compacts the remaining
 *   string in param_2. If the initial status check fails, it retrieves an error code via a
 *   function pointer at 0x104b6bb4 and stores it in *param_3.
 * @end */
uint32_t script_parser_next_instruction(int param_1,void *param_2,int *param_3)

{
  uint8_t *puVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  byte bVar7;
  byte *pbVar8;
  int iVar9;
  
  iVar6 = script_parser_is_key_waiting((uint32_t)param_1);
  if (iVar6 == 0) {
    script_parser_read_raw_line((int)(param_1), (uint)(*(uint32_t *)(param_1 + 0x1e0)), (uint8_t *)(param_2));
    if ((*(int *)(param_1 + 0x14) == *(int *)(param_1 + 0x1e8)) &&
       (*(char *)(param_1 + 0x1e4) == '\x01')) {
      *(uint32_t *)(param_1 + 0x14) = *(uint32_t *)(param_1 + 0x1ec);
    }
    *(uint32_t *)(param_1 + 0x1e0) = *(uint32_t *)(param_1 + 0x14);
    iVar6 = script_parser_strip_ws((void *)param_1,param_2);
    if (iVar6 == 0) {
      return 1;
    }
    iVar3 = 0;
    iVar9 = 0;
    iVar6 = 0;
    do {
      iVar4 = 0;
      pbVar8 = (byte *)(iVar9 + 0x105b85ac/*ROM*/);
      do {
        bVar7 = *(byte *)((int)param_2 + iVar4);
        if ((0x60 < bVar7) && (bVar7 < 0x7b)) {
          bVar7 = bVar7 - 0x20;
        }
        iVar5 = iVar6;
      } while (((bVar7 == *pbVar8) && (iVar4 = iVar4 + 1, iVar5 = iVar4, pbVar8[1] != 0)) &&
              (pbVar8 = pbVar8 + 1, iVar5 = iVar6, iVar4 < 9));
      iVar4 = iVar3;
      if (iVar5 != 0) break;
      iVar9 = iVar9 + 9;
      iVar3 = iVar3 + 1;
      iVar4 = 0x1a;
      iVar6 = iVar5;
    } while (iVar9 < 0xe1);
    if (iVar4 == 0x1a) {
      return 1;
    }
    *param_3 = iVar4;
    iVar6 = 0;
    cVar2 = *(char *)((int)param_2 + iVar5);
    while (cVar2 != '\0') {
      puVar1 = (uint8_t *)((int)param_2 + iVar5);
      iVar5 = iVar5 + 1;
      *(uint8_t *)((int)param_2 + iVar6) = *puVar1;
      iVar6 = iVar6 + 1;
      cVar2 = *(char *)((int)param_2 + iVar5);
    }
    *(uint8_t *)((int)param_2 + iVar6) = 0;
    script_parser_strip_ws((void *)param_1,param_2);
  }
  else {
    iVar6 = script_parser_get_last_key((int)param_2);
    *param_3 = iVar6;
  }
  return 0;
}

/* @k10d FUN_104b5fe6 @ 0x104b5fe6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 218_config_parser (address-natural: after parse_and_store_error_code 0x104b5ee4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void script_parser_set_key_wait(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  *(uint8_t *)(param_1 + 0x18) = 0;
  return;
}

/* @k10d read_byte_at_offset_0x18_104b5ff2 @ 0x104b5ff2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 218_config_parser (unit names are model-proposed)
 * @end */
uint8_t script_parser_is_key_waiting(int param_1)

{
  return *(uint8_t *)(param_1 + 0x18);
}

/* @k10d toggle_state_flag_with_callback @ 0x104b5ff8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 218_config_parser (unit names are model-proposed)
 * @end */
void script_parser_on_key_event(int param_1,int param_2,uint32_t param_3)

{
  if (*(char *)(param_1 + 0x18) == '\x01') {
    if (param_2 != 0) {
      script_parser_set_key_reg(param_1,param_3);
      *(uint8_t *)(param_1 + 0x18) = 0;
      *(uint32_t *)(param_1 + 0x1c) = 0;
    }
  }
  else {
    *(uint8_t *)(param_1 + 0x18) = 1;
    *(uint32_t *)(param_1 + 0x1c) = 2;
  }
  return;
}

/* @k10d decrement_or_init_counter @ 0x104b6034
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 218_config_parser (unit names are model-proposed)
 * @end */
void script_parser_wait_ticks(int param_1,void *param_2)

{
  uint uVar1;
  int iVar2;
  
  if (*(char *)(param_1 + 0x18) == '\x01') {
    iVar2 = *(int *)(param_1 + 0x34) + -1;
    *(int *)(param_1 + 0x34) = iVar2;
    if (iVar2 == 0) {
      *(uint8_t *)(param_1 + 0x18) = 0;
      *(uint32_t *)(param_1 + 0x1c) = 0;
    }
  }
  else {
    uVar1 = script_parser_ms_to_ticks(param_1,param_2,__frv_reg_unset(6),(void *)(__frv_reg_unset(7)));
    *(uint *)(param_1 + 0x34) = uVar1;
    *(uint8_t *)(param_1 + 0x18) = 1;
    *(uint32_t *)(param_1 + 0x1c) = 3;
  }
  return;
}

/* @k10d parse_quoted_path_segment @ 0x104b607a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Extracts a quoted string from param_2 and calls a handler with the extracted segment
 *   and a computed offset.
 * summary:
 *   The function scans param_2 for a substring enclosed in double quotes, copying it to a
 *   local buffer. It then calculates an offset based on the position of the closing quote
 *   and checks for specific delimiters like '%' or '/'. Finally, it calls
 *   format_string_to_buffer_10545140 with the extracted string and a pointer derived from
 *   either a constant or a call to parse_numeric_expression.
 * @end */
void script_parser_parse_quoted_str(uint32_t *param_1,int param_2,uint8_t *param_3,void *param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  char acStack_58 [80];
  
  iVar3 = 0;
  if (*(char *)(param_2 + 1) != '\"') {
    iVar2 = iVar3;
    do {
      iVar3 = iVar2 + 1;
      acStack_58[iVar2] = *(char *)(param_2 + iVar3);
      iVar2 = iVar3;
    } while (*(char *)(param_2 + 1 + iVar3) != '\"');
  }
  acStack_58[iVar3] = '\0';
  cVar1 = *(char *)(param_2 + iVar3);
  pvVar4 = (void *)0x25;
  if ((((cVar1 != '%') && (cVar1 != '\0')) && (cVar1 != '/')) &&
     (iVar2 = iVar3 + 1, *(char *)(param_2 + iVar2) != '/')) {
    while( true ) {
      iVar3 = iVar3 + 1;
      cVar1 = *(char *)(param_2 + iVar3);
      iVar2 = iVar2 + 1;
      if ((cVar1 == '%') || (cVar1 == '\0')) break;
      if ((cVar1 == '/') || (*(char *)(param_2 + iVar2) == '/')) break;
    }
  }
  if (*(char *)(param_2 + iVar3) == '%') {
    pvVar4 = (void *)script_parser_eval_expr(param_1,iVar3,(char *)param_2,param_4);
  }
  format_string_to_buffer_10545140(param_3,acStack_58,pvVar4,param_4);
  return;
}

/* @k10d apply_compound_assignment @ 0x104b612c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 218_config_parser (unit names are model-proposed)
 * @end */
void script_parser_exec_assign(uint32_t *param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = script_parser_parse_reg_id(param_1,(byte *)param_2,(uint32_t)param_3,(uint32_t)r7_in);
  cVar1 = *param_2;
  if (cVar1 == '=') {
    uVar3 = script_parser_eval_expr(param_1,1,param_2,r7_in);
    param_1[uVar2 + 0xe] = uVar3;
    goto LAB_104b642e;
  }
  if (cVar1 == '+') {
    if (param_2[1] == '=') {
      uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
      param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] + uVar3;
      goto LAB_104b642e;
    }
    if (param_2[1] == '+') {
      param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] + 1;
      goto LAB_104b642e;
    }
  }
  if (cVar1 == '-') {
    if (param_2[1] == '=') {
      uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
      param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] - uVar3;
      goto LAB_104b642e;
    }
    if (param_2[1] == '-') {
      param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] + -1;
      goto LAB_104b642e;
    }
  }
  if ((cVar1 == '*') && (param_2[1] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
    param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] * uVar3;
  }
  else if ((cVar1 == '/') && (param_2[1] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
    param_1[uVar2 + 0xe] = (uint)param_1[uVar2 + 0xe] / uVar3;
  }
  else if ((cVar1 == '%') && (param_2[1] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
    param_1[uVar2 + 0xe] = (uint)param_1[uVar2 + 0xe] % uVar3;
  }
  else if ((cVar1 == '|') && (param_2[1] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
    param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] | uVar3;
  }
  else if ((cVar1 == '&') && (param_2[1] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
    param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] & uVar3;
  }
  else if ((cVar1 == '^') && (param_2[1] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,2,param_2,r7_in);
    param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] ^ uVar3;
  }
  else if (((cVar1 == '<') && (param_2[1] == '<')) && (param_2[2] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,3,param_2,r7_in);
    param_1[uVar2 + 0xe] = param_1[uVar2 + 0xe] << ((byte)uVar3 & 0xf);
  }
  else if (((cVar1 == '>') && (param_2[1] == '>')) && (param_2[2] == '=')) {
    uVar3 = script_parser_eval_expr(param_1,3,param_2,r7_in);
    param_1[uVar2 + 0xe] = (uint)param_1[uVar2 + 0xe] >> (uVar3 & 0x1f);
  }
LAB_104b642e:
  if (uVar2 == 0x12) {
    script_parser_apply_shutter_arg(param_1);
  }
  return;
}

/* @k10d parse_numeric_expression @ 0x104b6444
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Parses a numeric string into a value, handling signs, hex, and percent-based
 *   expressions.
 * summary:
 *   The function skips leading whitespace and an optional minus sign. It then dispatches to
 *   helper functions (parse_exposure_mode_char for '%' expressions, parse_line_after_header
 *   for non-numeric, or count_lens_fw_update_chars for standard/hex integers) to compute
 *   the value. It pads the input string with spaces, calls
 *   strip_whitespace_and_check_comment, and returns the computed value (negated if a minus
 *   sign was present).
 * @end */
uint script_parser_eval_expr(uint32_t *param_1,int param_2,char *param_3,void *param_4)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  bool bVar7;
  uint uStack_c;
  
  uStack_c = 0;
  cVar1 = param_3[param_2];
  while (cVar1 == ' ') {
    param_2 = param_2 + 1;
    cVar1 = param_3[param_2];
  }
  cVar1 = param_3[param_2];
  if (cVar1 == '-') {
    param_2 = param_2 + 1;
  }
  bVar2 = param_3[param_2];
  if ((bVar2 < 0x30) || (0x39 < bVar2)) {
    if (bVar2 == 0x25) {
      param_2 = param_2 + 1;
      uVar4 = script_parser_parse_reg_id(param_1,(byte *)(param_3 + param_2),__frv_reg_unset(6),__frv_reg_unset(7));
      uStack_c = param_1[uVar4 + 0xe];
      bVar7 = param_2 < 0;
      bVar6 = param_2 == 0;
      goto LAB_104b653e;
    }
    uStack_c = script_parser_eval_term(param_1,param_3 + param_2,(uint32_t)param_3,(void *)(uint32_t)param_4);
  }
  else {
    if (bVar2 == 0x30) {
      if ((param_3[param_2 + 1] == 'x') || (param_3[param_2 + 1] == 'X')) {
        iVar3 = 0;
        param_2 = param_2 + 2;
      }
      else {
        iVar3 = 1;
      }
    }
    else {
      iVar3 = 2;
    }
    iVar3 = count_lens_fw_update_chars((byte *)(param_3 + param_2),DAT_105b88eb/*ROM*/ + iVar3 * 3,&uStack_c,param_4);
    if (iVar3 == -1) {
      script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(param_1[1])),(uint32_t)(0x90));
    }
    bVar2 = param_3[param_2];
    if (((bVar2 < 0x66) && (0x2f < bVar2)) && ((bVar2 & 0xf) < 10)) {
      do {
        param_2 = param_2 + 1;
        bVar2 = param_3[param_2];
        if ((0x65 < bVar2) || (bVar2 < 0x30)) goto LAB_104b653c;
      } while ((bVar2 & 0xf) < 10);
      bVar7 = param_2 < 0;
      bVar6 = param_2 == 0;
      goto LAB_104b653e;
    }
  }
LAB_104b653c:
  bVar7 = param_2 < 0;
  bVar6 = param_2 == 0;
LAB_104b653e:
  iVar3 = 0;
  if (!(bool)(bVar7 | bVar6)) {
    iVar5 = param_2 + -3;
    if (2 < iVar5) {
      do {
        param_3[iVar3] = ' ';
        param_3[iVar3 + 1] = ' ';
        param_3[iVar3 + 2] = ' ';
        iVar5 = iVar5 + -3;
        iVar3 = iVar3 + 3;
      } while (-1 < iVar5);
    }
    for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
      param_3[iVar3] = ' ';
      iVar3 = iVar3 + 1;
    }
  }
  script_parser_strip_ws(param_1,param_3);
  if (cVar1 == '-') {
    uStack_c = uStack_c ^ 0xffffffff;
  }
  return uStack_c;
}

/* @k10d check_and_store_result @ 0x104b6594
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions with the input parameters and stores the second result into
 *   a struct field.
 * summary:
 *   The function initializes two local variables to zero and passes them as output
 *   parameters to parse_line_terminated_record. If that call returns non-zero, it calls
 *   evaluate_comparison_expression, stores the result in the byte at offset 0x85 of the
 *   first parameter, and conditionally updates a local variable. Finally, it writes the
 *   local variable to offset 0x78 of the first parameter and returns 1 if the first check
 *   passed, or 0 otherwise.
 * @end */
uint32_t script_parser_exec_while(uint32_t *param_1,byte *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint auStack_10[2];
  
  auStack_10[0] = 0;
  auStack_10[1] = 0;
  iVar1 = script_parser_read_line((int)param_1,param_2,&auStack_10[0],&auStack_10[1]);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = script_parser_eval_cond(param_1,param_2,__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    *(char *)(param_1 + 0x85) = (char)iVar1;
    if (iVar1 == 1) {
      auStack_10[1] = auStack_10[0];
    }
    param_1[0x78] = auStack_10[1];
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d process_if_command_string @ 0x104b65e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Checks for an 'if' prefix in a command string and dispatches to a handler if found.
 * summary:
 *   The function first calls parse_line_terminated_record to validate or parse the input.
 *   If successful and a flag at offset 0x85 is clear, it checks if the command string
 *   starts with 'if' or 'IF'. If so, it blanks the prefix, calls
 *   strip_whitespace_and_check_comment and evaluate_comparison_expression, and stores the
 *   result in the flag. Otherwise, it sets the flag to 1. Finally, it writes a value from
 *   the stack to offset 0x78 of the object and returns 1 on success.
 * @end */
/* WARNING: Instruction at (ram,0x104b662a) overlaps instruction at (ram,0x104b6628)
    */

uint32_t script_parser_exec_if(uint32_t *param_1,char *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint auStack_10[2];
  
  auStack_10[0] = 0;
  auStack_10[1] = 0;
  iVar1 = script_parser_read_line((int)param_1,param_2,&auStack_10[0],&auStack_10[1]);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    if (*(char *)(param_1 + 0x85) == '\0') {
      if (((*param_2 == 'i') || (*param_2 == 'I')) && ((param_2[1] == 'f' || (param_2[1] == 'F'))))
      {
        *param_2 = ' ';
        param_2[1] = ' ';
        script_parser_strip_ws(param_1,param_2);
        iVar1 = script_parser_eval_cond(param_1,param_2,__frv_reg_unset(6),(void *)__frv_reg_unset(7));
        *(char *)(param_1 + 0x85) = (char)iVar1;
        if (iVar1 == 1) {
          auStack_10[1] = auStack_10[0];
        }
      }
      else {
        *(uint8_t *)(param_1 + 0x85) = 1;
        auStack_10[1] = auStack_10[0];
      }
    }
    param_1[0x78] = auStack_10[1];
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d process_two_stage_operation_104b6674 @ 0x104b6674
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Executes a two-stage operation on a state object, storing results in specific fields.
 * summary:
 *   The function first calls parse_line_terminated_record with the state object and a
 *   second parameter. If this initial call succeeds (returns non-zero), it calls
 *   evaluate_comparison_expression. The result of the second call is stored at offset 0x215
 *   in the state object. Depending on whether this result is 1, a flag at offset 0x79 is
 *   set to 1 or 0. A value from offset 0x7a is copied to offset 0x78. The function returns
 *   1 if the second stage was executed, 0 otherwise.
 * @end */
uint32_t script_parser_exec_else(uint32_t *param_1,byte *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint uStack_c;
  
  uStack_c = 0;
  param_1[0x7b] = param_1[4];
  iVar1 = script_parser_read_line((int)param_1,param_2,&uStack_c,param_1 + 0x7a);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = script_parser_eval_cond(param_1,param_2,__frv_reg_unset(6),(void *)__frv_reg_unset(7));
    *(char *)((int)param_1 + 0x215) = (char)iVar1;
    if (iVar1 == 1) {
      *(uint8_t *)(param_1 + 0x79) = 1;
    }
    else {
      *(uint8_t *)(param_1 + 0x79) = 0;
      uStack_c = param_1[0x7a];
    }
    param_1[0x78] = uStack_c;
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d parse_line_terminated_record @ 0x104b66d2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Extracts a CRLF-terminated line from a buffer and advances the read offset past it.
 * summary:
 *   The function reads a starting offset from param_1+0x1e0 into *param_3, then scans the
 *   buffer at param_1+8 for a '\r\n' sequence up to the length at param_1+0xc. It uses
 *   find_common_string_prefix with several DAT constants (likely format strings or command
 *   codes) to validate or process the extracted line. If a line is found, it updates
 *   *param_3 to the end of the line and continues scanning for subsequent lines until a
 *   condition fails, finally storing the final offset in *param_4 and returning 1. The
 *   repeated calls to find_common_string_prefix suggest it is a string formatting or
 *   comparison routine used to parse structured text data.
 * @end */
uint32_t script_parser_read_line(int param_1,void *param_2,uint *param_3,uint *param_4)

{
  struct {   /* the stock frame: SP-0x58 .. SP+0x0, every local at its stock offset */
    uint8_t auStack_58[80];
    uint8_t _pad_50[8];
  } _frm;
  uint uVar1;
  uint8_t *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  *param_3 = *(uint *)(param_1 + 0x1e0);
  iVar4 = (uintptr_t)(find_common_string_prefix(param_2,&DAT_105b8910/*ROM*/));
  if (iVar4 == 0) {
    uVar5 = *(uint *)(param_1 + 0x1e0);
    if (uVar5 < *(uint *)(param_1 + 0xc)) {
      iVar4 = *(int *)(param_1 + 8);
      puVar2 = ((uint8_t *)_frm.auStack_58 + 0x50);
      uVar1 = uVar5;
      do {
        uVar1 = uVar1 + 1;
        puVar2[-0x50] = *(uint8_t *)(iVar4 + uVar5);
        iVar4 = *(int *)(param_1 + 8);
        if ((*(char *)(iVar4 + uVar5) == '\r') && (*(char *)(iVar4 + uVar1) == '\n')) {
          puVar2[-0x50] = 0;
          break;
        }
        uVar5 = uVar5 + 1;
        puVar2 = puVar2 + 1;
      } while (uVar5 < *(uint *)(param_1 + 0xc));
    }
    iVar4 = (uintptr_t)(find_common_string_prefix(_frm.auStack_58,&DAT_105b8914/*ROM*/));
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      *param_3 = uVar5 + 2;
      iVar4 = 1;
    }
  }
  else {
    iVar4 = 1;
  }
  uVar5 = *param_3;
  if (iVar4 != 0) {
    uVar1 = *(uint *)(param_1 + 0xc);
    do {
      if (uVar5 < uVar1) {
        iVar3 = *(int *)(param_1 + 8);
        puVar2 = ((uint8_t *)_frm.auStack_58 + 0x50);
        uVar1 = uVar5;
        do {
          uVar1 = uVar1 + 1;
          puVar2[-0x50] = *(uint8_t *)(iVar3 + uVar5);
          iVar3 = *(int *)(param_1 + 8);
          if ((*(char *)(iVar3 + uVar5) == '\r') && (*(char *)(iVar3 + uVar1) == '\n')) {
            puVar2[(int)(_frm.auStack_58 + -(int)((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x50)) + 0x0))] = 0;
            uVar5 = uVar5 + 2;
            break;
          }
          uVar5 = uVar5 + 1;
          puVar2 = puVar2 + 1;
        } while (uVar5 < *(uint *)(param_1 + 0xc));
      }
      iVar3 = (uintptr_t)(find_common_string_prefix(_frm.auStack_58,&DAT_105b8918/*ROM*/));
      if (iVar3 == 0) {
        iVar3 = (uintptr_t)(find_common_string_prefix(_frm.auStack_58,&DAT_105b891c/*ROM*/));
        if (iVar3 != 0) {
          iVar4 = iVar4 + -1;
        }
      }
      else {
        iVar4 = iVar4 + 1;
      }
      uVar1 = *(uint *)(param_1 + 0xc);
      if (uVar1 <= uVar5) {
        return 0;
      }
    } while (iVar4 != 0);
  }
  *param_4 = uVar5;
  return 1;
}

/* @k10d clamp_value_to_max_50 @ 0x104b6828
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Calls a helper to compute a value, stores it in a struct field, and clamps it to a
 *   maximum of 50.
 * summary:
 *   The function calls parse_numeric_expression with param_1, 0, param_2, and the current
 *   r7 register. The return value is stored at offset 0x2c of the object pointed to by
 *   param_1. If the value exceeds 5000, it is overwritten with 0x32 (50). The final value
 *   at offset 0x2c is returned. The specific subsystem is not identifiable from the
 *   provided context.
 * @end */
uint32_t script_parser_set_delay_ms(int param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  *(uint *)(param_1 + 0x2c) = uVar1;
  if (5000 < uVar1) {
    *(uint32_t *)(param_1 + 0x2c) = 0x32;
  }
  return *(uint32_t *)(param_1 + 0x2c);
}

/* @k10d clamp_value_to_max_5000 @ 0x104b6856
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Calls a helper to compute a value, clamps it to 50 if it exceeds 5000, stores it in a
 *   struct field, and returns it.
 * summary:
 *   The function calls parse_numeric_expression with param_1, 0, param_2, and the current
 *   r7 register. It stores the result in the field at offset 0x30 of the object pointed to
 *   by param_1. If the result is greater than 5000, it overwrites the field with 0x32 (50).
 *   Finally, it returns the value stored in that field. The caller is
 *   call_sub_and_store_result.
 * @end */
uint32_t script_parser_set_tick_ms(int param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  *(uint *)(param_1 + 0x30) = uVar1;
  if (5000 < uVar1) {
    *(uint32_t *)(param_1 + 0x30) = 0x32;
  }
  return *(uint32_t *)(param_1 + 0x30);
}

/* @k10d FUN_104b687e @ 0x104b687e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 218_config_parser (address-natural: after clamp_value_to_max_5000 0x104b6856)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t script_parser_get_tick_ms(int param_1)

{
  return *(uint32_t *)(param_1 + 0x30);
}

/* @k10d execute_repeat_shutter_script @ 0x104b6884
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Initializes a sequence object, iterates through a string of commands, and dispatches
 *   each character to a handler.
 * summary:
 *   The function calls initialization routines on the object pointed to by param_1. It then
 *   reads a count from the object (param_1[0x1f]) and loops, calling
 *   parse_numeric_expression to retrieve a value from the string param_2 and passing it to
 *   camera_shutter_trigger. The loop terminates when the string is exhausted or the count
 *   is reached. Finally, it calls script_dispatcher with two previously retrieved values
 *   and returns the result of a comparison.
 * @end */
bool script_parser_exec_cmd(uint32_t *param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar6;
  
  script_parser_wait_busy_bit16(param_1);
  call_subroutine_with_offset_104b746c(*param_1);
  uVar1 = script_parser_eval_expr(param_1,0,param_2,r7_in);
  uVar2 = script_parser_eval_expr(param_1,0,param_2,r7_in);
  if (*param_2 == '\0') {
    param_1[0x1f] = 0;
  }
  else {
    uVar3 = script_parser_eval_expr(param_1,0,param_2,r7_in);
    param_1[0x1f] = uVar3;
  }
  store_value_at_offset_0x870(*param_1,param_1[0x1f]);
  iVar4 = param_1[0x1f];
  iVar5 = 0;
  if ((*param_2 != '\0') && (0 < iVar4)) {
    do {
      uVar6 = *param_1;
      uVar3 = script_parser_eval_expr(param_1,0,param_2,r7_in);
      camera_shutter_trigger(uVar6,uVar3,iVar5);
      iVar5 = iVar5 + 1;
      if (*param_2 == '\0') break;
    } while (iVar5 < iVar4);
  }
  iVar4 = script_parser_dispatch_cmd(param_1,uVar1,uVar2);
  return iVar4 != 1;
}

/* @k10d init_shutter_trigger_state @ 0x104b6936
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Issues four sequential configuration calls to a device object passed as the first
 *   argument.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls four helper functions in
 *   sequence: store_value_at_offset_0x870 with mode 2, camera_shutter_trigger twice with
 *   different register/value pairs (0x97,0 and 0,1), and script_dispatcher with parameters
 *   0x20 and 8. The callees are not yet named, so the specific subsystem (e.g., sensor,
 *   display, or companion chip) cannot be determined from the available information. The
 *   pattern suggests a multi-step initialization or state-change sequence on a single
 *   device handle.
 * @end */
void script_parser_init_shutter(uint32_t *param_1)

{
  store_value_at_offset_0x870(*param_1,2);
  camera_shutter_trigger(*param_1,0x97,0);
  camera_shutter_trigger(*param_1,0,1);
  script_parser_dispatch_cmd(param_1,0x20,8);
  return;
}

/* @k10d call_three_init_helpers_104b6972 @ 0x104b6972
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 218_config_parser (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions with fixed arguments to initialize or configure an
 *   object.
 * summary:
 *   The function takes a pointer to an object and calls three other functions:
 *   store_value_at_offset_0x870 with the object and 1, camera_shutter_trigger with the
 *   object, 1, and 0, and script_dispatcher with the object, 0, and 9. The specific roles
 *   of these callees are unknown, so the overall purpose is a sequence of initialization or
 *   configuration steps.
 * @end */
void script_parser_teardown_shutter(uint32_t *param_1)

{
  store_value_at_offset_0x870(*param_1,1);
  camera_shutter_trigger(*param_1,1,0);
  script_parser_dispatch_cmd(param_1,0,9);
  return;
}

/* @k10d read_offset_0x70 @ 0x104b69a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 218_config_parser (unit names are model-proposed)
 * @end */
uint32_t script_parser_get_result_reg(int param_1)

{
  return *(uint32_t *)(param_1 + 0x70);
}

/* @k10d store_value_at_offset_0x74 @ 0x104b69aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 218_config_parser (unit names are model-proposed)
 * @end */
void script_parser_set_key_reg(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x74) = param_2;
  return;
}

/* @k10d FUN_104b69b4 @ 0x104b69b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 122 bytes)
 * unit: 218_config_parser (address-natural: after store_value_at_offset_0x74 0x104b69aa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void script_parser_read_raw_line(int param_1,uint param_2,uint8_t *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  if (param_2 < *(uint *)(param_1 + 0xc)) {
    iVar4 = 0;
    iVar5 = *(int *)(param_1 + 8);
    uVar1 = param_2;
    uVar2 = param_2;
    do {
      uVar2 = uVar2 + 1;
      param_3[iVar4] = *(uint8_t *)(iVar5 + uVar1);
      iVar5 = *(int *)(param_1 + 8);
      if ((*(char *)(iVar5 + uVar1) == '\r') && (*(char *)(iVar5 + uVar2) == '\n')) {
        param_3[iVar4] = 0;
        *(uint *)(param_1 + 0x10) = param_2;
        iVar3 = param_2 + 2 + iVar4;
        break;
      }
      if (*(char *)(iVar5 + uVar1) == '\0') {
        *(uint *)(param_1 + 0x10) = param_2;
        iVar3 = *(int *)(param_1 + 0xc);
        break;
      }
      iVar4 = iVar4 + 1;
      uVar1 = uVar1 + 1;
    } while (iVar4 < 0x50);
    if (iVar3 == 0) {
      iVar3 = *(int *)(param_1 + 0xc);
    }
  }
  else {
    *param_3 = 0;
    iVar3 = *(int *)(param_1 + 0xc);
  }
  *(int *)(param_1 + 0x14) = iVar3;
  return;
}

/* @k10d strip_whitespace_and_check_comment @ 0x104b6a2e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Removes leading whitespace and @-prefixed tokens from a string, then checks if it
 *   starts with a // comment.
 * summary:
 *   The function modifies the input string in-place by skipping over leading spaces, tabs,
 *   commas, and sequences of '@' characters. It then compacts the remaining string to the
 *   beginning of the buffer. Finally, it checks if the resulting string starts with '//'
 *   and returns 0 if it does, or 1 otherwise. This behavior is consistent with parsing
 *   configuration or script lines where comments and specific prefixes are ignored.
 * @end */
uint32_t script_parser_strip_ws(void *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  
  cVar1 = *param_2;
  iVar3 = 0;
  if (cVar1 == ' ') goto LAB_104b6a54;
  if (cVar1 == ',') goto LAB_104b6a54;
  if (cVar1 == '\t') goto LAB_104b6a54;
  if (cVar1 == 0x81) {
    cVar2 = param_2[1];
    while (cVar2 == '@') {
LAB_104b6a54:
      do {
        iVar4 = iVar3;
        if ((param_2[iVar3] == 0x81) && (param_2[iVar3 + 1] == '@')) {
          iVar4 = iVar3 + 1;
        }
        iVar3 = iVar4 + 1;
      } while (((param_2[iVar3] == ' ') || (param_2[iVar3] == ',')) || (param_2[iVar3] == '\t'));
      if (param_2[iVar3] != 0x81) break;
      cVar2 = param_2[iVar4 + 2];
    }
  }
  iVar4 = 0;
  while (cVar1 != '\0') {
    param_2[iVar4] = param_2[iVar3];
    iVar4 = iVar4 + 1;
    iVar3 = iVar3 + 1;
    cVar1 = param_2[iVar4];
  }
  if ((*param_2 == '/') && (param_2[1] == '/')) {
    *param_2 = '\0';
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
  }
  return uVar5;
}

/* @k10d parse_and_mask_hex_string @ 0x104b6ad8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Parses a hex/decimal string via a helper, then blanks out the trailing digits of the
 *   input buffer.
 * summary:
 *   Detects a leading '0x' prefix to select a base-3 table offset, then calls
 *   count_lens_fw_update_chars to convert the string into a numeric value stored in a local
 *   (returned in r4). If the parse fails (-1), it calls cmd_error_report with 0x90. It then
 *   scans the string for trailing digit characters and overwrites them with spaces, finally
 *   calling strip_whitespace_and_check_comment with the object and the modified string.
 * @end */
uint32_t script_parser_parse_hex(int param_1,char *param_2,uint32_t param_3,void *param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar3 = 0;
  if (*param_2 == '0') {
    if ((param_2[1] == 'x') || (param_2[1] == 'X')) {
      iVar2 = 0;
      iVar3 = 2;
    }
    else {
      iVar2 = 1;
    }
  }
  else {
    iVar2 = 2;
  }
  iVar2 = count_lens_fw_update_chars((byte *)(param_2 + iVar3),DAT_105b88eb/*ROM*/ + iVar2 * 3,&uStack_c,param_4);
  if (iVar2 == -1) {
    script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 4))),(uint32_t)(0x90));
  }
  bVar1 = param_2[iVar3];
  if ((bVar1 < 0x66) && (0x2f < bVar1)) {
    while ((bVar1 & 0xf) < 10) {
      iVar3 = iVar3 + 1;
      bVar1 = param_2[iVar3];
      if ((0x65 < bVar1) || (bVar1 < 0x30)) break;
    }
  }
  iVar2 = 0;
  if (0 < iVar3) {
    iVar3 = iVar3 + -3;
    if (2 < iVar3) {
      do {
        param_2[iVar2] = ' ';
        param_2[iVar2 + 1] = ' ';
        param_2[iVar2 + 2] = ' ';
        iVar3 = iVar3 + -3;
        iVar2 = iVar2 + 3;
      } while (-1 < iVar3);
    }
    for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
      param_2[iVar2] = ' ';
      iVar2 = iVar2 + 1;
    }
  }
  script_parser_strip_ws((void *)param_1,param_2);
  return uStack_c;
}

/* @k10d FUN_104b6bb4 @ 0x104b6bb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 219_script_shutter_control (address-natural: after parse_and_mask_hex_string 0x104b6ad8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t script_parser_get_last_key(int param_1)

{
  return *(uint32_t *)(param_1 + 0x1c);
}

/* @k10d divide_result_by_field_0x30 @ 0x104b6bba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
uint script_parser_ms_to_ticks(int param_1,char *param_2,uint32_t param_3,void *r7_in)

{
  uint uVar1;
  
  uVar1 = script_parser_eval_expr((uint32_t *)param_1,0,param_2,r7_in);
  if (*(uint *)(param_1 + 0x30) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = uVar1 / *(uint *)(param_1 + 0x30);
  }
  return uVar1;
}

/* @k10d parse_exposure_mode_char @ 0x104b6c1e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Converts an ASCII character representing an exposure mode into an internal index and
 *   updates the state object.
 * summary:
 *   The function interprets the first byte of param_2 as an exposure mode character (P, Tv,
 *   Av, Sv, TAv, M, B, X) or a numeric value. For letters, it maps them to indices 0-15
 *   (e.g., 'P'->0, 'T'->13, 'A'->14, 'S'->16). For numeric values (0x30-0x39), it calls
 *   parse_and_mask_hex_string and read_state_at_offset_16 to update fields in the state
 *   object pointed to by param_1. It then normalizes the input character to a space if it
 *   was a letter, calls strip_whitespace_and_check_comment, and conditionally calls
 *   cmd_error_report if the resulting index is greater than 26. The return value is the
 *   internal mode index.
 * @end */
uint script_parser_parse_reg_id(uint32_t *param_1,byte *param_2,uint32_t r6_in,uint32_t r7_in)

{
  uint uVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  
  uVar1 = (uint)*param_2;
  uVar4 = 0;
  if ((uVar1 < 0x30) || (0x39 < uVar1)) {
    if ((uVar1 < 0x41) || (0x4a < uVar1)) {
      if (uVar1 == 0x4c) {
        uVar4 = 10;
      }
      else if (uVar1 == 0x4d) {
        uVar4 = 0xb;
      }
      else if (uVar1 == 0x4e) {
        uVar4 = 0xc;
      }
      else if (uVar1 == 0x54) {
        uVar4 = 0xd;
      }
      else if (uVar1 == 0x52) {
        uVar4 = 0xe;
      }
      else if (uVar1 == 0x4b) {
        uVar4 = 0xf;
      }
      else if (uVar1 == 0x53) {
        uVar4 = 0x10;
      }
    }
    else {
      uVar4 = uVar1 - 0x41;
    }
  }
  else {
    iVar2 = script_parser_parse_hex((int)param_1,(char *)param_2,(uint32_t)(r6_in),(void *)(r7_in));
    param_1[0x86] = iVar2;
    if (iVar2 == 0) {
      uVar4 = 0x11;
    }
    else {
      uVar3 = read_state_at_offset_16(*param_1,iVar2 - 1);
      param_1[0x20] = uVar3;
      uVar4 = 0x12;
    }
  }
  if ((0x40 < *param_2) && (*param_2 < 0x55)) {
    *param_2 = 0x20;
  }
  script_parser_strip_ws(param_1,(char *)param_2);
  if (0x1a < uVar4) {
    script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(param_1[1])),(uint32_t)(0x90));
  }
  return uVar4;
}

/* @k10d forward_shutter_trigger_args @ 0x104b6cf0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Passes the first, 0x80th, and 0x218th words of a struct to a single callee.
 * summary:
 *   The function dereferences param_1 and forwards three 32-bit fields (offsets 0x0, 0x80,
 *   and 0x218) as arguments to camera_shutter_trigger. It performs no other operations and
 *   returns void. The specific role of the struct and the callee is unknown.
 * @end */
void script_parser_apply_shutter_arg(uint32_t *param_1)

{
  camera_shutter_trigger(*param_1,param_1[0x20],param_1[0x86]);
  return;
}

/* @k10d parse_line_after_header @ 0x104b6d10
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Scans a buffer for a specific 7-byte header, extracts the following line, and
 *   dispatches it if it matches a prefix.
 * summary:
 *   The function iterates through a data buffer (param_1[2]) of length param_1[3] to find a
 *   hardcoded 7-byte sequence (0x23, 0x45, 0x44, 0x46, 0x49, 0x4e, 0x45). Upon finding the
 *   header, it copies the subsequent bytes into a local stack buffer until a carriage
 *   return/line feed pair or the end of the buffer is reached. It then calls
 *   strip_whitespace_and_check_comment with the extracted line. If the first character of
 *   the extracted line matches the first character of param_2, it performs a character-by-
 *   character comparison, replacing characters in the local buffer with spaces until a
 *   mismatch or terminator is found. If a match is confirmed, it calls
 *   parse_numeric_expression with the modified buffer and returns its result. If no match
 *   is found, it calls cmd_error_report with a constant argument and returns 0.
 * @end */
/* WARNING: Instruction at (ram,0x104b6d4c) overlaps instruction at (ram,0x104b6d4a)
    */

uint script_parser_eval_term(uint32_t *param_1,char *param_2,uint32_t param_3,void *param_4)

{
  struct {   /* the stock frame: SP-0x60 .. SP+0x0, every local at its stock offset */
    char acStack_60[80];
    byte abStack_10[8];
    uint8_t _pad_58[8];
  } _frm;
  char cVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint8_t *puVar6;
  uint uVar7;
  
  _frm.abStack_10[3] = 0x46;
  _frm.abStack_10[0] = 0x23;
  _frm.abStack_10[4] = 0x49;
  _frm.abStack_10[1] = 0x44;
  _frm.abStack_10[5] = 0x4e;
  iVar5 = 0;
  _frm.abStack_10[2] = 0x45;
  _frm.abStack_10[6] = 0x45;
  _frm.abStack_10[7] = 0;
  uVar7 = 0;
  if (param_1[3] != 0) {
    iVar4 = 0;
    do {
      if (iVar5 == 0) {
        if (*(byte *)(param_1[2] + uVar7) == _frm.abStack_10[iVar4]) {
          iVar5 = 1;
          iVar4 = iVar4 + 1;
        }
      }
      else if (iVar5 == 1) {
        if (((uint)*(byte *)(param_1[2] + uVar7) == (uint)_frm.abStack_10[iVar4]) ||
           ((uint)*(byte *)(param_1[2] + uVar7) == (uint)(_frm.abStack_10[iVar4] + 0x20))) {
          iVar4 = iVar4 + 1;
        }
        else {
          iVar5 = 0;
          iVar4 = 0;
        }
        if (iVar4 == 7) {
          iVar5 = 2;
        }
      }
      else if (iVar5 == 2) {
        if (uVar7 < (uint)param_1[3]) {
          iVar5 = param_1[2];
          puVar6 = ((uint8_t *)_frm.acStack_60 + 0x58);
          uVar3 = uVar7;
          do {
            uVar3 = uVar3 + 1;
            puVar6[-0x58] = *(uint8_t *)(iVar5 + uVar7);
            iVar5 = param_1[2];
            if ((*(char *)(iVar5 + uVar7) == '\r') && (*(char *)(iVar5 + uVar3) == '\n')) {
              puVar6[(int)(_frm.acStack_60 + -(int)((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x58)) + 0x0))] = 0;
              break;
            }
            uVar7 = uVar7 + 1;
            puVar6 = puVar6 + 1;
          } while (uVar7 < (uint)param_1[3]);
        }
        script_parser_strip_ws(param_1,_frm.acStack_60);
        iVar5 = 0;
        if (*param_2 == _frm.acStack_60[0]) {
          do {
            _frm.acStack_60[iVar5] = ' ';
            iVar4 = iVar5 + 1;
            cVar1 = _frm.acStack_60[iVar5 + 1];
            if (((cVar1 == ' ') || (cVar1 == '\t')) &&
               ((cVar2 = param_2[iVar4], cVar2 == '\0' || ((cVar2 == '\t' || (cVar2 == ' ')))))) {
              uVar7 = script_parser_eval_expr(param_1,0,_frm.acStack_60,param_4);
              return uVar7;
            }
            iVar5 = iVar4;
          } while (param_2[iVar4] == cVar1);
        }
        iVar5 = 0;
        iVar4 = 0;
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < (uint)param_1[3]);
  }
  script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(param_1[1])),(uint32_t)(0x90));
  return 0;
}

/* @k10d evaluate_comparison_expression @ 0x104b6e6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
uint32_t script_parser_eval_cond(uint32_t *param_1,byte *param_2,uint32_t param_3,void *param_4)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  iVar2 = 0;
  bVar1 = *param_2;
  while (bVar1 != 0x25) {
    param_2[iVar2] = 0x20;
    iVar2 = iVar2 + 1;
    bVar1 = param_2[iVar2];
  }
  param_2[iVar2] = 0x20;
  script_parser_strip_ws(param_1,(char *)param_2);
  uVar3 = script_parser_parse_reg_id(param_1,param_2,__frv_reg_unset(6),__frv_reg_unset(7));
  iVar2 = 0;
  bVar1 = *param_2;
  while (bVar1 != 0x29) {
    iVar2 = iVar2 + 1;
    bVar1 = param_2[iVar2];
  }
  param_2[iVar2] = 0;
  bVar1 = *param_2;
  if ((bVar1 == 0x3d) && (param_2[1] == 0x3d)) {
    uVar4 = param_1[uVar3 + 0xe];
    uVar3 = script_parser_eval_expr(param_1,2,(char *)param_2,param_4);
    if (uVar4 != uVar3) {
      return 0;
    }
  }
  else if ((bVar1 == 0x21) && (param_2[1] == 0x3d)) {
    uVar4 = param_1[uVar3 + 0xe];
    uVar3 = script_parser_eval_expr(param_1,2,(char *)param_2,param_4);
    if (uVar4 == uVar3) {
      return 0;
    }
  }
  else if ((bVar1 == 0x3c) && (param_2[1] == 0x3d)) {
    uVar4 = param_1[uVar3 + 0xe];
    uVar3 = script_parser_eval_expr(param_1,2,(char *)param_2,param_4);
    if (uVar3 < uVar4) {
      return 0;
    }
  }
  else if ((bVar1 == 0x3e) && (param_2[1] == 0x3d)) {
    uVar4 = param_1[uVar3 + 0xe];
    uVar3 = script_parser_eval_expr(param_1,2,(char *)param_2,param_4);
    if (uVar4 < uVar3) {
      return 0;
    }
  }
  else if ((bVar1 == 0x3c) && (param_2[1] != 0x3d)) {
    uVar4 = param_1[uVar3 + 0xe];
    uVar3 = script_parser_eval_expr(param_1,1,(char *)param_2,param_4);
    if (uVar3 <= uVar4) {
      return 0;
    }
  }
  else {
    if (bVar1 != 0x3e) {
      return 0;
    }
    if (param_2[1] == 0x3d) {
      return 0;
    }
    uVar4 = param_1[uVar3 + 0xe];
    uVar3 = script_parser_eval_expr(param_1,1,(char *)param_2,param_4);
    if (uVar4 <= uVar3) {
      return 0;
    }
  }
  return 1;
}

/* @k10d poll_until_bit16_clear @ 0x104b6fc0
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Loops calling a write helper and a status reader until bit 16 of the returned status
 *   word is clear.
 * summary:
 *   Repeatedly invokes script_dispatcher(param_1, 0, 1) and then reads a status word via
 *   read_state_at_offset_16(*param_1). The loop continues while bit 16 (uVar1 >> 0x10 & 1)
 *   is set, and returns 1 once that bit clears. The callees are unnamed, so the specific
 *   subsystem (e.g., shutter/mirror) is not confirmed by the code alone.
 * @end */
uint32_t script_parser_wait_busy_bit16(uint32_t *param_1)

{
  uint uVar1;
  
  do {
    script_parser_dispatch_cmd(param_1,0,1);
    uVar1 = read_state_at_offset_16(*param_1,0x2);
  } while ((uVar1 >> 0x10 & 1) != 0);
  return 1;
}

/* @k10d poll_until_bit1_clear @ 0x104b6fea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
uint32_t script_parser_wait_busy_bit1(int *param_1)

{
  uint uVar1;
  
  do {
    script_parser_dispatch_cmd(param_1,0,1);
    uVar1 = read_state_at_offset_16(*param_1,0x2);
  } while ((uVar1 >> 1 & 1) != 0);
  return 1;
}

/* @k10d poll_until_bit_clears @ 0x104b7014
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Polls a status bit in a value returned by read_state_at_offset_16 until it is cleared,
 *   calling script_dispatcher each iteration.
 * summary:
 *   The function loops, calling script_dispatcher(param_1, 0, 1) on each pass. It then
 *   checks if param_2 is 0x10 and param_3 is 5; if so, it calls
 *   read_state_at_offset_16(*param_1), shifts the result right by 11, and masks bit 0. The
 *   loop continues while this bit is set. If the condition on param_2/param_3 is not met,
 *   the loop exits immediately after the first iteration. Returns 1.
 * @end */
uint32_t script_parser_wait_busy_mask(int *param_1,int param_2,int param_3)

{
  uint uVar1;
  
  do {
    script_parser_dispatch_cmd(param_1,0,1);
    uVar1 = 0;
    if ((param_2 == 0x10) && (param_3 == 5)) {
      uVar1 = read_state_at_offset_16(*param_1,0x3);
      uVar1 = uVar1 >> 0xb & 1;
    }
  } while (uVar1 != 0);
  return 1;
}

/* @k10d script_dispatcher @ 0x104b7052
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_script_verb)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Dispatches a script verb by calling a validation helper and branching on the verb code.
 * summary:
 *   Calls invoke_object_callback_and_store_result with the first three arguments to
 *   validate or process the verb. If successful, it retrieves a value from param_1[1] and
 *   calls cmd_error_report with the result of read_field_at_offset_0x86c. If validation
 *   fails, it calls check_kernel_call_success_10459fea with param_1[0xb] and then branches
 *   on param_2, calling handle_case_nine_with_two_calls for code 0 or
 *   parse_bcd_or_call_helpers for code 0x10. Returns the boolean result of the initial
 *   validation call.
 * @end */
/* Script engine verb dispatcher (21 verbs, codes 0-35; grammar closed, no hidden set). */

bool script_parser_dispatch_cmd(int *param_1,uint32_t param_2,uint32_t param_3)

{
  bool bVar2;
  uint32_t uVar1;
  int iVar3;
  
  bVar2 = invoke_object_callback_and_store_result(*param_1,param_2,param_3);
  if (bVar2) {
    iVar3 = param_1[1];
    uVar1 = read_field_at_offset_0x86c(*param_1);
    script_display_helper_report_error((ScriptDisplayHelper *)(uintptr_t)((uint32_t *)(iVar3)),(uint32_t)(uVar1));
  }
  else {
    check_kernel_call_success_10459fea(param_1[0xb]);
    switch(param_2) {
    case 0:
      script_parser_set_shutter_param(param_1,param_3);
      break;
    case 0x10:
      script_parser_handle_cmd_arg(param_1,param_3);
    default:
    }
  }
  return bVar2;
}

/* @k10d handle_case_nine_with_two_calls @ 0x104b70c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   If the second argument equals 9, calls two helper functions with the first argument and
 *   a constant 500.
 * summary:
 *   The function checks if param_2 is 9. If true, it calls poll_until_bit16_clear with
 *   param_1 and then calls check_kernel_call_success_10459fea with the constant 500. The
 *   callees' roles are unknown, so the specific subsystem cannot be determined.
 * @end */
void script_parser_set_shutter_param(uint32_t *param_1,int param_2)

{
  if (param_2 == 9) {
    script_parser_wait_busy_bit16(param_1);
    check_kernel_call_success_10459fea(0x1f4);
  }
  return;
}

/* @k10d parse_bcd_or_call_helpers @ 0x104b70d8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Decodes a 32-bit BCD value into four nibbles and three bytes, or dispatches to two
 *   helper functions based on a mode parameter.
 * summary:
 *   The function branches on param_2. If param_2 is 1, it calls
 *   read_field_at_offset_0x10_104b74a8 to get a pointer, then unpacks the first two 32-bit
 *   words at that location: the first word is split into four 4-bit nibbles (BCD digits)
 *   and the second word is split into three 8-bit bytes. If param_2 is 5, it calls
 *   poll_until_bit_clears with arguments (param_1, 0x10, 5) followed by
 *   poll_until_bit1_clear(param_1). The BCD unpacking suggests parsing of a date/time or
 *   similar structured value from a parsed data structure.
 * @end */
void script_parser_handle_cmd_arg(int *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  
  if (param_2 == 1) {
    puVar2 = (uint *)read_field_at_offset_0x10_104b74a8(*param_1);
    uVar1 = *puVar2;
    uVar3 = puVar2[1];
    *puVar2 = uVar1 & 0xf;
    puVar2[1] = uVar1 >> 4 & 0xf;
    puVar2[2] = uVar1 >> 8 & 0xf;
    puVar2[3] = uVar3 & 0xff;
    puVar2[4] = uVar3 >> 8 & 0xff;
    puVar2[5] = uVar3 >> 0x10 & 0xff;
    puVar2[6] = uVar3 >> 0x18;
  }
  else if (param_2 == 5) {
    script_parser_wait_busy_mask(param_1,0x10,5);
    script_parser_wait_busy_bit1(param_1);
  }
  return;
}

/* @k10d allocate_and_init_0x21c_struct @ 0x104b7148
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
uint32_t * script_parser_new(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x21c), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    *(uint8_t *)(param_1 + 6) = 0;
    param_1[7] = 0;
    *(uint8_t *)(param_1 + 8) = 0;
    *(uint16_t *)((int)param_1 + 0x22) = 0xff;
    *(uint16_t *)(param_1 + 9) = 7;
    param_1[10] = 0;
    param_1[0xb] = 0x32;
    param_1[0xc] = 0x32;
    param_1[0xd] = 0;
    param_1[0x78] = 0;
    *(uint8_t *)(param_1 + 0x79) = 0;
    param_1[0x7a] = 0;
    param_1[0x7b] = 0;
    param_1[0x7c] = 0;
    *(uint8_t *)(param_1 + 0x85) = 0;
    *(uint8_t *)((int)param_1 + 0x215) = 0;
    param_1[0x86] = 0;
    uVar3 = initialize_sram_object_once_104b743a();
    *param_1 = uVar3;
    uVar3 = (uint32_t)(uintptr_t)script_display_helper_get_instance();
    param_1[1] = uVar3;
    iVar2 = 0xc;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)param_1 + iVar1 + 0x38) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x3c) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 8;
    } while (-1 < iVar2);
    iVar2 = 0xf;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)param_1 + iVar1 + 0xa0) = 0xffffffff;
      *(uint32_t *)((int)param_1 + iVar1 + 0xa4) = 0xffffffff;
      *(uint32_t *)((int)param_1 + iVar1 + 0xa8) = 0xffffffff;
      *(uint32_t *)((int)param_1 + iVar1 + 0xac) = 0xffffffff;
      *(uint32_t *)((int)param_1 + iVar1 + 0xb0) = 0xffffffff;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x14;
    } while (-1 < iVar2);
    iVar2 = 1;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)param_1 + iVar1 + 500) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x1f8) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x1fc) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x200) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x10;
    } while (-1 < iVar2);
  }
  return param_1;
}

/* @k10d free_heap_if_flag_set_104b7260 @ 0x104b7260
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
void script_parser_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
