#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lib911_fcmp.h"
#include "playback_viewport.h"

/* @k10d playback_viewport_new @ 0x104bb416
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 0x5c-byte block and zero-initializes most of its fields, setting one
 *   field to 100.
 * summary:
 *   If param_1 is NULL, allocates 0x5c bytes via heap_alloc. Calls
 *   alloc_two_word_pair_1045c3dc four times on the first 24 bytes and
 *   alloc_and_zero_two_words_1045c3bc on offset 0x20. Explicitly zeros numerous
 *   byte/word/dword fields across the structure and sets the word at offset 0x32 to 100.
 *   Returns the pointer to the initialized block.
 * @end */

/* WARNING: Instruction at (ram,0x104bb430) overlaps instruction at (ram,0x104bb42e)
    */

uint32_t * playback_viewport_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x5c), param_1 != (uint32_t *)0x0)) {
    alloc_two_word_pair_1045c3dc(param_1,0,0);
    alloc_two_word_pair_1045c3dc(param_1 + 2,0,0);
    alloc_two_word_pair_1045c3dc(param_1 + 4,0,0);
    alloc_two_word_pair_1045c3dc(param_1 + 6,0,0);
    alloc_and_zero_two_words_1045c3bc(param_1 + 8);
    *(uint16_t *)(param_1 + 10) = 0;
    *(uint16_t *)((int)param_1 + 0x2a) = 0;
    param_1[0xb] = 0;
    *(uint8_t *)(param_1 + 0xc) = 0;
    *(uint16_t *)((int)param_1 + 0x32) = 100;
    *(uint8_t *)(param_1 + 0xd) = 0;
    *(uint8_t *)((int)param_1 + 0x35) = 0;
    *(uint8_t *)((int)param_1 + 0x36) = 0;
    *(uint8_t *)((int)param_1 + 0x37) = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    *(uint16_t *)(param_1 + 0x14) = 0;
    *(uint16_t *)((int)param_1 + 0x52) = 0;
    param_1[0x15] = 0;
    *(uint16_t *)(param_1 + 0x16) = 0;
    *(uint16_t *)((int)param_1 + 0x5a) = 0;
  }
  return param_1;
}

/* @k10d playback_viewport_delete @ 0x104bb4da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys five member objects at fixed offsets within a parent structure, optionally
 *   freeing the parent.
 * summary:
 *   Iterates over five pointers at offsets 0x00, 0x08, 0x10, 0x18, and 0x20 of the object
 *   pointed to by param_1, calling free_heap_if_flagged_1045c402 on each with argument 2.
 *   If the low bit of param_2 is set, the parent object is freed via heap_free. Called from
 *   multiple class deleting destructors as part of member cleanup.
 * @end */

void playback_viewport_delete(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    free_heap_if_flagged_1045c402((char *)((int)param_1 + 0x20),2);
    free_heap_if_flagged_1045c402((char *)((int)param_1 + 0x18),2);
    free_heap_if_flagged_1045c402((char *)((int)param_1 + 0x10),2);
    free_heap_if_flagged_1045c402((char *)((int)param_1 + 8),2);
    free_heap_if_flagged_1045c402(param_1,2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d playback_viewport_init @ 0x104bb540
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes five helper functions on param_1, passing subsets of the six input parameters
 *   to each.
 * summary:
 *   The function takes an object pointer (param_1) and five additional values, then calls
 *   five callees in sequence: playback_viewport_reset_pan with the object,
 *   playback_viewport_set_lcd_dim with the object and two 16-bit halves of
 *   param_2/param_3, playback_viewport_set_src_dim with the object, param_4, and param_5,
 *   playback_viewport_fit_to_lcd with just the object, and playback_viewport_set_zoom_pct with
 *   the object and param_6. No local state is modified; all work is delegated to the
 *   callees. The pattern suggests a composite operation on a data structure where each
 *   callee handles a distinct field or sub-operation.
 * @end */

void playback_viewport_init(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5,uint16_t param_6)

{
  playback_viewport_reset_pan((int)param_1);
  playback_viewport_set_lcd_dim((int)param_1,((uint16_t)param_2),((uint16_t)param_3));
  playback_viewport_set_src_dim(param_1,param_4,param_5);
  playback_viewport_fit_to_lcd(param_1);
  playback_viewport_set_zoom_pct((int)param_1,param_6);
  return;
}

/* @k10d playback_viewport_set_zoom_pct @ 0x104bb58a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to offset 0x32 of a struct and calls a helper on that struct.
 * summary:
 *   Stores param_2 into the 16-bit field at param_1+0x32, then invokes
 *   playback_viewport_recalc with the same struct pointer. The role of the field and the
 *   helper is not determinable from the pseudocode alone.
 * @end */

void playback_viewport_set_zoom_pct(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x32) = param_2;
  playback_viewport_recalc(param_1);
  return;
}

/* @k10d playback_viewport_set_rotation @ 0x104bb59c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_2 to offset 0x2c of the object pointed to by param_1, then calls
 *   playback_viewport_recalc with that object.
 * summary:
 *   The function stores the second argument into the 0x2c byte offset of the structure
 *   passed as the first argument. It then invokes the single callee
 *   playback_viewport_recalc, passing the same object pointer. No other side effects or
 *   MMIO operations are visible in the pseudocode.
 * @end */

void playback_viewport_set_rotation(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 0x2c) = param_2;
  playback_viewport_recalc((int)param_1);
  return;
}

/* @k10d playback_viewport_set_exif_orientation @ 0x104bb5ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Transforms the second argument via a helper and stores the result into the first
 *   argument.
 * summary:
 *   The function calls playback_viewport_exif_orient_to_rot with param_2 to compute a value,
 *   then passes param_1 and that computed value to playback_viewport_set_rotation. It acts as a
 *   simple two-step wrapper that derives a value from an input and applies it to a target
 *   object or memory location. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */

void playback_viewport_set_exif_orientation(void *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = playback_viewport_exif_orient_to_rot(param_2);
  playback_viewport_set_rotation(param_1,uVar1);
  return;
}

/* @k10d playback_viewport_exif_orient_to_rot @ 0x104bb5c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t playback_viewport_exif_orient_to_rot(int param_1)

{
  uint32_t uVar1;
  
  if (param_1 == 8) {
    uVar1 = 1;
  }
  else if (param_1 == 3) {
    uVar1 = 2;
  }
  else if (param_1 == 6) {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d playback_viewport_get_crop_dim @ 0x104bb5ea
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two 32-bit values from a source offset, transforms them via helper calls, and
 *   writes the 8-byte result to a destination pointer.
 * summary:
 *   The function calls return_first_word_1045c514 and read_struct_field_at_offset_4 on the
 *   address (param_2 + 0x18) to obtain two values. It passes these to
 *   alloc_two_word_pair_1045c3dc, which appears to store or process them into a local
 *   buffer. After a second call to free_heap_if_flagged_1045c402, the 8 bytes from the
 *   local buffer are copied to the memory location pointed to by param_1. The specific
 *   camera subsystem or data type is not identifiable from the provided pseudocode and
 *   unnamed callees.
 * @end */

void playback_viewport_get_crop_dim(void *param_1,void *param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = return_first_word_1045c514((uint32_t *)((int)param_2 + 0x18));
  uVar2 = read_struct_field_at_offset_4((uint32_t *)((int)param_2 + 0x18));
  alloc_two_word_pair_1045c3dc(_frm.auStack_18 + 1,uVar1,uVar2);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4) = *(uint32_t *)((int)_frm.auStack_18 + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  free_heap_if_flagged_1045c402(_frm.auStack_18 + 1,2);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(iVar3 + (int)param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  return;
}

/* @k10d playback_viewport_get_disp_dim @ 0x104bb656
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 196 bytes)
 * unit: 224_ae_settings_manager (address-natural: after playback_viewport_get_crop_dim 0x104bb5ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void playback_viewport_get_disp_dim(int param_1,int param_2)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  int iVar4;
  uint32_t auStack_18 [3];
  
  puVar3 = auStack_18 + 1;
  alloc_two_word_pair_1045c3dc(puVar3,0,0);
  iVar1 = *(int *)(param_2 + 0x2c);
  if ((iVar1 == 0) || (iVar1 == 2)) {
    uVar2 = return_first_word_1045c514((uint32_t *)(param_2 + 0x18));
    store_value_to_pointer_1045c510(puVar3,uVar2);
    uVar2 = read_struct_field_at_offset_4((uint32_t *)(param_2 + 0x18));
  }
  else {
    if ((iVar1 != 1) && (iVar1 != 3)) goto LAB_104bb6e4;
    uVar2 = read_struct_field_at_offset_4((uint32_t *)(param_2 + 0x18));
    store_value_to_pointer_1045c510(puVar3,uVar2);
    uVar2 = return_first_word_1045c514((uint32_t *)(param_2 + 0x18));
  }
  write_field_at_offset_four_1045c518(puVar3,uVar2);
LAB_104bb6e4:
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar1) = *(uint32_t *)((int)auStack_18 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  free_heap_if_flagged_1045c402(puVar3,2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}

/* @k10d playback_viewport_pan_up @ 0x104bb71a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 4-state field at offset 0x2c of the object and calls one of four handlers based
 *   on its value.
 * summary:
 *   The function loads an integer from param_1 + 0x2c and branches on it: 0 calls
 *   playback_viewport_step_y_neg(param_1), 1 calls playback_viewport_step_x_pos(), 2
 *   calls playback_viewport_step_y_pos(param_1), and 3 calls
 *   playback_viewport_step_x_neg(). No other values are handled. The callees are unnamed, so the
 *   specific subsystem (e.g., exposure mode, AF state) cannot be confirmed from this code
 *   alone.
 * @end */

void playback_viewport_pan_up(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_y_neg(param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_y_pos(param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  return;
}

/* @k10d playback_viewport_pan_down @ 0x104bb764
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the int at offset 0x2c of param_1 and calls one of four handlers based on its
 *   value 0-3.
 * summary:
 *   A simple switch/dispatcher on the 4th int field of a struct passed in param_1. Values 0
 *   and 2 pass param_1 to their handlers (playback_viewport_step_y_pos,
 *   playback_viewport_step_y_neg); values 1 and 3 call handlers with no argument
 *   (playback_viewport_step_x_neg, playback_viewport_step_x_pos). No default case; values outside 0-3
 *   do nothing. The four callees are unnamed, so the subsystem role is not determinable
 *   from this code alone.
 * @end */

void playback_viewport_pan_down(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_y_pos(param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_y_neg(param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  return;
}

/* @k10d playback_viewport_pan_left @ 0x104bb7ae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the int at offset 0x2c of param_1 and dispatches to one of four handlers based on
 *   its value 0-3.
 * summary:
 *   The function loads *(int*)(param_1+0x2c) and branches: 0 calls playback_viewport_step_x_neg, 1
 *   calls playback_viewport_step_y_neg(param_1), 2 calls playback_viewport_step_x_pos,
 *   3 calls playback_viewport_step_y_pos(param_1). Values outside 0-3 fall through
 *   with no action. The callee names are unknown, so the subsystem role cannot be
 *   determined; this is a simple 4-way switch on a struct field.
 * @end */

void playback_viewport_pan_left(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_y_neg(param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_y_pos(param_1);
  }
  return;
}

/* @k10d playback_viewport_pan_right @ 0x104bb7f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the int at offset 0x2c of param_1 and dispatches to one of four handlers based on
 *   its value 0-3.
 * summary:
 *   The function loads *(int*)(param_1+0x2c) and branches: value 0 calls
 *   playback_viewport_step_x_pos, 1 calls playback_viewport_step_y_pos(param_1), 2
 *   calls playback_viewport_step_x_neg, and 3 calls
 *   playback_viewport_step_y_neg(param_1). No other values are handled. The four
 *   callees are unnamed, so the subsystem role cannot be determined from this code alone.
 * @end */

void playback_viewport_pan_right(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_y_pos(param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_y_neg(param_1);
  }
  return;
}

/* @k10d playback_viewport_get_pan_step @ 0x104bb842
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint playback_viewport_get_pan_step(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  void *pvVar3;
  uint uVar4;
  
  iVar1 = *(int *)(param_1 + 0x2c);
  if ((iVar1 == 0) || (iVar1 == 2)) {
    pvVar3 = (void *)(param_1 + 8);
  }
  else {
    if ((iVar1 != 1) && (iVar1 != 3)) {
      uVar4 = 0;
      goto LAB_104bb876;
    }
    pvVar3 = (void *)(param_1 + 0x10);
  }
  uVar4 = read_struct_field_at_offset_4(pvVar3);
LAB_104bb876:
  uVar4 = ((uVar4 / 0xf) * 100) / (uint)*(ushort *)(param_1 + 0x32);
  if (uVar4 < 9) {
    uVar4 = 4;
    uVar2 = 4;
  }
  else {
    uVar2 = 8;
  }
  *(uint32_t *)(param_1 + 0x54) = uVar2;
  return uVar4;
}

/* @k10d playback_viewport_can_pan_up @ 0x104bb922
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint playback_viewport_can_pan_up(void *param_1)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = *(int *)((int)param_1 + 0x2c);
  uVar1 = 0;
  if (iVar2 == 0) {
    bVar3 = playback_viewport_can_step_y_neg(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 1) {
    uVar1 = playback_viewport_can_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar2 == 2) {
    bVar3 = playback_viewport_can_step_y_pos(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 3) {
    bVar3 = playback_viewport_can_step_x_neg((int)param_1);
    uVar1 = (uint)bVar3;
  }
  return uVar1;
}

/* @k10d playback_viewport_can_pan_down @ 0x104bb972
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint playback_viewport_can_pan_down(void *param_1)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = *(int *)((int)param_1 + 0x2c);
  uVar1 = 0;
  if (iVar2 == 0) {
    bVar3 = playback_viewport_can_step_y_pos(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 1) {
    bVar3 = playback_viewport_can_step_x_neg((int)param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 2) {
    bVar3 = playback_viewport_can_step_y_neg(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 3) {
    uVar1 = playback_viewport_can_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  return uVar1;
}

/* @k10d playback_viewport_can_pan_left @ 0x104bb9c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 4-state mode field at offset 0x2c of the object and dispatches to one of four
 *   handler functions.
 * summary:
 *   The function loads an integer from param_1+0x2c and uses it as a switch index. Values
 *   0, 1, and 3 call playback_viewport_can_step_x_neg,
 *   playback_viewport_can_step_y_neg, and playback_viewport_can_step_y_pos respectively,
 *   passing the object pointer. Value 2 calls playback_viewport_can_step_x_pos with no
 *   arguments. The return value is the result of the selected handler, defaulting to 0 if
 *   the field holds an unrecognized value. The specific camera subsystem is not
 *   identifiable from the available information.
 * @end */

uint playback_viewport_can_pan_left(void *param_1)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = *(int *)((int)param_1 + 0x2c);
  uVar1 = 0;
  if (iVar2 == 0) {
    bVar3 = playback_viewport_can_step_x_neg((int)param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 1) {
    bVar3 = playback_viewport_can_step_y_neg(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 2) {
    uVar1 = playback_viewport_can_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar2 == 3) {
    bVar3 = playback_viewport_can_step_y_pos(param_1);
    uVar1 = (uint)bVar3;
  }
  return uVar1;
}

/* @k10d playback_viewport_can_pan_right @ 0x104bba12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint playback_viewport_can_pan_right(void *param_1)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = *(int *)((int)param_1 + 0x2c);
  uVar1 = 0;
  if (iVar2 == 0) {
    uVar1 = playback_viewport_can_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar2 == 1) {
    bVar3 = playback_viewport_can_step_y_pos(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 2) {
    bVar3 = playback_viewport_can_step_x_neg((int)param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 3) {
    bVar3 = playback_viewport_can_step_y_neg(param_1);
    uVar1 = (uint)bVar3;
  }
  return uVar1;
}

/* @k10d playback_viewport_get_view_dim @ 0x104bba62
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two values from param_2, processes them via helper functions, and writes the
 *   8-byte result to param_1.
 * summary:
 *   The function calls return_first_word_1045c514 and read_struct_field_at_offset_4 on a
 *   pointer offset by 0x20 from param_2. It passes these results to
 *   alloc_two_word_pair_1045c3dc, which appears to store an 8-byte structure on the stack.
 *   After calling free_heap_if_flagged_1045c402, it copies this 8-byte block from the stack
 *   to the memory location pointed to by param_1. The specific nature of the transformation
 *   or data type is unclear due to unnamed callees.
 * @end */

void playback_viewport_get_view_dim(void *param_1,void *param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = return_first_word_1045c514((uint32_t *)((int)param_2 + 0x20));
  uVar2 = read_struct_field_at_offset_4((uint32_t *)((int)param_2 + 0x20));
  alloc_two_word_pair_1045c3dc(_frm.auStack_18 + 1,uVar1,uVar2);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4) = *(uint32_t *)((int)_frm.auStack_18 + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  free_heap_if_flagged_1045c402(_frm.auStack_18 + 1,2);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(iVar3 + (int)param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  return;
}

/* @k10d playback_viewport_get_src_dim @ 0x104bbace
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 224_ae_settings_manager (address-natural: after playback_viewport_get_view_dim 0x104bba62)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void playback_viewport_get_src_dim(int param_1,int param_2)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  int iVar1;
  int iVar2;
  uint32_t auStack_18 [3];
  
  alloc_two_word_pair_1045c3dc(auStack_18 + 1,(uint)*(ushort *)(param_2 + 0x28),(uint)*(ushort *)(param_2 + 0x2a));
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar2) = *(uint32_t *)((int)auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  free_heap_if_flagged_1045c402(auStack_18 + 1,2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d playback_viewport_get_origin @ 0x104bbb28
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Builds an 8-byte record from fields in param_2 via helper calls and copies it to
 *   param_1.
 * summary:
 *   Initializes a local 8-byte buffer with alloc_two_word_pair_1045c3dc, then conditionally
 *   populates it using store_value_to_pointer_1045c510 and
 *   write_field_at_offset_four_1045c518 based on a 2-bit mode field at param_2+0x2c. The
 *   mode selects which 16-bit fields (offsets 0x28, 0x2a, or 0x2a/0x28) are read. After
 *   calling free_heap_if_flagged_1045c402, the 8-byte result is copied to param_1. The
 *   specific camera subsystem role is not determinable from the pseudocode alone.
 * @end */

void playback_viewport_get_origin(void *param_1,void *param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  int iVar1;
  uint32_t *puVar2;
  int iVar3;
  
  puVar2 = _frm.auStack_18 + 1;
  alloc_two_word_pair_1045c3dc(puVar2,0,0);
  iVar1 = *(int *)((int)param_2 + 0x2c);
  if ((iVar1 == 0) || (iVar1 == 2)) {
    store_value_to_pointer_1045c510(puVar2,(uint)*(ushort *)((int)param_2 + 0x28));
    iVar1 = 0x2a;
  }
  else {
    if ((iVar1 != 1) && (iVar1 != 3)) goto LAB_104bbb8c;
    store_value_to_pointer_1045c510(puVar2,(uint)*(ushort *)((int)param_2 + 0x2a));
    iVar1 = 0x28;
  }
  write_field_at_offset_four_1045c518(puVar2,(uint)*(ushort *)(iVar1 + (int)param_2));
LAB_104bbb8c:
  iVar1 = 8;
  do {
    iVar3 = iVar1 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1) = *(uint32_t *)((int)_frm.auStack_18 + iVar1);
    iVar1 = iVar3;
  } while (iVar3 != 0);
  free_heap_if_flagged_1045c402(puVar2,2);
  iVar1 = 8;
  do {
    iVar3 = iVar1 + -4;
    *(uint32_t *)(iVar3 + (int)param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1);
    iVar1 = iVar3;
  } while (iVar3 != 0);
  return;
}

/* @k10d playback_viewport_get_crop_origin @ 0x104bbbc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 188 bytes)
 * unit: 224_ae_settings_manager (address-natural: after playback_viewport_get_origin 0x104bbb28)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void playback_viewport_get_crop_origin(int param_1,uint32_t *param_2)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  int iVar4;
  uint32_t auStack_18 [3];
  
  puVar3 = auStack_18 + 1;
  alloc_two_word_pair_1045c3dc(puVar3,0,0);
  iVar1 = param_2[0xb];
  if ((iVar1 == 0) || (iVar1 == 2)) {
    uVar2 = return_first_word_1045c514(param_2);
    store_value_to_pointer_1045c510(puVar3,uVar2);
    uVar2 = read_struct_field_at_offset_4(param_2);
  }
  else {
    if ((iVar1 != 1) && (iVar1 != 3)) goto LAB_104bbc48;
    uVar2 = read_struct_field_at_offset_4(param_2);
    store_value_to_pointer_1045c510(puVar3,uVar2);
    uVar2 = return_first_word_1045c514(param_2);
  }
  write_field_at_offset_four_1045c518(puVar3,uVar2);
LAB_104bbc48:
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar1) = *(uint32_t *)((int)auStack_18 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  free_heap_if_flagged_1045c402(puVar3,2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}

/* @k10d playback_viewport_get_pan_offset @ 0x104bbc7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_viewport_get_pan_offset(void *param_1,int param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  int iVar1;
  uint uVar2;
  uint32_t *puVar3;
  int iVar4;
  
  puVar3 = _frm.auStack_18 + 1;
  alloc_two_word_pair_1045c3dc(puVar3,0,0);
  iVar1 = *(int *)(param_2 + 0x2c);
  if ((iVar1 == 0) || (iVar1 == 2)) {
    store_value_to_pointer_1045c510(puVar3,*(int *)(param_2 + 0x48) - *(int *)(param_2 + 0x40) & 0xffff);
    uVar2 = *(int *)(param_2 + 0x4c) - *(int *)(param_2 + 0x44);
  }
  else {
    if ((iVar1 != 1) && (iVar1 != 3)) goto LAB_104bbd04;
    store_value_to_pointer_1045c510(puVar3,*(int *)(param_2 + 0x4c) - *(int *)(param_2 + 0x44) & 0xffff);
    uVar2 = *(int *)(param_2 + 0x48) - *(int *)(param_2 + 0x40);
  }
  write_field_at_offset_four_1045c518(puVar3,uVar2 & 0xffff);
LAB_104bbd04:
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1) = *(uint32_t *)((int)_frm.auStack_18 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  free_heap_if_flagged_1045c402(puVar3,2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + (int)param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}

/* @k10d playback_viewport_get_view_offset @ 0x104bbd3a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes two 16-bit values from a mode selector and source fields, then writes them to
 *   a destination buffer.
 * summary:
 *   The function branches on a 4-state selector at param_2[0xb]. For each state, it calls
 *   store_word_to_pointer_1045bd48 and write_field_at_offset_four_1045bd50 with values
 *   derived from 16-bit fields in param_2 (offsets 0x10-0x13) and results from
 *   return_first_word_1045c514/read_struct_field_at_offset_4. The results are stored in a
 *   local buffer, processed by free_heap_block_if_flagged_1045bc54, and copied to param_1.
 *   The specific camera subsystem (e.g., AE, AF, WB) is not determinable from the provided
 *   callees or brief.
 * @end */

void playback_viewport_get_view_offset(void *param_1,uint32_t *param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  int iVar1;
  uint uVar2;
  uint32_t *puVar3;
  int iVar4;
  
  puVar3 = _frm.auStack_18 + 1;
  alloc_two_word_pair_1045bc2e(puVar3,0,0);
  iVar1 = param_2[0xb];
  if (iVar1 == 0) {
    store_word_to_pointer_1045bd48(puVar3,param_2[0x10] & 0xffff);
    uVar2 = param_2[0x11] & 0xffff;
  }
  else if (iVar1 == 1) {
    store_word_to_pointer_1045bd48(puVar3,param_2[0x11] & 0xffff);
    iVar1 = return_first_word_1045c514(param_2);
    uVar2 = (iVar1 - (param_2[0x12] - param_2[0x10] & 0xffff)) - (param_2[0x10] & 0xffff);
  }
  else if (iVar1 == 2) {
    iVar1 = return_first_word_1045c514(param_2);
    store_word_to_pointer_1045bd48(puVar3,(iVar1 - (param_2[0x12] - param_2[0x10] & 0xffff)) -
                        (param_2[0x10] & 0xffff));
    iVar1 = read_struct_field_at_offset_4(param_2);
    uVar2 = (iVar1 - (param_2[0x13] - param_2[0x11] & 0xffff)) - (param_2[0x11] & 0xffff);
  }
  else {
    if (iVar1 != 3) goto LAB_104bbe38;
    iVar1 = read_struct_field_at_offset_4(param_2);
    store_word_to_pointer_1045bd48(puVar3,(iVar1 - (param_2[0x13] - param_2[0x11] & 0xffff)) -
                        (param_2[0x11] & 0xffff));
    uVar2 = param_2[0x10] & 0xffff;
  }
  write_field_at_offset_four_1045bd50(puVar3,uVar2);
LAB_104bbe38:
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1) = *(uint32_t *)((int)_frm.auStack_18 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  free_heap_block_if_flagged_1045bc54(puVar3,2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + (int)param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}

/* @k10d playback_viewport_set_center_from_pt @ 0x104bbe6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 196 bytes)
 * unit: 224_ae_settings_manager (address-natural: after playback_viewport_get_view_offset 0x104bbd3a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void playback_viewport_set_center_from_pt(int param_1,uint32_t *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t **ppuVar5;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* apuStack_40[5];
    uint32_t uStack_2c;
    uint32_t auStack_28[7];
    uint8_t tail_[4];
  } frame_;
  playback_viewport_get_pan_offset(frame_.apuStack_40 + 3,(int)param_2);
  playback_viewport_get_view_offset(&frame_.uStack_2c,param_2);
  iVar1 = read_first_word_1045bd4c(&frame_.uStack_2c);
  ppuVar5 = frame_.apuStack_40 + 3;
  iVar2 = return_first_word_1045c514(ppuVar5);
  iVar3 = get_second_word_of_struct(&frame_.uStack_2c);
  iVar4 = read_struct_field_at_offset_4(ppuVar5);
  frame_.apuStack_40[0] = frame_.auStack_28 + 1;
  alloc_two_word_pair_1045bc2e(frame_.apuStack_40[0],iVar1 + (iVar2 - 1U >> 1),iVar3 + (iVar4 - 1U >> 1));
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)((int)frame_.apuStack_40 + iVar1) = *(uint32_t *)((int)frame_.auStack_28 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  free_heap_block_if_flagged_1045bc54(frame_.apuStack_40[0],2);
  free_heap_block_if_flagged_1045bc54(&frame_.uStack_2c,2);
  free_heap_if_flagged_1045c402(ppuVar5,2);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((int)frame_.apuStack_40 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}

/* @k10d playback_viewport_set_center_rotated @ 0x104bbf32
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_viewport_set_center_rotated(uint32_t *param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar1 = param_1[0xb];
  if (iVar1 == 0) {
    uVar2 = read_first_word_1045bd4c(param_2);
    param_1[0xe] = uVar2;
    uVar2 = get_second_word_of_struct(param_2);
    param_1[0xf] = uVar2;
  }
  else if (iVar1 == 1) {
    iVar1 = return_first_word_1045c514(param_1);
    iVar3 = get_second_word_of_struct(param_2);
    param_1[0xe] = iVar1 - iVar3;
    uVar2 = read_first_word_1045bd4c(param_2);
    param_1[0xf] = uVar2;
  }
  else if (iVar1 == 2) {
    iVar1 = return_first_word_1045c514(param_1);
    iVar3 = read_first_word_1045bd4c(param_2);
    param_1[0xe] = iVar1 - iVar3;
    iVar1 = read_struct_field_at_offset_4(param_1);
    iVar3 = get_second_word_of_struct(param_2);
    param_1[0xf] = iVar1 - iVar3;
  }
  else if (iVar1 == 3) {
    uVar2 = get_second_word_of_struct(param_2);
    param_1[0xe] = uVar2;
    iVar1 = read_struct_field_at_offset_4(param_1);
    iVar3 = read_first_word_1045bd4c(param_2);
    param_1[0xf] = iVar1 - iVar3;
  }
  return;
}

/* @k10d playback_viewport_get_scaled_dim @ 0x104bc004
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes two percentages by dividing values from param_2 by a denominator and stores
 *   the results in param_1.
 * summary:
 *   Selects a source pointer within param_2 based on a field at offset 0x2c (values 1 or 3
 *   select offset 0x10, otherwise offset 8). It calls return_first_word_1045c514 and
 *   read_struct_field_at_offset_4 to retrieve two values, divides each by 100 times the
 *   value at param_2+0x32, and passes the results to alloc_two_word_pair_1045c3dc. The
 *   resulting 8-byte structure is then copied to the memory location pointed to by param_1.
 * @end */

/* WARNING: Instruction at (ram,0x104bc01a) overlaps instruction at (ram,0x104bc018)
    */

void playback_viewport_get_scaled_dim(void *param_1,int param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  int iVar1;
  int iVar2;
  uint uVar3;
  
  if ((*(int *)(param_2 + 0x2c) == 1) || (*(int *)(param_2 + 0x2c) == 3)) {
    iVar1 = return_first_word_1045c514((uint32_t *)(param_2 + 0x10));
    uVar3 = (uint)(iVar1 * 100) / (uint)*(ushort *)(param_2 + 0x32);
    iVar1 = read_struct_field_at_offset_4((uint32_t *)(param_2 + 0x10));
  }
  else {
    iVar1 = return_first_word_1045c514((uint32_t *)(param_2 + 8));
    uVar3 = (uint)(iVar1 * 100) / (uint)*(ushort *)(param_2 + 0x32);
    iVar1 = read_struct_field_at_offset_4((uint32_t *)(param_2 + 8));
  }
  alloc_two_word_pair_1045c3dc(_frm.auStack_18 + 1,uVar3 & 0xfffffffe,
               (uint)(iVar1 * 100) / (uint)*(ushort *)(param_2 + 0x32) & 0xfffffffe);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1) = *(uint32_t *)((int)_frm.auStack_18 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  free_heap_if_flagged_1045c402(_frm.auStack_18 + 1,2);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + (int)param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}

/* @k10d playback_viewport_update_overlay_rect @ 0x104bc192
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes and stores horizontal and vertical boundary offsets for a display overlay
 *   based on current position and size limits.
 * summary:
 *   The function checks a state field at param_1+0x32 for the value 100. If not 100, it
 *   reads two 16-bit values from param_2 (offsets 0x10 and 0x12), calls playback_viewport_get_crop_dim
 *   and return_first_word_1045c514/read_struct_field_at_offset_4 to retrieve reference
 *   dimensions, and performs arithmetic to clamp or adjust the overlay's horizontal and
 *   vertical extents. The resulting offsets and flags are written back to param_1 at
 *   offsets 0x38 through 0x4c. The logic resembles adjusting a viewfinder or OSD region
 *   based on sensor or display geometry.
 * @end */

void playback_viewport_update_overlay_rect(int param_1,void *param_2,uint32_t param_3,uint16_t param_4,uint16_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,uint32_t param_9,int param_10,int param_11)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint32_t auStack_18 [4];
  
  if (*(short *)(param_1 + 0x32) != 100) {
    uVar5 = (uint)*(ushort *)((int)param_2 + 0x10);
    uVar4 = (uint)*(ushort *)((int)param_2 + 0x12);
    playback_viewport_get_crop_dim(auStack_18,(void *)param_1);
    uVar1 = return_first_word_1045c514(auStack_18);
    uVar2 = read_struct_field_at_offset_4(auStack_18);
    if (uVar5 == (uVar1 & 0xffff)) {
      param_8 = 0;
      param_10 = uVar5 - 1;
    }
    else {
      iVar3 = (int)(uVar1 & 0xffff) >> 1;
      if (iVar3 < *(int *)(param_1 + 0x38)) {
        if ((int)(uVar5 - iVar3) <= *(int *)(param_1 + 0x38)) {
          param_10 = uVar5 - 1;
        }
      }
      else {
        param_8 = 0;
      }
    }
    if (uVar4 == (uVar2 & 0xffff)) {
      param_9 = 0;
      param_11 = uVar4 - 1;
    }
    else {
      iVar3 = (int)(uVar2 & 0xffff) >> 1;
      if (iVar3 < *(int *)(param_1 + 0x3c)) {
        if ((int)(uVar4 - iVar3) <= *(int *)(param_1 + 0x3c)) {
          param_11 = uVar4 - 1;
        }
      }
      else {
        param_9 = 0;
      }
    }
    free_heap_if_flagged_1045c402(auStack_18,2);
  }
  *(uint32_t *)(param_1 + 0x38) = param_6;
  *(uint32_t *)(param_1 + 0x3c) = param_7;
  *(uint32_t *)(param_1 + 0x40) = param_8;
  *(uint32_t *)(param_1 + 0x44) = param_9;
  *(int *)(param_1 + 0x48) = param_10;
  *(int *)(param_1 + 0x4c) = param_11;
  return;
}

/* @k10d playback_viewport_reset_pan @ 0x104bc270
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_viewport_reset_pan(int param_1)

{
  *(uint32_t *)(param_1 + 0x38) = 0;
  *(uint32_t *)(param_1 + 0x3c) = 0;
  *(uint32_t *)(param_1 + 0x40) = 0;
  *(uint32_t *)(param_1 + 0x44) = 0;
  *(uint32_t *)(param_1 + 0x48) = 0;
  *(uint32_t *)(param_1 + 0x4c) = 0;
  *(uint16_t *)(param_1 + 0x50) = 0;
  *(uint16_t *)(param_1 + 0x52) = 0;
  return;
}

/* @k10d playback_viewport_set_src_dim @ 0x104bc296
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two adjacent helper functions with the first argument and the second or third
 *   parameter respectively.
 * summary:
 *   The function takes three parameters and calls store_value_to_pointer_1045c510 with
 *   param_1 and param_2, then calls write_field_at_offset_four_1045c518 with param_1 and
 *   param_3. It acts as a wrapper or dispatcher that forwards arguments to two related low-
 *   level routines. No camera-specific behavior is evident from the pseudocode alone.
 * @end */

void playback_viewport_set_src_dim(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  store_value_to_pointer_1045c510(param_1,param_2);
  write_field_at_offset_four_1045c518(param_1,param_3);
  return;
}

/* @k10d playback_viewport_set_lcd_dim @ 0x104bc2b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_viewport_set_lcd_dim(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x28) = param_2;
  *(uint16_t *)(param_1 + 0x2a) = param_3;
  return;
}

/* @k10d playback_viewport_fit_to_lcd @ 0x104bc2c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper twice to exchange two 16-bit fields at offsets 0x14 and 0x2a within a
 *   struct.
 * summary:
 *   The function reads two 16-bit values from param_1 at offsets 0x14 (param_1 + 10) and
 *   0x2a. It invokes playback_viewport_calc_fit_dim twice, first passing the value at 0x14 as
 *   the second argument and the value at 0x2a as the third, with param_1 + 2 as the fourth.
 *   It then calls playback_viewport_calc_fit_dim again with these two values swapped, using
 *   param_1 + 4 as the fourth argument. This pattern suggests a swap or exchange operation
 *   on two specific fields within the object pointed to by param_1.
 * @end */

void playback_viewport_fit_to_lcd(uint32_t *param_1)

{
  playback_viewport_calc_fit_dim(param_1,*(uint16_t *)(param_1 + 10),*(uint16_t *)((int)param_1 + 0x2a),
               param_1 + 2);
  playback_viewport_calc_fit_dim(param_1,*(uint16_t *)((int)param_1 + 0x2a),*(uint16_t *)(param_1 + 10),
               param_1 + 4);
  return;
}

/* @k10d playback_viewport_calc_fit_dim @ 0x104bc2ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void playback_viewport_calc_fit_dim(uint32_t *param_1,uint param_2,uint param_3,uint32_t *param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  uint32_t uVar6;
  uint uVar7;
  
  if ((param_2 != 0) && (param_3 != 0)) {
    iVar1 = return_first_word_1045c514(param_1);
      if (iVar1 != 0) {
      uVar2 = read_struct_field_at_offset_4(param_1);
      iVar1 = compute_log2_index(uVar2);
      uVar2 = return_first_word_1045c514(param_1);
      iVar3 = compute_log2_index(uVar2);
      uVar4 = compare_version_fields(iVar1,iVar3);
      uVar2 = negate_signed_integer(param_3);
      uVar5 = negate_signed_integer(param_2);
      uVar6 = compare_version_fields(uVar2,uVar5);
      if (lib911_fcmp(uVar4,uVar6) < 0) {   /* stock: call 0x10544534; bc */
        uVar7 = return_first_word_1045c514(param_1);
        iVar1 = compute_log2_index(uVar7);
        uVar4 = compare_version_fields(iVar1,uVar5);
      }
      else {
        uVar7 = read_struct_field_at_offset_4(param_1);
        iVar1 = compute_log2_index(uVar7);
        uVar4 = compare_version_fields(iVar1,uVar2);
      }
      uVar5 = compute_float_division(uVar4,uVar5);
      iVar1 = count_leading_zeros(uVar5);
      store_value_to_pointer_1045c510(param_4,iVar1);
      uVar2 = compute_float_division(uVar4,uVar2);
      iVar1 = count_leading_zeros(uVar2);
      write_field_at_offset_four_1045c518(param_4,iVar1);
    }
  }
  return;
}

/* @k10d playback_viewport_recalc @ 0x104bc3f8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calculates and stores exposure compensation values based on metering data and current
 *   mode.
 * summary:
 *   The function reads metering values from param_1 and local structures, performs
 *   arithmetic to determine exposure adjustments, and writes results to offsets 0x38, 0x3c,
 *   0x50, and 0x52. It branches on the value at param_1+0x32 (likely a mode or state
 *   indicator) to apply different calculation paths, including a special case for value
 *   100. It uses helper functions to retrieve and store 16-bit values, suggesting it is
 *   part of the AE (auto exposure) or metering subsystem.
 * @end */

/* WARNING: Type propagation algorithm not settling */

void playback_viewport_recalc(int param_1)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  uint uVar4;
  uint32_t *puVar5;
  int iVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  uint8_t *puVar14;
  int *piVar15;
  uint8_t local_b8 [4];
  uint uStack_9c;
  uint uStack_8c;
  struct {   /* stock frame layout: SP-0x6c .. SP-0x48 (0x24 bytes, merged) */
    uint uStack_6c;  /* +0x00 */
    uint8_t local_68[4];  /* +0x04 */
    uint32_t uStack_64;  /* +0x08 */
    uint8_t local_60[4];  /* +0x0c */
    uint32_t uStack_5c;  /* +0x10 */
    uint8_t local_58[4];  /* +0x14 */
    uint32_t uStack_54;  /* +0x18 */
    uint8_t local_50[8];  /* +0x1c */
  } _cfg_6c;
  struct {   /* stock frame layout: the callee reads past auStack_48 */
    uint32_t auStack_48[4];
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint16_t uStack_30;
    uint8_t pad_2e[2];
    uint32_t auStack_2c[4];
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
  
  uint8_t tail_[5];
} _cfg_48;
  uint8_t uStack_d;
  uint16_t auStack_c[2];
  
  puVar14 = local_b8;
  if (*(short *)(param_1 + 0x32) != 0) {
    if ((*(int *)(param_1 + 0x38) == 0) ||
       (piVar15 = (int *)local_b8, *(int *)(param_1 + 0x3c) == 0)) {
      uVar3 = return_first_word_1045c514((uint32_t *)param_1);
      *(uint *)(param_1 + 0x38) = uVar3 >> 1;
      uVar3 = read_struct_field_at_offset_4((void *)param_1);
      *(uint *)(param_1 + 0x3c) = uVar3 >> 1;
      piVar15 = (int *)puVar14;
    }
    playback_viewport_get_scaled_dim(_cfg_6c.local_58,param_1);
    iVar6 = 8;
    do {
      iVar11 = iVar6 + -4;
      *(uint32_t *)((int)&_cfg_6c.uStack_6c + iVar6) = *(uint32_t *)(_cfg_6c.local_58 + iVar6 + -4);
      iVar6 = iVar11;
    } while (iVar11 != 0);
    uStack_9c = return_first_word_1045c514((uint32_t *)_cfg_6c.local_68);
    free_heap_if_flagged_1045c402(_cfg_6c.local_68,2);
    playback_viewport_get_scaled_dim(_cfg_6c.local_58,param_1);
    iVar6 = 8;
    do {
      iVar11 = iVar6 + -4;
      *(uint32_t *)((int)&_cfg_6c.uStack_6c + iVar6) = *(uint32_t *)(_cfg_6c.local_58 + iVar6 + -4);
      iVar6 = iVar11;
    } while (iVar11 != 0);
    uVar3 = read_struct_field_at_offset_4(_cfg_6c.local_68);
    free_heap_if_flagged_1045c402(_cfg_6c.local_68,2);
    if (*(short *)(param_1 + 0x32) == 100) {
      uVar4 = return_first_word_1045c514((uint32_t *)param_1);
      if (uVar4 < uStack_9c) {
        uStack_9c = return_first_word_1045c514((uint32_t *)param_1);
      }
      uVar4 = read_struct_field_at_offset_4((void *)param_1);
      if (uVar4 < uVar3) {
        uVar3 = read_struct_field_at_offset_4((void *)param_1);
      }
    }
    else {
      uVar4 = return_first_word_1045c514((uint32_t *)param_1);
      if (uVar4 < uStack_9c + 0x10) {
        uStack_9c = return_first_word_1045c514((uint32_t *)param_1);
        uVar4 = return_first_word_1045c514((uint32_t *)param_1);
        *(uint *)(param_1 + 0x38) = uVar4 >> 1;
      }
      uVar4 = read_struct_field_at_offset_4((void *)param_1);
      if (uVar4 < uVar3 + 0x10) {
        uVar3 = read_struct_field_at_offset_4((void *)param_1);
        uVar4 = read_struct_field_at_offset_4((void *)param_1);
        *(uint *)(param_1 + 0x3c) = uVar4 >> 1;
      }
    }
    puVar5 = (uint32_t *)(param_1 + 0x18);
    write_two_words_to_memory(puVar5,uStack_9c,uVar3);
    playback_viewport_get_scaled_dim(_cfg_6c.local_58,param_1);
    iVar6 = 8;
    do {
      iVar11 = iVar6 + -4;
      *(uint32_t *)((int)&_cfg_6c.uStack_6c + iVar6) = *(uint32_t *)(_cfg_6c.local_58 + iVar6 + -4);
      iVar6 = iVar11;
    } while (iVar11 != 0);
    iVar11 = return_first_word_1045c514((uint32_t *)_cfg_6c.local_68);
    playback_viewport_get_origin(_cfg_6c.local_50,(void *)param_1);
    iVar6 = 8;
    do {
      iVar12 = iVar6 + -4;
      *(uint32_t *)((int)&_cfg_6c.uStack_64 + iVar6) = *(uint32_t *)((int)&_cfg_6c.uStack_54 + iVar6);
      iVar6 = iVar12;
    } while (iVar12 != 0);
    uVar3 = return_first_word_1045c514((uint32_t *)_cfg_6c.local_60);
    *(short *)(param_1 + 0x50) = (short)((uint)(iVar11 << 8) / uVar3);
    free_heap_if_flagged_1045c402(_cfg_6c.local_60,2);
    free_heap_if_flagged_1045c402(_cfg_6c.local_68,2);
    *(uint16_t *)(param_1 + 0x52) = *(uint16_t *)(param_1 + 0x50);
    playback_viewport_get_origin(_cfg_6c.local_50,(void *)param_1);
    iVar6 = 8;
    do {
      iVar11 = iVar6 + -4;
      *(uint32_t *)((int)&_cfg_6c.uStack_64 + iVar6) = *(uint32_t *)((int)&_cfg_6c.uStack_54 + iVar6);
      iVar6 = iVar11;
    } while (iVar11 != 0);
    uVar4 = return_first_word_1045c514((uint32_t *)_cfg_6c.local_60);
    free_heap_if_flagged_1045c402(_cfg_6c.local_60,2);
    playback_viewport_get_origin(_cfg_6c.local_50,(void *)param_1);
    uVar3 = 8;
    do {
      uVar13 = uVar3 - 4;
      *(uint32_t *)((int)&_cfg_6c.uStack_64 + uVar3) = *(uint32_t *)((int)&_cfg_6c.uStack_54 + uVar3);
      uVar3 = uVar13;
    } while (uVar13 != 0);
    uVar3 = read_struct_field_at_offset_4(_cfg_6c.local_60);
    free_heap_if_flagged_1045c402(_cfg_6c.local_60,2);
    uVar13 = read_struct_field_at_offset_4(puVar5);
    iVar6 = compute_log2_index(uVar13);
    uVar13 = return_first_word_1045c514(puVar5);
    iVar11 = compute_log2_index(uVar13);
    uVar7 = compare_version_fields(iVar6,iVar11);
    iVar6 = compute_log2_index(uVar3);
    iVar11 = compute_log2_index(uVar4);
    uVar8 = compare_version_fields(iVar6,iVar11);
    if (lib911_fcmp(uVar7,uVar8) < 0) {   /* stock: call 0x10544534; bc */
      iVar6 = read_struct_field_at_offset_4(puVar5);
      uVar13 = (uint)(iVar6 << 8) / (uint)*(ushort *)(param_1 + 0x50);
      uStack_8c = uVar4;
    }
    else {
      iVar6 = return_first_word_1045c514(puVar5);
      uVar13 = uVar3;
      uStack_8c = (uint)(iVar6 << 8) / (uint)*(ushort *)(param_1 + 0x50);
    }
    if ((*(ushort *)(param_1 + 0x32) == 100) && lib911_fcmp(uVar7,uVar8) < 0) {   /* stock: bne; call 0x10544534; bnc */
      auStack_c[0] = 0;
      auStack_c[1] = 0;
      _cfg_48.auStack_48[0] = 1;
      _cfg_48.auStack_48[1] = 0;
      _cfg_48.auStack_48[2] = 0;
      _cfg_48.auStack_48[3] = 0;
      _cfg_48.uStack_38 = 0;
      _cfg_48.uStack_36 = 0;
      _cfg_48.uStack_34 = 0;
      _cfg_48.uStack_32 = 0;
      _cfg_48.uStack_30 = 0;
      _cfg_48.auStack_2c[0] = 1;
      _cfg_48.auStack_2c[1] = 0;
      _cfg_48.auStack_2c[2] = 0;
      _cfg_48.auStack_2c[3] = 0;
      _cfg_48.uStack_1c = 0;
      _cfg_48.uStack_1a = 0;
      _cfg_48.uStack_18 = 0;
      _cfg_48.uStack_16 = 0;
      _cfg_48.uStack_14 = 0;
      uVar7 = return_first_word_1045c514((uint32_t *)param_1);
      _cfg_48.uStack_38 = (short)uVar7;
      uVar7 = read_struct_field_at_offset_4((void *)param_1);
      _cfg_48.uStack_1c = (short)uVar4;
      _cfg_48.uStack_36 = (short)uVar7;
      _cfg_48.uStack_1a = (short)uVar3;
      *piVar15 = (int)&auStack_c[1];
      compute_centered_range_bounds(&uStack_d,(int)&_cfg_48.auStack_48[0],(int)&_cfg_48.auStack_2c[0],(short *)&auStack_c[0],(short *)*piVar15);
      uVar13 = uVar3 + (uint)auStack_c[0] * -2;
      iVar6 = read_struct_field_at_offset_4((void *)param_1);
      *(short *)(param_1 + 0x52) = (short)((uint)(iVar6 << 8) / uVar13);
      *(ushort *)(param_1 + 0x58) = auStack_c[0];
      *(uint16_t *)(param_1 + 0x5a) = auStack_c[1];
    }
    bVar2 = false;
    _cfg_6c.uStack_6c = read_struct_field_at_offset_4((void *)param_1);
    bVar1 = false;
    playback_viewport_get_scaled_dim(_cfg_6c.local_60,param_1);
    uVar9 = read_struct_field_at_offset_4(_cfg_6c.local_60);
    if (uVar9 <= _cfg_6c.uStack_6c) {
      uVar9 = return_first_word_1045c514((uint32_t *)param_1);
      playback_viewport_get_scaled_dim(_cfg_6c.local_68,param_1);
      bVar2 = true;
      uVar10 = return_first_word_1045c514((uint32_t *)_cfg_6c.local_68);
      if (uVar10 <= uVar9) {
        bVar1 = true;
      }
    }
    if (bVar2) {
      free_heap_if_flagged_1045c402(_cfg_6c.local_68,2);
    }
    free_heap_if_flagged_1045c402(_cfg_6c.local_60,2);
    if (bVar1) {
      uVar13 = uVar3;
      uStack_8c = uVar4;
    }
    write_two_words_to_memory((uint32_t *)(param_1 + 0x20),(uint32_t)(uStack_8c & 0xfffffffe),(uint32_t)(uVar13 & 0xfffffffe));
  }
  return;
}

/* @k10d playback_viewport_step_y_neg @ 0x104bc96c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally decrements or increments two integer fields of a struct by a value from a
 *   helper.
 * summary:
 *   The function retrieves a delta value from playback_viewport_get_pan_step and then
 *   conditionally modifies param_1[0xf] and param_1[0xe] based on the return values of
 *   playback_viewport_can_step_y_neg, playback_viewport_can_step_x_neg, and
 *   playback_viewport_can_step_x_pos. It also calls playback_viewport_get_crop_dim,
 *   read_struct_field_at_offset_4, and free_heap_if_flagged_1045c402 with a local buffer
 *   when the first condition is met. The specific meaning of the struct fields and the
 *   delta value is not clear from the pseudocode alone.
 * @end */

uint32_t playback_viewport_step_y_neg(uint32_t *param_1)

{
  int iVar1;
  bool bVar3;
  int iVar2;
  uint8_t auStack_18 [16];
  
  iVar1 = playback_viewport_get_pan_step((uint32_t)param_1);
  bVar3 = playback_viewport_can_step_y_neg(param_1);
  if (bVar3) {
    param_1[0xf] = param_1[0xf] - iVar1;
    playback_viewport_get_crop_dim(auStack_18,param_1);
    iVar2 = read_struct_field_at_offset_4(auStack_18);
    free_heap_if_flagged_1045c402(auStack_18,2);
    if ((int)param_1[0xf] < (int)((iVar2 >> 1) + param_1[0x15])) {
      param_1[0xf] = param_1[0xf] - iVar1;
    }
  }
  bVar3 = playback_viewport_can_step_x_neg((int)param_1);
  if (!bVar3) {
    param_1[0xe] = param_1[0xe] - iVar1;
  }
  iVar2 = playback_viewport_can_step_x_pos(param_1);
  if (iVar2 == 0) {
    param_1[0xe] = param_1[0xe] + iVar1;
  }
  return 1;
}

/* @k10d playback_viewport_step_y_pos @ 0x104bc9f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally increments or decrements two integer fields of a struct by a value from a
 *   helper.
 * summary:
 *   The function retrieves a delta value from playback_viewport_get_pan_step. It then
 *   uses three boolean/int helper functions (playback_viewport_can_step_y_pos,
 *   playback_viewport_can_step_x_neg, playback_viewport_can_step_x_pos) to decide whether to
 *   add or subtract this delta from fields at offsets 0xf and 0xe of the input struct. It
 *   also performs a comparison involving values from read_struct_field_at_offset_4 and
 *   playback_viewport_get_crop_dim to potentially apply an additional increment to the 0xf field. The
 *   function always returns 1.
 * @end */

uint32_t playback_viewport_step_y_pos(uint32_t *param_1)

{
  int iVar1;
  bool bVar4;
  int iVar2;
  int iVar3;
  uint8_t auStack_18 [16];
  
  iVar1 = playback_viewport_get_pan_step((uint32_t)param_1);
  bVar4 = playback_viewport_can_step_y_pos(param_1);
  if (bVar4) {
    param_1[0xf] = param_1[0xf] + iVar1;
    iVar2 = read_struct_field_at_offset_4(param_1);
    playback_viewport_get_crop_dim(auStack_18,param_1);
    iVar3 = read_struct_field_at_offset_4(auStack_18);
    free_heap_if_flagged_1045c402(auStack_18,2);
    if (iVar2 < (int)((iVar3 >> 1) + param_1[0x15] + param_1[0xf])) {
      param_1[0xf] = param_1[0xf] + iVar1;
    }
  }
  bVar4 = playback_viewport_can_step_x_neg((int)param_1);
  if (!bVar4) {
    param_1[0xe] = param_1[0xe] - iVar1;
  }
  iVar2 = playback_viewport_can_step_x_pos(param_1);
  if (iVar2 == 0) {
    param_1[0xe] = param_1[0xe] + iVar1;
  }
  return 1;
}

/* @k10d playback_viewport_step_x_neg @ 0x104bca94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t playback_viewport_step_x_neg(void *param_1)

{
  int iVar1;
  bool bVar3;
  int iVar2;
  uint32_t auStack_18 [4];
  
  iVar1 = playback_viewport_get_pan_step((uint32_t)param_1);
  bVar3 = playback_viewport_can_step_x_neg((int)param_1);
  if (bVar3) {
    *(int *)((int)param_1 + 0x38) = *(int *)((int)param_1 + 0x38) - iVar1;
    playback_viewport_get_crop_dim(auStack_18,param_1);
    iVar2 = return_first_word_1045c514(auStack_18);
    free_heap_if_flagged_1045c402(auStack_18,2);
    if (*(int *)((int)param_1 + 0x38) < (iVar2 >> 1) + *(int *)((int)param_1 + 0x54)) {
      *(int *)((int)param_1 + 0x38) = *(int *)((int)param_1 + 0x38) - iVar1;
    }
  }
  bVar3 = playback_viewport_can_step_y_neg(param_1);
  if (!bVar3) {
    *(int *)((int)param_1 + 0x3c) = *(int *)((int)param_1 + 0x3c) - iVar1;
  }
  bVar3 = playback_viewport_can_step_y_pos(param_1);
  if (!bVar3) {
    *(int *)((int)param_1 + 0x3c) = *(int *)((int)param_1 + 0x3c) + iVar1;
  }
  return 1;
}

/* @k10d playback_viewport_step_x_pos @ 0x104bcb20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t playback_viewport_step_x_pos(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  uint32_t auStack_18 [4];
  
  iVar1 = playback_viewport_get_pan_step((uint32_t)param_1);
  iVar2 = playback_viewport_can_step_x_pos(param_1);
  if (iVar2 != 0) {
    param_1[0xe] = param_1[0xe] + iVar1;
    iVar2 = return_first_word_1045c514(param_1);
    playback_viewport_get_crop_dim(auStack_18,param_1);
    iVar3 = return_first_word_1045c514(auStack_18);
    free_heap_if_flagged_1045c402(auStack_18,2);
    if (iVar2 < (int)((iVar3 >> 1) + param_1[0x15] + param_1[0xe])) {
      param_1[0xe] = param_1[0xe] + iVar1;
    }
  }
  bVar4 = playback_viewport_can_step_y_neg(param_1);
  if (!bVar4) {
    param_1[0xf] = param_1[0xf] - iVar1;
  }
  bVar4 = playback_viewport_can_step_y_pos(param_1);
  if (!bVar4) {
    param_1[0xf] = param_1[0xf] + iVar1;
  }
  return 1;
}

/* @k10d playback_viewport_can_step_y_neg @ 0x104bcbbc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

bool playback_viewport_can_step_y_neg(void *param_1)

{
  return 0 < *(int *)((int)param_1 + 0x44);
}

/* @k10d playback_viewport_can_step_y_pos @ 0x104bcbca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if the int at param_1+0x4c is less than
 *   read_struct_field_at_offset_4(param_1) minus one.
 * summary:
 *   Reads a 32-bit field at offset 0x4c of the object pointed to by param_1 and compares it
 *   against the return value of read_struct_field_at_offset_4(param_1) minus 1. The result
 *   is a boolean indicating whether the stored value is strictly less than that adjusted
 *   helper result. No side effects are visible in the pseudocode.
 * @end */

bool playback_viewport_can_step_y_pos(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)((int)param_1 + 0x4c);
  iVar1 = read_struct_field_at_offset_4(param_1);
  return iVar2 < iVar1 + -1;
}

/* @k10d playback_viewport_can_step_x_neg @ 0x104bcbec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

bool playback_viewport_can_step_x_neg(int param_1)

{
  return 0 < *(int *)(param_1 + 0x40);
}

/* @k10d playback_viewport_can_step_x_pos @ 0x104bcbfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

bool playback_viewport_can_step_x_pos(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1[0x12];
  iVar1 = return_first_word_1045c514(param_1);
  return iVar2 < iVar1 + -1;
}
