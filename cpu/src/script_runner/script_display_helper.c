#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "exif_gui_font_ops.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"
#include "script_display_helper.h"

/* @k10d get_or_init_ram_block @ 0x104b5254
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a RAM block at 0x800492a0, initializing it once via two helper
 *   calls.
 * summary:
 *   Checks the flag at 0x800492a8; if zero, sets it to 1 and calls allocate_two_word_struct
 *   with the block address and prepend_to_singly_linked_list with 0x80010728. Always
 *   returns the address 0x800492a0. The callees are unnamed, so the specific subsystem role
 *   is not determinable from the pseudocode alone.
 * @end */
ScriptDisplayHelper *script_display_helper_get_instance(void)
{
  if (iRam800492a8 == 0) {
    iRam800492a8 = 1;
    script_display_helper_new((ScriptDisplayHelper *)0x800492a0/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010728/*SDRAM*/);
  }
  return (ScriptDisplayHelper *)0x800492a0/*SDRAM*/;
}

/* @k10d activate_sr_state_machine @ 0x104b5286
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of helper functions to configure an object with two integer
 *   parameters.
 * summary:
 *   Checks that param_2 and param_3 are non-zero. If valid, calls osd_display_driver_configure_output with the
 *   object pointer and both parameters, then calls osd_display_driver_enable_layers with the object and
 *   0x7fff. It then retrieves a value from get_or_init_sram_block_1052b6fc twice and passes
 *   it along with param_3 and param_2 respectively to transfer_sr_calibration_data.
 * @end */
void script_display_helper_init_layers(ScriptDisplayHelper *self, int buf_a, int buf_b)
{
  uint32_t uVar1;

  if ((buf_a != 0) && (buf_b != 0)) {
    osd_display_driver_configure_output(self->osd_driver, buf_a, buf_b);
    osd_display_driver_enable_layers(self->osd_driver, 0x7fff);
    uVar1 = get_or_init_sram_block_1052b6fc();
    transfer_sr_calibration_data((void *)uVar1, buf_b, 1);
    uVar1 = get_or_init_sram_block_1052b6fc();
    transfer_sr_calibration_data((void *)uVar1, buf_a, 1);
  }
  return;
}

/* @k10d turn_on_rear_display @ 0x104b52e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Enables the rear display output by calling osd_display_driver_enable on the given display
 *   object.
 * summary:
 *   Single-line wrapper that invokes the verified osd_display_driver_enable routine with the
 *   first argument. No other side effects or state changes are visible in this function.
 * @end */
void script_display_helper_enable(ScriptDisplayHelper *self)
{
  osd_display_driver_enable(self->osd_driver);
  return;
}

/* @k10d call_single_helper_with_arg @ 0x104b52f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function, passing the first element of the input pointer as its
 *   argument.
 * summary:
 *   This function is a thin wrapper that dereferences the input pointer and passes the
 *   resulting value to osd_display_driver_disable. It performs no other operations or state
 *   changes. The specific role of the callee is unknown, so the wrapper's behavior is
 *   described mechanically.
 * @end */
void script_display_helper_disable(ScriptDisplayHelper *self)
{
  osd_display_driver_disable(self->osd_driver);
  return;
}

/* @k10d call_three_step_helper @ 0x104b5302
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a getter on the object, a no-arg function, and a setter with the two results and
 *   a constant.
 * summary:
 *   The function takes a pointer to an object, calls osd_display_driver_get_layer_b_fb with the
 *   object's first field, calls get_or_init_sram_block_1052b6fc with no arguments, and then
 *   calls transfer_sr_calibration_data passing the result of the second call, the result of
 *   the first call, and the constant 1. The specific roles of the callees are unknown, so
 *   the operation is described mechanically as a three-step sequence of calls.
 * @end */
void script_display_helper_clear_fb(ScriptDisplayHelper *self)
{
  uint32_t uVar1;
  uint32_t uVar2;

  uVar1 = osd_display_driver_get_layer_b_fb(self->osd_driver);
  uVar2 = get_or_init_sram_block_1052b6fc();
  transfer_sr_calibration_data((void *)uVar2, uVar1, 1);
  return;
}

/* @k10d build_and_dispatch_parameter_block @ 0x104b532c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Constructs a 24-byte parameter block with fixed constants and dispatches it via a
 *   helper selected by a flag.
 * summary:
 *   The function initializes a local 24-byte buffer, setting specific 16-bit fields to
 *   constants 0x280 and 0x1e0 and copying parameters into other fields. It calls
 *   osd_display_driver_get_layer_b_fb to retrieve a value for the first field. Depending on the
 *   boolean parameter param_7, it either calls actuator_drive or
 *   osd_display_driver_draw_text_grid, passing the constructed buffer and other arguments.
 *   The specific subsystem is not identifiable from the provided context.
 * @end */
void script_display_helper_draw_text(ScriptDisplayHelper *self, uint32_t row, uint32_t col, byte *text,
                 uint16_t fg, uint16_t bg, char mode)
{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  uint8_t local_30[24];

  puVar3 = (uint32_t *)local_30;
  uVar1 = osd_display_driver_get_layer_b_fb(self->osd_driver);
  if (mode == '\0') {
    uVar2 = (uint32_t)(uintptr_t)self->text_renderer;
    *puVar3 = uVar1;
    *(uint16_t *)((int)puVar3 + 6) = 0x280;
    *(uint16_t *)((int)puVar3 + 10) = 0x1e0;
    *(uint16_t *)((int)puVar3 + 0xe) = fg;
    *(uint16_t *)((int)puVar3 + 0x12) = bg;
    svc_font_draw_string(uVar2, text, (uint16_t)col, (uint16_t)row, *puVar3,
                   *(uint16_t *)((int)puVar3 + 6), *(uint16_t *)((int)puVar3 + 10),
                   *(uint16_t *)((int)puVar3 + 0xe), *(uint16_t *)((int)puVar3 + 0x12));
  }
  else {
    uVar2 = (uint32_t)(uintptr_t)self->osd_driver;
    *puVar3 = uVar1;
    *(uint16_t *)((int)puVar3 + 6) = 0x280;
    *(uint16_t *)((int)puVar3 + 10) = 0x1e0;
    *(uint16_t *)((int)puVar3 + 0xe) = fg;
    *(uint16_t *)((int)puVar3 + 0x12) = bg;
    *(char *)((int)puVar3 + 0x17) = mode;
    osd_display_driver_draw_text_grid(uVar2, text, (uint16_t)col, (uint16_t)row, *puVar3,
                 *(uint16_t *)((int)puVar3 + 6), *(uint16_t *)((int)puVar3 + 10),
                 *(uint16_t *)((int)puVar3 + 0xe), *(uint16_t *)((int)puVar3 + 0x12),
                 *(uint8_t *)((int)puVar3 + 0x17));
  }
  return;
}

/* @k10d write_three_byte_pattern_sequence @ 0x104b53b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Writes a repeating 3-byte pattern to a target buffer in chunks of three, then handles
 *   the remainder.
 * summary:
 *   The function first calls format_string_to_buffer_10545140 to initialize a local buffer
 *   (auStack_58) using a constant pointer and two input pointers. It then calculates the
 *   number of complete 3-element groups in the range defined by param_2 and param_3. For
 *   each group, it sets three local variables to fixed values (7, 0xff, 0) and calls
 *   build_and_dispatch_parameter_block three times with incrementing indices. Finally, it
 *   processes any remaining elements (1 or 2) in a similar loop, calling
 *   build_and_dispatch_parameter_block for each. The specific values 7 and 0xff suggest a
 *   specific data pattern or command sequence, but the exact subsystem is not identifiable
 *   from the provided context.
 * @end */
void script_display_helper_clear_lines(ScriptDisplayHelper *self, uint start_row, void *count, void *param_4)
{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  /* stock frame offsets 0x84..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_84[3];
    uint8_t pad_0_[16];
    int iStack_68;
    uint8_t pad_1_[12];
    uint8_t auStack_58[80];
  } frame_;

  puVar1 = (uint8_t *)frame_.auStack_84;
  puVar1_h = (uint16_t *)frame_.auStack_84;
  format_string_to_buffer_10545140(frame_.auStack_58, (char *)0x105b86e8/*ROM*/, count, param_4);
  if (start_row < (int)count + start_row) {
    frame_.iStack_68 = (((int)count + start_row) - start_row) + -3;
    if (2 < frame_.iStack_68) {
      do {
        puVar1_h[1] = 7;
        puVar1_h[3] = 0xff;
        puVar1[0xb] = 0;
        script_display_helper_draw_text(self, start_row & 0xffff, 0, frame_.auStack_58, puVar1_h[1],
                     puVar1_h[3], puVar1[0xb]);
        puVar1_h[1] = 7;
        puVar1_h[3] = 0xff;
        puVar1[0xb] = 0;
        script_display_helper_draw_text(self, start_row + 1 & 0xffff, 0, frame_.auStack_58, puVar1_h[1],
                     puVar1_h[3], puVar1[0xb]);
        puVar1_h[1] = 7;
        puVar1_h[3] = 0xff;
        puVar1[0xb] = 0;
        script_display_helper_draw_text(self, start_row + 2 & 0xffff, 0, frame_.auStack_58, puVar1_h[1],
                     puVar1_h[3], puVar1[0xb]);
        frame_.iStack_68 = frame_.iStack_68 + -3;
        start_row = start_row + 3;
      } while (-1 < frame_.iStack_68);
    }
    frame_.iStack_68 = frame_.iStack_68 + 2;
    if (-1 < frame_.iStack_68) {
      do {
        puVar1_h[1] = 7;
        puVar1_h[3] = 0xff;
        puVar1[0xb] = 0;
        script_display_helper_draw_text(self, start_row & 0xffff, 0, frame_.auStack_58, puVar1_h[1],
                     puVar1_h[3], puVar1[0xb]);
        frame_.iStack_68 = frame_.iStack_68 + -1;
        start_row = start_row + 1;
      } while (-1 < frame_.iStack_68);
    }
  }
  return;
}

/* @k10d cmd_error_report @ 0x104b54a0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed report_script_error_code)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Selects a message string based on an error code and sends it via a display/logging
 *   helper.
 * summary:
 *   The function switches on param_2 to select one of several static string pointers
 *   (DAT_105b8704 through DAT_105b8780). It calls build_and_dispatch_parameter_block twice
 *   with the selected string and a fixed set of parameters (7, 0xff, 0), then calls
 *   check_kernel_call_success_10459fea with a timeout value of 1000. The prior notes
 *   suggest these are script engine error codes, but the code itself only shows string
 *   selection and transmission.
 * @end */
void script_display_helper_report_error(ScriptDisplayHelper *self, uint32_t err_code)
{
  void *puVar1;
  uint8_t *puVar2;
  uint16_t *puVar2_h;
  uint32_t auStackY_14[3];   /* grown: written through an alias up to +12 */

  puVar2 = (uint8_t *)auStackY_14;
  puVar2_h = (uint16_t *)auStackY_14;
  switch(err_code) {
  case 0x80:
    puVar1 = &DAT_105b8704/*ROM*/;
    break;
  case 0x81:
    puVar1 = &DAT_105b8714/*ROM*/;
    break;
  case 0x82:
    puVar1 = &DAT_105b8728/*ROM*/;
    break;
  case 0x83:
    puVar1 = &DAT_105b873c/*ROM*/;
    break;
  default:
    puVar1 = &DAT_105b8770/*ROM*/;
    break;
  case 0x90:
    puVar1 = &DAT_105b8750/*ROM*/;
    break;
  case 0x91:
    puVar1 = &DAT_105b8760/*ROM*/;
  }
  script_display_helper_draw_text(self, 0, 0, puVar1, 7, 0xff, '\0');
  puVar2_h[1] = 7;
  puVar2_h[3] = 0xff;
  puVar2[0xb] = 0;
  script_display_helper_draw_text(self, 1, 0, &DAT_105b8780/*ROM*/, puVar2_h[1], puVar2_h[3],
               puVar2[0xb]);
  check_kernel_call_success_10459fea(0x3e8);
  return;
}

/* @k10d allocate_two_word_struct @ 0x104b554e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Allocates an 8-byte struct and initializes its two fields from two unknown global
 *   sources.
 * summary:
 *   The function either uses the provided pointer or heap_allocates 8 bytes. It sets the
 *   first field to 0, then overwrites it with the value at offset 4 of the pointer returned
 *   by osd_blitter_get_sensor. The second field is set to the return value of
 *   get_or_init_sram_block_105343c4. The roles of the two callee functions are unknown, so
 *   the specific data being captured is indeterminate.
 * @end */
ScriptDisplayHelper *script_display_helper_new(ScriptDisplayHelper *self)
{
  int iVar1;
  uint32_t uVar2;

  if ((self != (ScriptDisplayHelper *)0x0) ||
     (self = (ScriptDisplayHelper *)heap_alloc((void *)8), self != (ScriptDisplayHelper *)0x0)) {
    self->osd_driver = (OsdDisplayDriver *)0x0;
    iVar1 = osd_blitter_get_sensor();
    self->osd_driver = *(OsdDisplayDriver **)(iVar1 + 4);
    uVar2 = svc_font_blitter_get_instance();
    self->text_renderer = (void *)(uintptr_t)uVar2;
  }
  return self;
}

/* @k10d free_heap_if_flag_set_104b558e @ 0x104b558e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_display_helper_delete(ScriptDisplayHelper *self, uint param_2)
{
  if ((self != (ScriptDisplayHelper *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
