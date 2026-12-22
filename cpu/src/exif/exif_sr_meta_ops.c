/*
 * ExifSrMetaOps (39 EXIF/SR metadata & test-mode helpers from 289_)
 * Consolidated from 289_test_mode_ui (39 functions).
 * VA range: 0x1052d6d8..0x1052e9bc.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_sr_meta_ops.h"
#include "mode_state_ctrl_107.h"
#include "settings_mgr_288.h"
#include "exif_tag_entry.h"
#include "nv_settings_block_base.h"

/* @k10d write_struct_fields_to_target_1052d6d8 @ 0x1052d6d8
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Writes multiple byte fields from a struct to a target address via a helper, with
 *   conditional and switch-based logic.
 * summary:
 *   The function reads several byte fields from a structure pointed to by param_1 and
 *   writes them to a target address derived from param_1 + 500 + 0x164 using field_setter.
 *   It conditionally calls send_thirty_three_bytes_1052dd40 or
 *   send_thirty_three_bytes_1052d880 based on a comparison of two struct fields. It also
 *   performs a switch on a specific field to determine additional register values to write.
 *   The pattern of writing specific offsets (0x50-0x53, 0xd, 0x84, etc.) suggests
 *   configuring a device or controller, but the specific subsystem is not identifiable from
 *   the code alone.
 * @end */

void write_struct_fields_to_target_1052d6d8(int param_1)

{
  char cVar1;
  int iVar2;
  uint8_t uVar3;
  int iVar4;
  
  field_setter(*(int *)(param_1 + 500) + 0x164,0x50,*(uint8_t *)(param_1 + 0x204));
  field_setter(*(int *)(param_1 + 500) + 0x164,0x51,0);
  field_setter(*(int *)(param_1 + 500) + 0x164,0x52,*(uint8_t *)(param_1 + 0x205));
  field_setter(*(int *)(param_1 + 500) + 0x164,0x53,*(uint8_t *)(param_1 + 0x206));
  cVar1 = *(char *)(param_1 + 0x207);
  if (cVar1 == *(char *)(param_1 + 0x22d)) {
    send_thirty_three_bytes_1052dd40(param_1,*(int *)(param_1 + 500) + 0x164);
  }
  else {
    send_thirty_three_bytes_1052d880(param_1,*(int *)(param_1 + 500) + 0x164);
  }
  if (cVar1 == '\x0f') {
    cVar1 = '\f';
  }
  field_setter(*(int *)(param_1 + 500) + 0x164,0xd,cVar1);
  switch(cVar1) {
  default:
    goto LAB_1052d7bc;
  case '\x04':
    iVar2 = 0xe;
    uVar3 = 4;
    break;
  case '\x05':
    iVar2 = 0xe;
    uVar3 = 5;
    break;
  case '\x06':
    iVar2 = 0xe;
    uVar3 = 6;
    break;
  case '\f':
    iVar2 = 0x10;
    uVar3 = 0xc;
    break;
  case '\r':
    iVar2 = 0x10;
    uVar3 = 0xd;
    break;
  case '\x0e':
    iVar2 = 0x10;
    uVar3 = 0xe;
  }
  field_setter(*(int *)(param_1 + 500) + 0x164,iVar2,uVar3);
LAB_1052d7bc:
  field_setter(*(int *)(param_1 + 500) + 0x164,0x84,*(uint8_t *)(param_1 + 0x208));
  iVar4 = *(int *)(param_1 + 500) + 0x164;
  cVar1 = settings_getter(iVar4,0x50);
  iVar2 = 0x59;
  if (cVar1 != '\0') {
    iVar2 = 0x56;
  }
  field_setter(iVar4,iVar2,*(uint8_t *)(param_1 + 0x209));
  iVar4 = *(int *)(param_1 + 500) + 0x164;
  cVar1 = settings_getter(iVar4,0x50);
  iVar2 = 0x58;
  if (cVar1 != '\0') {
    iVar2 = 0x55;
  }
  field_setter(iVar4,iVar2,*(uint8_t *)(param_1 + 0x20a));
  iVar4 = *(int *)(param_1 + 500) + 0x164;
  cVar1 = settings_getter(iVar4,0x50);
  iVar2 = 0x5a;
  if (cVar1 != '\0') {
    iVar2 = 0x57;
  }
  field_setter(iVar4,iVar2,*(uint8_t *)(param_1 + 0x20b));
  return;
}

/* @k10d invoke_virtual_slot_3_with_arg_16 @ 0x1052d860
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_3_with_arg_16(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 500);
  uVar1 = (((vtbl_entry*)(iVar2))[3].fn)
                    ((int)*(int **)(param_1 + 500) + (int)((vtbl_entry*)(iVar2))[3].adj,0x10);
  return uVar1;
}

/* @k10d send_thirty_three_bytes_1052d880 @ 0x1052d880
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Sends 33 consecutive bytes from a struct to a destination via a helper function.
 * summary:
 *   The function iterates through 33 specific byte offsets (0x20c-0x22c) within the object
 *   pointed to by param_1. For each byte, it calls field_setter with param_2 as the first
 *   argument, a sequential index (starting at 0x11) as the second argument, and the byte
 *   value as the third argument. The indices are not strictly sequential in the call order
 *   (e.g., 0x2a is followed by 0x2c, skipping 0x2b which appears later), suggesting a
 *   specific field mapping or reordering.
 * @end */

__attribute__((noinline, noipa)) void send_thirty_three_bytes_1052d880(int param_1,int param_2)

{
  field_setter(param_2,0x11,*(uint8_t *)(param_1 + 0x20c));
  field_setter(param_2,0x12,*(uint8_t *)(param_1 + 0x20d));
  field_setter(param_2,0x13,*(uint8_t *)(param_1 + 0x20e));
  field_setter(param_2,0x14,*(uint8_t *)(param_1 + 0x20f));
  field_setter(param_2,0x15,*(uint8_t *)(param_1 + 0x210));
  field_setter(param_2,0x16,*(uint8_t *)(param_1 + 0x211));
  field_setter(param_2,0x17,*(uint8_t *)(param_1 + 0x212));
  field_setter(param_2,0x18,*(uint8_t *)(param_1 + 0x213));
  field_setter(param_2,0x19,*(uint8_t *)(param_1 + 0x214));
  field_setter(param_2,0x1a,*(uint8_t *)(param_1 + 0x215));
  field_setter(param_2,0x1b,*(uint8_t *)(param_1 + 0x216));
  field_setter(param_2,0x1c,*(uint8_t *)(param_1 + 0x217));
  field_setter(param_2,0x1d,*(uint8_t *)(param_1 + 0x218));
  field_setter(param_2,0x1e,*(uint8_t *)(param_1 + 0x219));
  field_setter(param_2,0x1f,*(uint8_t *)(param_1 + 0x21a));
  field_setter(param_2,0x20,*(uint8_t *)(param_1 + 0x21b));
  field_setter(param_2,0x21,*(uint8_t *)(param_1 + 0x21c));
  field_setter(param_2,0x22,*(uint8_t *)(param_1 + 0x21d));
  field_setter(param_2,0x23,*(uint8_t *)(param_1 + 0x21e));
  field_setter(param_2,0x24,*(uint8_t *)(param_1 + 0x21f));
  field_setter(param_2,0x25,*(uint8_t *)(param_1 + 0x220));
  field_setter(param_2,0x26,*(uint8_t *)(param_1 + 0x221));
  field_setter(param_2,0x27,*(uint8_t *)(param_1 + 0x222));
  field_setter(param_2,0x28,*(uint8_t *)(param_1 + 0x223));
  field_setter(param_2,0x29,*(uint8_t *)(param_1 + 0x224));
  field_setter(param_2,0x2a,*(uint8_t *)(param_1 + 0x225));
  field_setter(param_2,0x2c,*(uint8_t *)(param_1 + 0x226));
  field_setter(param_2,0x2d,*(uint8_t *)(param_1 + 0x227));
  field_setter(param_2,0x2f,*(uint8_t *)(param_1 + 0x228));
  field_setter(param_2,0x30,*(uint8_t *)(param_1 + 0x229));
  field_setter(param_2,0x2b,*(uint8_t *)(param_1 + 0x22a));
  field_setter(param_2,0x2e,*(uint8_t *)(param_1 + 0x22b));
  field_setter(param_2,0x31,*(uint8_t *)(param_1 + 0x22c));
  return;
}

/* @k10d copy_flag_bytes_to_struct @ 0x1052dae0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

void copy_flag_bytes_to_struct(int param_1,int param_2)

{
  uint8_t uVar1;
  
  uVar1 = settings_getter(param_2,0x11);
  *(uint8_t *)(param_1 + 0x20c) = uVar1;
  uVar1 = settings_getter(param_2,0x12);
  *(uint8_t *)(param_1 + 0x20d) = uVar1;
  uVar1 = settings_getter(param_2,0x13);
  *(uint8_t *)(param_1 + 0x20e) = uVar1;
  uVar1 = settings_getter(param_2,0x14);
  *(uint8_t *)(param_1 + 0x20f) = uVar1;
  uVar1 = settings_getter(param_2,0x15);
  *(uint8_t *)(param_1 + 0x210) = uVar1;
  uVar1 = settings_getter(param_2,0x16);
  *(uint8_t *)(param_1 + 0x211) = uVar1;
  uVar1 = settings_getter(param_2,0x17);
  *(uint8_t *)(param_1 + 0x212) = uVar1;
  uVar1 = settings_getter(param_2,0x18);
  *(uint8_t *)(param_1 + 0x213) = uVar1;
  uVar1 = settings_getter(param_2,0x19);
  *(uint8_t *)(param_1 + 0x214) = uVar1;
  uVar1 = settings_getter(param_2,0x1a);
  *(uint8_t *)(param_1 + 0x215) = uVar1;
  uVar1 = settings_getter(param_2,0x1b);
  *(uint8_t *)(param_1 + 0x216) = uVar1;
  uVar1 = settings_getter(param_2,0x1c);
  *(uint8_t *)(param_1 + 0x217) = uVar1;
  uVar1 = settings_getter(param_2,0x1d);
  *(uint8_t *)(param_1 + 0x218) = uVar1;
  uVar1 = settings_getter(param_2,0x1e);
  *(uint8_t *)(param_1 + 0x219) = uVar1;
  uVar1 = settings_getter(param_2,0x1f);
  *(uint8_t *)(param_1 + 0x21a) = uVar1;
  uVar1 = settings_getter(param_2,0x20);
  *(uint8_t *)(param_1 + 0x21b) = uVar1;
  uVar1 = settings_getter(param_2,0x21);
  *(uint8_t *)(param_1 + 0x21c) = uVar1;
  uVar1 = settings_getter(param_2,0x22);
  *(uint8_t *)(param_1 + 0x21d) = uVar1;
  uVar1 = settings_getter(param_2,0x23);
  *(uint8_t *)(param_1 + 0x21e) = uVar1;
  uVar1 = settings_getter(param_2,0x24);
  *(uint8_t *)(param_1 + 0x21f) = uVar1;
  uVar1 = settings_getter(param_2,0x25);
  *(uint8_t *)(param_1 + 0x220) = uVar1;
  uVar1 = settings_getter(param_2,0x26);
  *(uint8_t *)(param_1 + 0x221) = uVar1;
  uVar1 = settings_getter(param_2,0x27);
  *(uint8_t *)(param_1 + 0x222) = uVar1;
  uVar1 = settings_getter(param_2,0x28);
  *(uint8_t *)(param_1 + 0x223) = uVar1;
  uVar1 = settings_getter(param_2,0x29);
  *(uint8_t *)(param_1 + 0x224) = uVar1;
  uVar1 = settings_getter(param_2,0x2a);
  *(uint8_t *)(param_1 + 0x225) = uVar1;
  uVar1 = settings_getter(param_2,0x2c);
  *(uint8_t *)(param_1 + 0x226) = uVar1;
  uVar1 = settings_getter(param_2,0x2d);
  *(uint8_t *)(param_1 + 0x227) = uVar1;
  uVar1 = settings_getter(param_2,0x2f);
  *(uint8_t *)(param_1 + 0x228) = uVar1;
  uVar1 = settings_getter(param_2,0x30);
  *(uint8_t *)(param_1 + 0x229) = uVar1;
  uVar1 = settings_getter(param_2,0x2b);
  *(uint8_t *)(param_1 + 0x22a) = uVar1;
  uVar1 = settings_getter(param_2,0x2e);
  *(uint8_t *)(param_1 + 0x22b) = uVar1;
  uVar1 = settings_getter(param_2,0x31);
  *(uint8_t *)(param_1 + 0x22c) = uVar1;
  return;
}

/* @k10d send_thirty_three_bytes_1052dd40 @ 0x1052dd40
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Sends 33 consecutive bytes from a source buffer to a destination via a helper function.
 * summary:
 *   The function iterates through 33 specific byte offsets in the memory block pointed to
 *   by param_1 (starting at 0x22e) and calls field_setter for each. The second argument to
 *   the helper is an incrementing index (0x11 to 0x31), while the third argument is the
 *   byte value read from param_1. The order of indices is slightly non-sequential near the
 *   end (e.g., 0x2a, 0x2c, 0x2d, 0x2f, 0x30, 0x2b, 0x2e, 0x31), suggesting a specific data
 *   layout or transmission order.
 * @end */

__attribute__((noinline, noipa)) void send_thirty_three_bytes_1052dd40(int param_1,int param_2)

{
  field_setter(param_2,0x11,*(uint8_t *)(param_1 + 0x22e));
  field_setter(param_2,0x12,*(uint8_t *)(param_1 + 0x22f));
  field_setter(param_2,0x13,*(uint8_t *)(param_1 + 0x230));
  field_setter(param_2,0x14,*(uint8_t *)(param_1 + 0x231));
  field_setter(param_2,0x15,*(uint8_t *)(param_1 + 0x232));
  field_setter(param_2,0x16,*(uint8_t *)(param_1 + 0x233));
  field_setter(param_2,0x17,*(uint8_t *)(param_1 + 0x234));
  field_setter(param_2,0x18,*(uint8_t *)(param_1 + 0x235));
  field_setter(param_2,0x19,*(uint8_t *)(param_1 + 0x236));
  field_setter(param_2,0x1a,*(uint8_t *)(param_1 + 0x237));
  field_setter(param_2,0x1b,*(uint8_t *)(param_1 + 0x238));
  field_setter(param_2,0x1c,*(uint8_t *)(param_1 + 0x239));
  field_setter(param_2,0x1d,*(uint8_t *)(param_1 + 0x23a));
  field_setter(param_2,0x1e,*(uint8_t *)(param_1 + 0x23b));
  field_setter(param_2,0x1f,*(uint8_t *)(param_1 + 0x23c));
  field_setter(param_2,0x20,*(uint8_t *)(param_1 + 0x23d));
  field_setter(param_2,0x21,*(uint8_t *)(param_1 + 0x23e));
  field_setter(param_2,0x22,*(uint8_t *)(param_1 + 0x23f));
  field_setter(param_2,0x23,*(uint8_t *)(param_1 + 0x240));
  field_setter(param_2,0x24,*(uint8_t *)(param_1 + 0x241));
  field_setter(param_2,0x25,*(uint8_t *)(param_1 + 0x242));
  field_setter(param_2,0x26,*(uint8_t *)(param_1 + 0x243));
  field_setter(param_2,0x27,*(uint8_t *)(param_1 + 0x244));
  field_setter(param_2,0x28,*(uint8_t *)(param_1 + 0x245));
  field_setter(param_2,0x29,*(uint8_t *)(param_1 + 0x246));
  field_setter(param_2,0x2a,*(uint8_t *)(param_1 + 0x247));
  field_setter(param_2,0x2c,*(uint8_t *)(param_1 + 0x248));
  field_setter(param_2,0x2d,*(uint8_t *)(param_1 + 0x249));
  field_setter(param_2,0x2f,*(uint8_t *)(param_1 + 0x24a));
  field_setter(param_2,0x30,*(uint8_t *)(param_1 + 0x24b));
  field_setter(param_2,0x2b,*(uint8_t *)(param_1 + 0x24c));
  field_setter(param_2,0x2e,*(uint8_t *)(param_1 + 0x24d));
  field_setter(param_2,0x31,*(uint8_t *)(param_1 + 0x24e));
  return;
}

/* @k10d copy_byte_flags_to_struct @ 0x1052dfa0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Copies 33 byte values from a source buffer into a destination struct at offsets
 *   0x22e-0x24e.
 * summary:
 *   The function calls settings_getter 33 times with indices 0x11 through 0x31 (skipping
 *   0x2b and 0x2e in the sequence order) to retrieve bytes from param_2. Each returned byte
 *   is stored sequentially into param_1 starting at offset 0x22e. The caller is
 *   call_helper_with_offset_arg_1052d62e. The specific role of the data is not determinable
 *   from the pseudocode alone.
 * @end */

void copy_byte_flags_to_struct(int param_1,int param_2)

{
  uint8_t uVar1;
  
  uVar1 = settings_getter(param_2,0x11);
  *(uint8_t *)(param_1 + 0x22e) = uVar1;
  uVar1 = settings_getter(param_2,0x12);
  *(uint8_t *)(param_1 + 0x22f) = uVar1;
  uVar1 = settings_getter(param_2,0x13);
  *(uint8_t *)(param_1 + 0x230) = uVar1;
  uVar1 = settings_getter(param_2,0x14);
  *(uint8_t *)(param_1 + 0x231) = uVar1;
  uVar1 = settings_getter(param_2,0x15);
  *(uint8_t *)(param_1 + 0x232) = uVar1;
  uVar1 = settings_getter(param_2,0x16);
  *(uint8_t *)(param_1 + 0x233) = uVar1;
  uVar1 = settings_getter(param_2,0x17);
  *(uint8_t *)(param_1 + 0x234) = uVar1;
  uVar1 = settings_getter(param_2,0x18);
  *(uint8_t *)(param_1 + 0x235) = uVar1;
  uVar1 = settings_getter(param_2,0x19);
  *(uint8_t *)(param_1 + 0x236) = uVar1;
  uVar1 = settings_getter(param_2,0x1a);
  *(uint8_t *)(param_1 + 0x237) = uVar1;
  uVar1 = settings_getter(param_2,0x1b);
  *(uint8_t *)(param_1 + 0x238) = uVar1;
  uVar1 = settings_getter(param_2,0x1c);
  *(uint8_t *)(param_1 + 0x239) = uVar1;
  uVar1 = settings_getter(param_2,0x1d);
  *(uint8_t *)(param_1 + 0x23a) = uVar1;
  uVar1 = settings_getter(param_2,0x1e);
  *(uint8_t *)(param_1 + 0x23b) = uVar1;
  uVar1 = settings_getter(param_2,0x1f);
  *(uint8_t *)(param_1 + 0x23c) = uVar1;
  uVar1 = settings_getter(param_2,0x20);
  *(uint8_t *)(param_1 + 0x23d) = uVar1;
  uVar1 = settings_getter(param_2,0x21);
  *(uint8_t *)(param_1 + 0x23e) = uVar1;
  uVar1 = settings_getter(param_2,0x22);
  *(uint8_t *)(param_1 + 0x23f) = uVar1;
  uVar1 = settings_getter(param_2,0x23);
  *(uint8_t *)(param_1 + 0x240) = uVar1;
  uVar1 = settings_getter(param_2,0x24);
  *(uint8_t *)(param_1 + 0x241) = uVar1;
  uVar1 = settings_getter(param_2,0x25);
  *(uint8_t *)(param_1 + 0x242) = uVar1;
  uVar1 = settings_getter(param_2,0x26);
  *(uint8_t *)(param_1 + 0x243) = uVar1;
  uVar1 = settings_getter(param_2,0x27);
  *(uint8_t *)(param_1 + 0x244) = uVar1;
  uVar1 = settings_getter(param_2,0x28);
  *(uint8_t *)(param_1 + 0x245) = uVar1;
  uVar1 = settings_getter(param_2,0x29);
  *(uint8_t *)(param_1 + 0x246) = uVar1;
  uVar1 = settings_getter(param_2,0x2a);
  *(uint8_t *)(param_1 + 0x247) = uVar1;
  uVar1 = settings_getter(param_2,0x2c);
  *(uint8_t *)(param_1 + 0x248) = uVar1;
  uVar1 = settings_getter(param_2,0x2d);
  *(uint8_t *)(param_1 + 0x249) = uVar1;
  uVar1 = settings_getter(param_2,0x2f);
  *(uint8_t *)(param_1 + 0x24a) = uVar1;
  uVar1 = settings_getter(param_2,0x30);
  *(uint8_t *)(param_1 + 0x24b) = uVar1;
  uVar1 = settings_getter(param_2,0x2b);
  *(uint8_t *)(param_1 + 0x24c) = uVar1;
  uVar1 = settings_getter(param_2,0x2e);
  *(uint8_t *)(param_1 + 0x24d) = uVar1;
  uVar1 = settings_getter(param_2,0x31);
  *(uint8_t *)(param_1 + 0x24e) = uVar1;
  return;
}

/* @k10d cls_105fa760_new @ 0x1052e200
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105fa760; returns param_1)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa760 (vtable 0x105fa760, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105fa760; returns param_1
 * @end */

cls_105fa760 * cls_105fa760_new(cls_105fa760 *param_1)

{
  cls_105fa760 *pcVar1;
  
  if ((param_1 != (cls_105fa760 *)0x0) ||
     (param_1 = (cls_105fa760 *)heap_alloc((void *)4), param_1 != (cls_105fa760 *)0x0)) {
    pcVar1 = param_1;
    if ((param_1 != (cls_105fa760 *)0x0) ||
       (pcVar1 = (cls_105fa760 *)heap_alloc((void *)4), pcVar1 != (cls_105fa760 *)0x0)) {
      pcVar1->field_0x0 = 0x105d9168/*ROM*/;
    }
    param_1->field_0x0 = 0x105fa760/*ROM*/;
  }
  return param_1;
}

/* @k10d cls_105fa760_delete @ 0x1052e246
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105fa760: resets the vtable and frees the object when
 *   the heap flag bit0 is set.
 * summary:
 *   Sets the first word (vtable pointer) of the object to 0x105d9168, then calls heap_free
 *   on the object if param_2 bit0 is set. This matches the C++ deleting-destructor idiom
 *   (store vtable, free if heap-allocated). It is virtual slot 1 of cls_105fa760, a 4-byte
 *   object.
 * @end */

void cls_105fa760_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d9168/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d scale_sensor_readings_by_gain @ 0x1052e266
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Scales four 16-bit input values by per-channel gain factors and stores the results as
 *   16-bit outputs.
 * summary:
 *   The function retrieves a pointer to four 16-bit divisor/gain values from an object
 *   returned by get_or_init_sram_buffer_1052c5b8 (at offset 0x38). It reads four 16-bit
 *   values from param_2 (offsets 0x18, 0x1a, 0x1c, 0x1e), multiplies each by a
 *   corresponding coefficient from a lookup table (indexed by a value at param_2+0x74),
 *   divides by the respective gain value, and shifts right by 5 bits. The results are
 *   written to param_3 at offsets 8, 10, 12, and 14. Offset 0x10 in param_3 is set to
 *   0xffff. The arithmetic pattern (multiply, divide, shift) is consistent with normalizing
 *   sensor or metering channel data.
 * @end */

void scale_sensor_readings_by_gain(cls_105fa760 *param_1,void *param_2,void *param_3)

{
  ushort uVar1;
  ushort *puVar2;
  int iVar3;
  
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  puVar2 = *(ushort **)(iVar3 + 0x38);
  iVar3 = *(int *)((int)param_2 + 0x74) * 2;
  uVar1 = *(ushort *)(DAT_105fa1e8/*ROM*/ + iVar3);
  *(short *)((int)param_3 + 8) =
       (short)((uint)((int)((uint)*(ushort *)(DAT_105fa136/*ROM*/ + iVar3) *
                           (uint)*(ushort *)((int)param_2 + 0x18)) / (int)(uint)*puVar2) >> 5);
  *(short *)((int)param_3 + 10) =
       (short)(((uint)*(ushort *)((int)param_2 + 0x1a) << 0xd) / (uint)puVar2[1] >> 5);
  *(short *)((int)param_3 + 0xc) =
       (short)(((uint)*(ushort *)((int)param_2 + 0x1c) << 0xd) / (uint)puVar2[2] >> 5);
  *(short *)((int)param_3 + 0xe) =
       (short)((uint)((int)((uint)uVar1 * (uint)*(ushort *)((int)param_2 + 0x1e)) /
                     (int)(uint)puVar2[3]) >> 5);
  *(uint16_t *)((int)param_3 + 0x10) = 0xffff;
  return;
}

/* @k10d alloc_if_null @ 0x1052e410
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

void alloc_if_null(void *param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flagged_1052e424 @ 0x1052e424
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_if_flagged_1052e424(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d FUN_1052e43c @ 0x1052e43c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 289_test_mode_ui (address-natural: after free_heap_if_flagged_1052e424 0x1052e424)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1052e43c(uint32_t param_1,uint32_t param_2,int param_3,uint32_t param_4,int param_5,
                 int param_6)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(param_3 * 2 + 0x105fa04a/*ROM*/);
  uVar2 = *(ushort *)(param_5 * 2 + 0x105fa086/*ROM*/);
  *(short *)(param_6 + 8) =
       (short)(((uint)*(ushort *)(param_3 * 2 + 0x105fa02c/*ROM*/) *
                (uint)*(ushort *)(param_5 * 2 + 0x105fa068/*ROM*/) >> 0xd & 0xffff) *
               (uint)*(ushort *)(param_6 + 8) >> 0xd);
  *(short *)(param_6 + 0xe) =
       (short)(((uint)uVar1 * (uint)uVar2 >> 0xd & 0xffff) * (uint)*(ushort *)(param_6 + 0xe) >> 0xd
              );
  return;
}

/* @k10d construct_cls_105fa778_object @ 0x1052e494
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a cls_105fa778 object, setting its vtable and storing a
 *   parameter in two fields.
 * summary:
 *   If param_1 is null, it calls get_pool2_block to allocate 0x18 bytes. It then calls the
 *   base class constructor construct_object_with_vtable (cls_105b6a30) with the provided
 *   parameters. It sets the vtable pointer at offset 0x10 to 0x105fa778 and stores param_4
 *   at offsets 4 and 0x14. Returns the object pointer.
 * @end */

int construct_cls_105fa778_object(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint8_t *puVar1;
  uint32_t *puVar2;
  uint8_t auStack_1c [4];
  
  puVar1 = auStack_1c;
  puVar2 = (uint32_t *)auStack_1c;
  if ((param_1 != 0) ||
     (param_1 = exif_tag_entry_pool_alloc((void *)0x18), puVar2 = (uint32_t *)puVar1,
     (uint16_t *)param_1 != (uint16_t *)0x0)) {
    *puVar2 = 0;
    exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)param_1),((uint16_t)param_2),((uint16_t)param_3),0,*puVar2);
    *(uint32_t *)(param_1 + 0x10) = 0x105fa778/*ROM*/;
    *(uint32_t *)(param_1 + 0x14) = param_4;
    *(uint32_t *)(param_1 + 4) = param_4;
  }
  return (int)(uint16_t *)param_1;
}

/* @k10d init_class_with_vtable_and_flag @ 0x1052e4ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting its vtable pointer and conditionally calling a helper
 *   based on a flag.
 * summary:
 *   The function checks if param_1 is non-null. If so, it writes the vtable address
 *   0x105fa778 to offset 0x10 of the object. It then calls release_object_and_free_payload
 *   (the base class constructor/destructor) with a zero argument. If the least significant
 *   bit of param_2 is set, it calls release_mempool_block_104a8e60 on the object.
 * @end */

void init_class_with_vtable_and_flag(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)((int)param_1 + 0x10) = 0x105fa778/*ROM*/;
    exif_tag_entry_delete((ExifTagEntry *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      exif_tag_entry_pool_free(param_1);
    }
  }
  return;
}

/* @k10d copy_field_and_invoke_virtuals @ 0x1052e522
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Invokes four virtual methods on two sub-objects and copies a 4-byte field from offset
 *   0x14 to offset 4 of param_1.
 * summary:
 *   The function performs two virtual calls via the vtable slot at offset 0x1c of the
 *   object pointed to by param_2, passing param_1 and param_1+2 as arguments. It then
 *   performs two more virtual calls via the vtable slot at offset 0x24, passing
 *   param_1+0x14 and param_1+8. Finally, it copies the 4-byte value at param_1+0x14 to
 *   param_1+4 and returns 1. No specific camera subsystem is identifiable from the
 *   mechanical operations.
 * @end */

uint32_t copy_field_and_invoke_virtuals(int param_1,int *param_2,int param_3)

{
  (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1,1,param_3);
  (((vtbl_entry*)(*param_2))[3].fn)
            ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1 + 2,1,param_3 + 2);
  (((vtbl_entry*)(*param_2))[4].fn)
            ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 0x14,1,param_3 + 4);
  (((vtbl_entry*)(*param_2))[4].fn)
            ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 8,1,param_3 + 8);
  *(uint32_t *)(param_1 + 4) = *(uint32_t *)(param_1 + 0x14);
  return 1;
}

/* @k10d invoke_four_virtual_methods @ 0x1052e5a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Invokes four virtual methods on two objects via vtable slots, passing offset-adjusted
 *   parameters.
 * summary:
 *   The function performs four virtual calls using the Cfront idiom. It calls slot 3
 *   (offset 0x1c) of the object in param_2 twice with parameters (param_1, 1, param_3) and
 *   (param_1+2, 1, param_3+2). It then calls slot 4 (offset 0x24) of the same object twice
 *   with parameters (param_1+0x14, 1, param_3+4) and (param_1+8, 1, param_3+8). It returns
 *   1 unconditionally. No specific camera subsystem is identifiable from the code alone.
 * @end */

uint32_t invoke_four_virtual_methods(int param_1,int *param_2,int param_3)

{
  (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1,1,param_3);
  (((vtbl_entry*)(*param_2))[3].fn)
            ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,param_1 + 2,1,param_3 + 2);
  (((vtbl_entry*)(*param_2))[4].fn)
            ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 0x14,1,param_3 + 4);
  (((vtbl_entry*)(*param_2))[4].fn)
            ((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,param_1 + 8,1,param_3 + 8);
  return 1;
}

/* @k10d cls_105fa798_new @ 0x1052e61e
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105fa798; returns param_1)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa798 (vtable 0x105fa798, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105fa798; returns param_1
 * @end */

void cls_105fa798_new(cls_105fa798 *param_1)

{
  if ((param_1 != (cls_105fa798 *)0x0) ||
     (param_1 = (cls_105fa798 *)heap_alloc((void *)4), param_1 != (cls_105fa798 *)0x0)) {
    param_1->field_0x0 = 0x105fa798/*ROM*/;
  }
  return;
}

/* @k10d cls_105fa798_delete @ 0x1052e63e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105fa798: resets vtable and frees the object when the
 *   heap flag is set.
 * summary:
 *   Sets the object's vtable pointer to 0x105fa798 (its own class vtable) to mark it as
 *   deleted. If the low bit of param_2 is set, calls heap_free on the object. This is
 *   virtual slot 1 of cls_105fa798, a 4-byte object, and is called by cls_105b6aa0_delete
 *   as part of destroying a member or base subobject.
 * @end */

void cls_105fa798_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105fa798/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d check_magic_value_1052e65e @ 0x1052e65e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool check_magic_value_1052e65e(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_fill_pattern_to_word_1052e670 @ 0x1052e670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void write_fill_pattern_to_word_1052e670(uint32_t *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *param_1 = uVar1;
  return;
}

/* @k10d check_magic_value_1052e684 @ 0x1052e684
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool check_magic_value_1052e684(int *param_1)

{
  return *param_1 == -0x5aa5a55b;
}

/* @k10d write_byte_at_offset_1052e70a @ 0x1052e70a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void write_byte_at_offset_1052e70a(int param_1,int param_2,uint8_t param_3)

{
  *(uint8_t *)(param_1 + 4 + param_2) = param_3;
  return;
}

/* @k10d read_byte_at_offset_1052e746 @ 0x1052e746
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint8_t read_byte_at_offset_1052e746(int param_1,int param_2)

{
  return *(uint8_t *)(param_1 + 4 + param_2);
}

/* @k10d write_28_bytes_via_callee @ 0x1052e74e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Copies 28 bytes from param_2 to param_1 by calling write_byte_at_offset_1052e70a for
 *   each byte.
 * summary:
 *   Iterates 7 times, advancing the source pointer by 0x10 (16 bytes) each loop. In each
 *   iteration, it extracts four bytes from the source (offsets 0, 4, 8, 12) and passes them
 *   individually to write_byte_at_offset_1052e70a along with an incrementing destination
 *   index. The total number of bytes processed is 28 (7 iterations * 4 bytes). The role of
 *   write_byte_at_offset_1052e70a is unknown, so the specific subsystem (e.g., EEPROM,
 *   sensor config) cannot be determined.
 * @end */

__attribute__((noinline, noipa)) void write_28_bytes_via_callee(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int uStack_c;
  
  iVar1 = 0;
  uStack_c = 7;
  iVar2 = 0;
  do {
    write_byte_at_offset_1052e70a(param_1,iVar1,*(uint *)(param_2 + iVar2) & 0xff);
    write_byte_at_offset_1052e70a(param_1,iVar1 + 1,*(uint *)(param_2 + iVar2 + 4) & 0xff);
    write_byte_at_offset_1052e70a(param_1,iVar1 + 2,*(uint *)(param_2 + iVar2 + 8) & 0xff);
    write_byte_at_offset_1052e70a(param_1,iVar1 + 3,*(uint *)(param_2 + iVar2 + 0xc) & 0xff);
    iVar1 = iVar1 + 4;
    uStack_c = uStack_c + -1;
    iVar2 = iVar2 + 0x10;
  } while (-1 < uStack_c);
  return;
}

/* @k10d copy_28_bytes_from_source @ 0x1052e7b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Copies 28 bytes (7 words) from a source buffer to a destination buffer using a helper
 *   function.
 * summary:
 *   The function iterates 7 times, calling read_byte_at_offset_1052e746 to read 4
 *   consecutive words from param_1 and writing them to param_2. It returns the total number
 *   of bytes copied (0x20). The specific role of the data being copied is unclear without
 *   knowing the purpose of read_byte_at_offset_1052e746.
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_28_bytes_from_source(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int uStack_c;
  
  iVar2 = 0;
  uStack_c = 7;
  iVar3 = 0;
  do {
    uVar1 = read_byte_at_offset_1052e746(param_1,iVar2);
    *(uint32_t *)(param_2 + iVar3) = uVar1;
    uVar1 = read_byte_at_offset_1052e746(param_1,iVar2 + 1);
    *(uint32_t *)(param_2 + iVar3 + 4) = uVar1;
    uVar1 = read_byte_at_offset_1052e746(param_1,iVar2 + 2);
    *(uint32_t *)(param_2 + iVar3 + 8) = uVar1;
    uVar1 = read_byte_at_offset_1052e746(param_1,iVar2 + 3);
    *(uint32_t *)(param_2 + iVar3 + 0xc) = uVar1;
    iVar2 = iVar2 + 4;
    uStack_c = uStack_c + -1;
    iVar3 = iVar3 + 0x10;
  } while (-1 < uStack_c);
  return 0x20;
}

/* @k10d cls_105fa7c0_new @ 0x1052e810
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105fa7c0; returns param_1)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa7c0 (vtable 0x105fa7c0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105fa7c0; returns param_1
 * @end */

cls_105ab830 * cls_105fa7c0_new(cls_105fa7c0 *this)

{
  if ((this != (cls_105fa7c0 *)0x0) ||
     (this = (cls_105fa7c0 *)heap_alloc((void *)4), this != (cls_105fa7c0 *)0x0)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_105fa7c0/*ROM*/;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_105fa7c0_delete @ 0x1052e844
 * name: verified (structural evidence: stores vtable 0x105fa7c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105fa7c0 (vtable 0x105fa7c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105fa7c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105fa7c0_delete(cls_105fa7c0 *param_1,uint param_2)

{
  if (param_1 != (cls_105fa7c0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105fa7c0/*ROM*/);
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_address_helper_1052e87a @ 0x1052e87a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed 32-bit address constant.
 * summary:
 *   The function performs a single call to check_magic_value_1052e65e, passing the constant
 *   0x10006540 as its argument. No other operations, loops, or state modifications are
 *   visible in the pseudocode. The role of the callee and the meaning of the address
 *   constant are not provided.
 * @end */

void call_single_address_helper_1052e87a(void)

{
  check_magic_value_1052e65e((void *)0x10006540/*ROM*/);
  return;
}

/* @k10d call_single_helper_with_address_1052e888 @ 0x1052e888
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with a fixed SDRAM address argument.
 * summary:
 *   The function makes one call to write_fill_pattern_to_word_1052e670, passing the
 *   constant 0x8005a8f4 (within the SDRAM region 0x80000000..0x8fffffff). No other
 *   operations, loops, or state changes are visible in this function itself. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_helper_with_address_1052e888(uint32_t param_x0, uint32_t param_x1)
{
  write_fill_pattern_to_word_1052e670((void *)0x8005a8f4/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_helper_with_sram_arg_1052e896 @ 0x1052e896
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to check_magic_value_1052e684, passing the constant
 *   0x8005a8f4 (within the SDRAM region) as the first argument. No other operations, loops,
 *   or state modifications are visible in this function itself. The specific role of the
 *   callee is unknown, so the behavior is described mechanically.
 * @end */

void call_single_helper_with_sram_arg_1052e896(void)

{
  check_magic_value_1052e684((void *)0x8005a8f4/*SDRAM*/);
  return;
}

/* @k10d copy_16_words_from_rom_to_sram_1052e8a4 @ 0x1052e8a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void copy_16_words_from_rom_to_sram_1052e8a4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(DAT_8005a8f0/*SDRAM*/ + iVar2) = *(uint32_t *)(iVar2 + 0x1000c954/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1052e8bc @ 0x1052e8bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 289_test_mode_ui (address-natural: after copy_16_words_from_rom_to_sram_1052e8a4 0x1052e8a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1052e8bc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)( DAT_8005a8f0/*SDRAM*/ + iVar2) = *(uint32_t *)(iVar2 + 0x1000653c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_1052e8d4 @ 0x1052e8d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 289_test_mode_ui (address-natural: after copy_16_words_from_rom_to_sram_1052e8a4 0x1052e8a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052e8d4(void)

{
  return 0x8005a8f4/*SDRAM*/;
}

/* @k10d FUN_1052e8dc @ 0x1052e8dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 289_test_mode_ui (address-natural: after copy_16_words_from_rom_to_sram_1052e8a4 0x1052e8a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052e8dc(void)

{
  return 0x10006540/*ROM*/;
}

/* @k10d return_0x20_stub_1052e8e4 @ 0x1052e8e4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 289_test_mode_ui (address-natural: after copy_16_words_from_rom_to_sram_1052e8a4 0x1052e8a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x20_stub_1052e8e4(void)

{
  return 0x20;
}

/* @k10d call_helper_with_sram_address_1052e900 @ 0x1052e900
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with a fixed SDRAM address as its argument.
 * summary:
 *   The function performs a single call to write_28_bytes_via_callee, passing the constant
 *   0x8005a8f4 (within the SDRAM region) as the first argument. No other operations or side
 *   effects are visible in this function itself.
 * @end */

void call_helper_with_sram_address_1052e900(uint32_t param_x0, uint32_t param_x1)
{
  write_28_bytes_via_callee(0x8005a8f4/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_sram_address @ 0x1052e90e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with a fixed SDRAM address as its argument.
 * summary:
 *   The function makes one call to copy_28_bytes_from_source, passing the constant
 *   0x8005a8f4 (within the SDRAM region 0x80000000..0x8fffffff). No other operations,
 *   loops, or side effects are visible in this function itself. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_sram_address(uint32_t param_x0, uint32_t param_x1)
{
  copy_28_bytes_from_source(0x8005a8f4/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d cls_105fa8e4_new @ 0x1052e91c
 * name: verified (structural evidence: heap_alloc(0x5c) when NULL; stores vtable 0x105fa8e4; returns param_1)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa8e4 (vtable 0x105fa8e4, 0x5c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x5c) when NULL; stores vtable 0x105fa8e4; returns param_1
 * @end */

void cls_105fa8e4_new(cls_105fa8e4 *obj)

{
  if ((obj != (cls_105fa8e4 *)0x0) ||
     (obj = (cls_105fa8e4 *)heap_alloc((void *)0x5c), obj != (cls_105fa8e4 *)0x0)) {
    obj->field_0x58 = (uintptr_t)(&DAT_105fa8e4/*ROM*/);
    obj->field_0x0  = 0x2000;
    obj->field_0x4  = 0x2000;
    obj->field_0x8  = 0x2000;
    obj->field_0xc  = 0x2000;
    obj->field_0x10 = 0x2000;
    obj->field_0x12 = 0x2000;
    obj->field_0x14 = 0x2000;
    obj->field_0x16 = 0x2000;
    obj->field_0x18 = 0x2000;
    obj->field_0x1c = 0x2000;
    obj->field_0x20 = 0x2000;
    obj->field_0x24 = 0x2000;
    obj->field_0x28 = 0x2000;
    obj->field_0x2a = 0x2000;
    obj->field_0x2c = 0x2000;
    obj->field_0x2e = 0x2000;
    obj->field_0x30 = 0x2000;
    obj->field_0x34 = 0x2000;
    obj->field_0x38 = 0x2000;
    obj->field_0x3c = 0x2000;
    obj->field_0x40 = 0x2000;
    obj->field_0x44 = 0x2000;
    obj->field_0x46 = 0x2000;
    obj->field_0x48 = 0x2000;
    obj->field_0x4a = 0x2000;
    obj->field_0x4c = 0x2000;
    obj->field_0x4e = 0x2000;
    obj->field_0x50 = 0x2000;
    obj->field_0x52 = 0x2000;
    obj->field_0x54 = 0x2000;
  }
  return;
}

/* @k10d delete_object_if_flag_set_1052e9bc @ 0x1052e9bc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 289_test_mode_ui (unit names are model-proposed)
 * purpose:
 *   Restores the vtable pointer and frees the object if the low bit of param_2 is set.
 * summary:
 *   This is virtual slot 1 of cls_105fa8e4, acting as a C++ deleting destructor. It writes
 *   the class vtable address (0x105fa8e4) into the object header at offset 0x58, then calls
 *   heap_free on the object if param_1 is non-null and the least significant bit of param_2
 *   is set. This matches the standard Cfront idiom where the flag bit controls whether the
 *   memory is actually deallocated.
 * @end */

void delete_object_if_flag_set_1052e9bc(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 0x58) = &DAT_105fa8e4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

