/* ---------------------------------------------------------------------------
 * camera_settings_store.c — CameraSettingsStore (vtable 0x105ab904, 0x358 bytes: 0x344-byte master/working-copy settings store), 71 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "module_settings_mgr_243.h"
#include "mode_state_ctrl_107.h"
#include "object_base.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "camera_settings_store.h"
#include "core_descriptor_ops.h"

/* @k10d camera_settings_store_init @ 0x10484722
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Populates three fields of a struct by calling helper functions and storing their return
 *   values.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to get a pointer, then uses
 *   nv_settings_mgr_get_block0 to initialize field 8. It calls get_sram_address_0x8001dedc to
 *   initialize field 0xc and return_static_data_pointer (using the value from field 8) to
 *   initialize field 0x10. It returns 1 on success. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */
uint32_t camera_settings_store_init(CameraSettingsStore *self)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nv_settings_subsystem_get_instance();
  uVar2 = (uint32_t)nv_settings_mgr_get_block0(*(NvSettingsMgr **)(iVar1 + 4));
  self->nv_block0 = uVar2;
  uVar2 = (uint32_t)get_sram_address_0x8001dedc();
  self->master_buf = (void *)(uintptr_t)uVar2;
  uVar2 = (uint32_t)return_static_data_pointer(self->nv_block0);
  self->defaults_buf = (void *)(uintptr_t)uVar2;
  return 1;
}

/* @k10d camera_settings_store_start @ 0x10484764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t camera_settings_store_start(CameraSettingsStore *self, uint32_t is_non_pentax)

{
  self->is_non_pentax = is_non_pentax;
  settings_refresh_working_copy(self);
  return 1;
}

/* @k10d camera_settings_store_stop @ 0x10484772
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after camera_settings_store_start 0x10484764)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t camera_settings_store_stop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d camera_settings_store_new @ 0x10484774
 * name: verified (structural evidence: heap_alloc(0x358) when NULL; stores vtable 0x105ab904; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab904 (vtable 0x105ab904, 0x358 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x358) when NULL; stores vtable 0x105ab904; returns param_1
 * @end */
CameraSettingsStore *camera_settings_store_new(CameraSettingsStore *self)

{
  if ((self != (CameraSettingsStore *)0x0) ||
     (self = (CameraSettingsStore *)heap_alloc((void *)sizeof(CameraSettingsStore)), self != (CameraSettingsStore *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105ab904/*ROM*/;
    self->is_non_pentax = 0;
    self->nv_block0 = 0;
    self->master_buf = (void *)0x0;
    self->defaults_buf = (void *)0x0;
  }
  return self;
}

/* @k10d camera_settings_store_delete @ 0x104847be
 * name: verified (structural evidence: stores vtable 0x105ab904 to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab904 (vtable 0x105ab904): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab904 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void camera_settings_store_delete(CameraSettingsStore *self, uint flags)

{
  if (self != (CameraSettingsStore *)0x0) {
    self->vtable = 0x105ab904/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d camera_settings_store_is_dirty @ 0x104847f4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with an object sub-pointer and a field value, returning whether the
 *   result is non-zero.
 * summary:
 *   Takes param_1 as an object pointer, extracts a sub-pointer at offset 0x14 and a value
 *   at offset 0xc, and passes them along with constant 0x344 to compare_byte_arrays.
 *   Returns true if the callee returns a non-zero value. The specific role of
 *   compare_byte_arrays and the object layout are unknown.
 * @end */
bool camera_settings_store_is_dirty(CameraSettingsStore *self)

{
  int iVar1;
  
  iVar1 = compare_byte_arrays((char *)self->working_copy, self->master_buf, 0x344);
  return iVar1 != 0;
}

/* @k10d settings_refresh_working_copy @ 0x1048481a
 * name: verified (structural evidence: decomp)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies the 0x344-byte master settings block (*(obj+0xc)) into the working copy at
 *   obj+0x14.
 * summary:
 *   VERIFIED: decomp
 * @end */
void settings_refresh_working_copy(CameraSettingsStore *self)

{
  uint8_t *src_block;
  int idx;
  int remaining;

  src_block = (uint8_t *)self->master_buf;
  remaining = 0x344;
  do {
    idx = remaining + -1;
    self->working_copy[idx] = src_block[idx];
    remaining = idx;
  } while (idx != 0);
  camera_settings_store_apply_brand_overrides(self);
  return;
}

/* @k10d camera_settings_store_apply_brand_overrides @ 0x10484836
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Sends change notifications for specific settings fields when the working copy is
 *   active.
 * summary:
 *   Checks if the object's field at offset 4 is 1. If so, it calls field_setter six times
 *   with specific IDs (0x54, 0x164, 0xb0) for both the working copy (offset 0x14) and the
 *   master copy (offset 0xc). The caller settings_refresh_working_copy suggests this is
 *   part of a settings update workflow.
 * @end */
void camera_settings_store_apply_brand_overrides(CameraSettingsStore *self)

{
  if (self->is_non_pentax == 1) {
    int working_copy_addr = (int)(uintptr_t)self->working_copy;
    int master_addr = (int)(uintptr_t)self->master_buf;
    field_setter(working_copy_addr, 0x54, 1);
    field_setter(master_addr, 0x54, 1);
    field_setter(working_copy_addr, 0x164, 1);
    field_setter(master_addr, 0x164, 1);
    field_setter(working_copy_addr, 0xb0, 1);
    field_setter(master_addr, 0xb0, 1);
  }
  return;
}

/* @k10d camera_settings_store_is_block_valid @ 0x104848ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t camera_settings_store_is_block_valid(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = settings_block_valid((int *)self->working_copy);
  return uVar1;
}

/* @k10d camera_settings_store_is_header_valid @ 0x104848c0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown function at 0x104282d0 with param_1 plus 0x14 as the argument.
 * summary:
 *   The function takes a single pointer-like parameter, adds the offset 0x14 to it, and
 *   passes the result to a function located at 0x104282d0. No other operations or side
 *   effects are visible in the pseudocode. The role of the callee at 0x104282d0 is unknown.
 * @end */
void camera_settings_store_is_header_valid(CameraSettingsStore *self)

{
  FUN_104282d0((int *)self->working_copy);
  return;
}

/* @k10d camera_settings_store_is_footer_valid @ 0x104848d4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x14 of the object passed in param_1.
 * summary:
 *   The function takes a single pointer argument, adds 0x14 to it, and invokes the code
 *   located at that address. It acts as a simple trampoline or indirect call wrapper. No
 *   other operations or side effects are visible in the pseudocode.
 * @end */
void camera_settings_store_is_footer_valid(CameraSettingsStore *self)

{
  FUN_104282e2((int)((int)(uintptr_t)self->working_copy));
  return;
}

/* @k10d camera_settings_store_set_header_magic @ 0x104848e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on two 32-bit fields of a struct passed as the first argument.
 * summary:
 *   The function takes a struct pointer (param_1) and a value (param_2). It calls
 *   write_fill_pattern_word_104282a4 twice: first with the field at offset 0x14 and
 *   param_2, then with the field at offset 0xc and param_2. The role of
 *   write_fill_pattern_word_104282a4 is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */
void camera_settings_store_set_header_magic(CameraSettingsStore *self,int param_2)

{
  write_fill_pattern_word_104282a4((uint32_t *)self->working_copy,param_2);
  write_fill_pattern_word_104282a4((uint32_t *)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_set_footer_magic @ 0x10484910
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on two fields of a struct: one at offset 0x14 and one at offset 0xc.
 * summary:
 *   The function takes a struct pointer (param_1) and a value (param_2). It calls
 *   write_magic_to_offset_0x340 twice: first with the field at offset 0x14, then with the
 *   field at offset 0xc. No other operations are performed.
 * @end */
void camera_settings_store_set_footer_magic(CameraSettingsStore *self,int param_2)

{
  write_magic_to_offset_0x340((int)(uintptr_t)self->working_copy,param_2);
  write_magic_to_offset_0x340((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_set_flash_test_word @ 0x10484938
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on two different fields of a struct passed as the first argument.
 * summary:
 *   The function takes a struct pointer in param_1 and an extra value in param_2. It calls
 *   write_field_at_offset_four_104282f8 twice: first with the address of the field at
 *   offset 0x14, and second with the value stored at offset 0xc and the param_2 argument.
 *   No other operations or side effects are visible.
 * @end */
void camera_settings_store_set_flash_test_word(CameraSettingsStore *self,uint32_t param_2)

{
  write_field_at_offset_four_104282f8((int)(uintptr_t)self->working_copy, (uint32_t)param_2);
  write_field_at_offset_four_104282f8((uint32_t)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_set_init_magic_08 @ 0x10484960
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_set_init_magic_08(CameraSettingsStore *self,int param_2)

{
  init_magic_set_8((int)(uintptr_t)self->working_copy,param_2);
  init_magic_set_8((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d first_run_set_flag_a @ 0x10484988
 * name: verified (structural evidence: decomp: init_magic_set_c(p+0x14, param_2); called with 1 by the Language screen confirm handler 0x103df1d2)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets two magic flag words (0xA55A5AA5 or 0xffffffff) at offsets 0x14 and 0xc of a
 *   struct.
 * summary:
 *   Calls init_magic_set_c twice: once on param_1+0x14 and once on the value stored at
 *   param_1+0xc, passing param_2 as the flag value. The callee writes 0xA55A5AA5 when
 *   param_2 is non-zero, else 0xffffffff. Used by the power-on language screen handler to
 *   mark first-run state.
 * @end */
void first_run_set_flag_a(CameraSettingsStore *self,int param_2)

{
  init_magic_set_c((int)(uintptr_t)self->working_copy,param_2);
  init_magic_set_c((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d first_run_set_flag_b @ 0x104849b0
 * name: verified (structural evidence: decomp: init_magic_set_10(p+0x14, param_2); callers 0x103fc4e6, 0x103dd22e, 0x104d0870)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets (param_2 != 0) or clears first-run flag B (settings block +0x24).
 * summary:
 *   VERIFIED: decomp: init_magic_set_10(p+0x14, param_2); callers 0x103fc4e6, 0x103dd22e,
 *   0x104d0870
 * @end */
void first_run_set_flag_b(CameraSettingsStore *self,int param_2)

{
  init_magic_set_10((int)(uintptr_t)self->working_copy,param_2);
  init_magic_set_10((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_set_init_magic_14 @ 0x104849d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_set_init_magic_14(CameraSettingsStore *self,int param_2)

{
  init_magic_set_14((int)(uintptr_t)self->working_copy,param_2);
  init_magic_set_14((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_set_file_num @ 0x10484a00
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_2 into two fields of a struct pointed to by param_1 via a helper.
 * summary:
 *   Calls write_two_bytes_to_offset_0x18_10428364 twice: first with the address of the
 *   field at offset 0x14 in the param_1 struct, then with the value stored at offset 0xc
 *   (treated as a pointer) as the target. Both calls pass param_2 as the second argument.
 *   The role of write_two_bytes_to_offset_0x18_10428364 is unknown, so the specific data
 *   being written is not determinable.
 * @end */
void camera_settings_store_set_file_num(CameraSettingsStore *self,uint16_t param_2)

{
  write_two_bytes_to_offset_0x18_10428364((int)(uintptr_t)self->working_copy,param_2);
  write_two_bytes_to_offset_0x18_10428364((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_set_slot_field_a @ 0x10484a28
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on two pointers derived from a struct: one at offset 0x14 and one
 *   stored at offset 0xc.
 * summary:
 *   Takes a base pointer (param_1) and two additional arguments, then calls
 *   store_value_at_offset_1042836a twice: first with the address of the field at offset
 *   0x14, and second with the pointer value stored at offset 0xc. The function acts as a
 *   small wrapper that forwards the same two arguments to a callee for two related sub-
 *   objects. No other side effects are visible.
 * @end */
void camera_settings_store_set_slot_field_a(CameraSettingsStore *self,uint32_t param_2,int param_3)

{
  store_value_at_offset_1042836a((int)(uintptr_t)self->working_copy,param_2,param_3);
  store_value_at_offset_1042836a((int)(uintptr_t)self->master_buf,param_2,param_3);
  return;
}

/* @k10d camera_settings_store_set_slot_field_b @ 0x10484a54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on two pointers derived from a struct at offsets 0x14 and 0xc.
 * summary:
 *   The function takes a base pointer in param_1 and forwards param_2 and param_3 to
 *   store_value_at_offset_1042837e twice. The first call uses the pointer at offset 0x14 of
 *   the struct, and the second uses the pointer stored at offset 0xc. It acts as a small
 *   wrapper that applies the same operation to two related sub-objects.
 * @end */
void camera_settings_store_set_slot_field_b(CameraSettingsStore *self,uint32_t param_2,int param_3)

{
  store_value_at_offset_1042837e((int)(uintptr_t)self->working_copy,param_2,param_3);
  store_value_at_offset_1042837e((int)(uintptr_t)self->master_buf,param_2,param_3);
  return;
}

/* @k10d camera_settings_store_set_slot_field_c @ 0x10484a80
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Forwards three arguments to a callee for two object pointers stored in a struct.
 * summary:
 *   The function calls store_value_at_offset_10428394 twice with the same param_2 and
 *   param_3. The first call uses the pointer at offset 0x14 of the struct pointed to by
 *   param_1. The second call dereferences the pointer at offset 0xc of param_1 and passes
 *   that value as the first argument. No other side effects are visible.
 * @end */
void camera_settings_store_set_slot_field_c(CameraSettingsStore *self,uint32_t param_2,int param_3)

{
  store_value_at_offset_10428394((int)(uintptr_t)self->working_copy,param_2,param_3);
  store_value_at_offset_10428394((int)(uintptr_t)self->master_buf,param_2,param_3);
  return;
}

/* @k10d camera_settings_store_set_slot_state @ 0x10484aac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a fixed function pointer at 0x104283aa twice with different argument sets.
 * summary:
 *   The function calls the code at 0x104283aa first with param_1 + 0x14, then again with
 *   the value at param_1 + 0xc, param_2, and param_3. No other operations or side effects
 *   are visible in the pseudocode.
 * @end */
void camera_settings_store_set_slot_state(CameraSettingsStore *self,uint32_t param_2,uint32_t param_3)

{
  FUN_104283aa((int)((int)(uintptr_t)self->working_copy), (uint16_t)(param_2), (int)(param_3));
  FUN_104283aa((int)((uint32_t)(uintptr_t)self->master_buf), (uint16_t)(param_2), (int)(param_3));
  return;
}

/* @k10d camera_settings_store_set_field_1a @ 0x10484ad8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a shared event handler at 0x10428458 twice with derived arguments.
 * summary:
 *   The function calls the code pointer at 0x10428458 first with param_1 + 0x14, then again
 *   with the value stored at param_1 + 0xc and param_2. It is called from
 *   run_mode_event_loop, suggesting it forwards specific event or state parameters to a
 *   common handler. No other callees are identified, and the specific role of the handler
 *   at 0x10428458 is not defined in the provided context.
 * @end */
void camera_settings_store_set_field_1a(CameraSettingsStore *self,uint32_t param_2)

{
  FUN_10428458((int)((int)(uintptr_t)self->working_copy), (uint16_t)(param_2));
  FUN_10428458((int)((uint32_t)(uintptr_t)self->master_buf), (uint16_t)(param_2));
  return;
}

/* @k10d camera_settings_store_set_table38_u16 @ 0x10484b00
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes write_two_byte_field twice with the same arguments, using two different pointer
 *   values derived from param_1.
 * summary:
 *   The function takes a base pointer (param_1) and three additional parameters. It first
 *   calls write_two_byte_field with the address at offset 0x14 of param_1, then calls it
 *   again with the value stored at offset 0xc of param_1. The other three arguments
 *   (param_2, param_3, param_4) are passed unchanged to both calls. No other side effects
 *   or state modifications are visible in this function.
 * @end */
void camera_settings_store_set_table38_u16(CameraSettingsStore *self,int param_2,int param_3,uint16_t param_4)

{
  write_two_byte_field((int)(uintptr_t)self->working_copy,param_2,param_3,param_4);
  write_two_byte_field((int)(uintptr_t)self->master_buf,param_2,param_3,param_4);
  return;
}

/* @k10d camera_settings_store_copy_table38_rows @ 0x10484b30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes copy_words_to_struct_offset_10428474 twice on fields of a struct passed in
 *   param_1.
 * summary:
 *   The function takes a struct pointer in param_1 and calls
 *   copy_words_to_struct_offset_10428474 with param_1+0x14 as the first argument. It then
 *   calls copy_words_to_struct_offset_10428474 again using the value stored at param_1+0xc
 *   as the first argument, passing param_2, param_3, and param_4 as the remaining
 *   arguments. No other operations or side effects are visible in the pseudocode.
 * @end */
void camera_settings_store_copy_table38_rows(CameraSettingsStore *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)
{
  copy_words_to_struct_offset_10428474((int)(uintptr_t)self->working_copy, (uint32_t)param_2, (uint32_t)param_3, (uint32_t)param_4);
  copy_words_to_struct_offset_10428474((uint32_t)(uintptr_t)self->master_buf,param_2,param_3,param_4);
  return;
}

/* @k10d camera_settings_store_set_bank_table_u16 @ 0x10484b60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_u16_to_indexed_table twice, first on param_1+0x14 and then on the pointer
 *   stored at param_1+0xc.
 * summary:
 *   The function takes a struct pointer (param_1) and four additional arguments. It invokes
 *   the callee write_u16_to_indexed_table with the address of the field at offset 0x14 of
 *   param_1, passing the other arguments through. It then reads the pointer stored at
 *   offset 0xc of param_1 and invokes write_u16_to_indexed_table again with that pointer
 *   and the same other arguments. The role of write_u16_to_indexed_table is unknown, so the
 *   specific subsystem is not determinable.
 * @end */
void camera_settings_store_set_bank_table_u16(CameraSettingsStore *self,int param_2,int param_3,uint32_t param_4,int param_5)

{
  uint32_t stk_frame[8];   /* frame slots Ghidra left untyped (stack0xffffffe0..) */
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)((uint8_t *)stk_frame + 0x0);
  write_u16_to_indexed_table((int)(uintptr_t)self->working_copy,param_2,param_3,((uint16_t)param_4),param_5);
  iVar1 = (int)(uintptr_t)self->master_buf;
  *piVar2 = param_5;
  write_u16_to_indexed_table(iVar1,param_2,param_3,((uint16_t)param_4),*piVar2);
  return;
}

/* @k10d camera_settings_store_copy_bank_table_rows @ 0x10484ba2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls copy_words_to_struct_offset_10428576 twice with the same four parameters, using
 *   param_1+0x14 and the value at param_1+0xc as the first argument.
 * summary:
 *   The function forwards param_2 through param_5 to copy_words_to_struct_offset_10428576.
 *   The first call uses param_1 + 0x14 as the first argument. It then reads the integer at
 *   param_1 + 0xc and makes a second call to copy_words_to_struct_offset_10428576 using
 *   that value as the first argument and param_5 as the last argument. No other side
 *   effects are visible in the pseudocode.
 * @end */
void camera_settings_store_copy_bank_table_rows(CameraSettingsStore *self,int param_2,int param_3,int param_4,int param_5)

{
  uint32_t stk_frame[8];   /* frame slots Ghidra left untyped (stack0xffffffe0..) */
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)((uint8_t *)stk_frame + 0x0);
  copy_words_to_struct_offset_10428576((int)(uintptr_t)self->working_copy,param_2,param_3,param_4,param_5);
  iVar1 = (int)(uintptr_t)self->master_buf;
  *piVar2 = param_5;
  copy_words_to_struct_offset_10428576(iVar1,param_2,param_3,param_4,*piVar2);
  return;
}

/* @k10d setting_set @ 0x10484be4
 * name: verified (structural evidence: decomp: field_setter on obj+0x14 and *(obj+0xc); emulator: language OK writes 0xa9 -> +0x141)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes a value to two fields of a struct via a helper function.
 * summary:
 *   The function calls field_setter twice. The first call targets the field at offset 0x14
 *   of the struct pointed to by param_1. The second call targets the field at the address
 *   stored in the field at offset 0xc of the struct. Both calls pass param_2 and param_3 as
 *   the second and third arguments respectively.
 * @end */
void setting_set(CameraSettingsStore *self,int param_2,uint32_t param_3)

{
  field_setter((int)(uintptr_t)self->working_copy,param_2,(uint8_t)param_3);
  field_setter((int)(uintptr_t)self->master_buf,param_2,(uint8_t)param_3);
  return;
}

/* @k10d camera_settings_store_copy_raw_bytes @ 0x10484c10
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes copy_bytes_to_offset_0x98 on two fields of a struct passed in param_1.
 * summary:
 *   The function takes a pointer in param_1 and calls copy_bytes_to_offset_0x98 twice:
 *   first with param_1+0x14, then with the value stored at param_1+0xc plus param_2 and
 *   param_3. No other operations or side effects are visible. The role of
 *   copy_bytes_to_offset_0x98 is unknown, so the subsystem cannot be determined.
 * @end */
void camera_settings_store_copy_raw_bytes(CameraSettingsStore *self,uint32_t param_2,uint32_t param_3)
{
  copy_bytes_to_offset_0x98((int)(uintptr_t)self->working_copy, (uint32_t)param_2, (uint32_t)param_3);
  copy_bytes_to_offset_0x98((uint32_t)(uintptr_t)self->master_buf,param_2,param_3);
  return;
}

/* @k10d camera_settings_store_set_bank_setting_checked @ 0x10484c3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_set_bank_setting_checked(CameraSettingsStore *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  FUN_104289aa((int)((int)(uintptr_t)self->working_copy), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  FUN_104289aa((int)((uint32_t)(uintptr_t)self->master_buf), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  return;
}

/* @k10d camera_settings_store_copy_bank_bytes_a @ 0x10484c6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on two pointer values derived from a struct at param_1.
 * summary:
 *   The function takes a struct pointer in param_1 and calls
 *   copy_bytes_to_struct_offset_10428a0e twice with the same param_2, param_3, and param_4.
 *   The first call uses the value at offset 0x14 of the struct, and the second call uses
 *   the value at offset 0xc. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */
void camera_settings_store_copy_bank_bytes_a(CameraSettingsStore *self,int param_2,void *param_3,int param_4)

{
  copy_bytes_to_struct_offset_10428a0e((int)(uintptr_t)self->working_copy,param_2,(int)param_3,param_4);
  copy_bytes_to_struct_offset_10428a0e((int)(uintptr_t)self->master_buf,param_2,(int)param_3,param_4);
  return;
}

/* @k10d camera_settings_store_set_bank_setting @ 0x10484c9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_set_bank_setting(CameraSettingsStore *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  FUN_10428b2c((int)((int)(uintptr_t)self->working_copy), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  FUN_10428b2c((int)((uint32_t)(uintptr_t)self->master_buf), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  return;
}

/* @k10d camera_settings_store_copy_bank_bytes_b @ 0x10484ccc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on a field at offset 0x14 and a pointer stored at offset 0xc of the
 *   first argument.
 * summary:
 *   The function takes a struct pointer (param_1) and forwards param_2, param_3, param_4 to
 *   copy_bytes_to_struct_offset_10428b80 twice: first with the value at param_1+0x14, then
 *   with the pointer dereferenced from param_1+0xc. No other side effects are visible. The
 *   role of copy_bytes_to_struct_offset_10428b80 is unknown, so the camera subsystem cannot
 *   be determined.
 * @end */
void camera_settings_store_copy_bank_bytes_b(CameraSettingsStore *self,void *param_2,int param_3,int param_4)

{
  copy_bytes_to_struct_offset_10428b80((int)(uintptr_t)self->working_copy,param_2,param_3,param_4);
  copy_bytes_to_struct_offset_10428b80((int)(uintptr_t)self->master_buf,param_2,param_3,param_4);
  return;
}

/* @k10d camera_settings_store_get_flash_test_word @ 0x10484cfc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x14 to get_field_at_offset_four_104282fe and returns.
 * summary:
 *   Single-statement wrapper that dereferences the field at offset 0x14 of the object
 *   pointed to by param_1 and forwards it as the sole argument to
 *   get_field_at_offset_four_104282fe. No other side effects, no flags touched, no camera
 *   subsystem indicated by the available information.
 * @end */
void camera_settings_store_get_flash_test_word(CameraSettingsStore *self)

{
  get_field_at_offset_four_104282fe((int)(uintptr_t)self->working_copy);
  return;
}

/* @k10d camera_settings_store_is_init_magic_08 @ 0x10484d10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t camera_settings_store_is_init_magic_08(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = is_init_magic_8((int)(uintptr_t)self->working_copy);
  return uVar1;
}

/* @k10d first_run_flag_a_done @ 0x10484d24
 * name: verified (structural evidence: decomp: is_init_magic_c(p+0x14); only setter path first_run_set_flag_a is called from the Language screen's confirm handler 0x103df1d2 (event 0x11))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   True when first-run flag A (settings block +0x20 == 0xA55A5AA5) is set; set when the
 *   power-on Language screen is confirmed.
 * summary:
 *   VERIFIED: decomp: is_init_magic_c(p+0x14); only setter path first_run_set_flag_a is
 *   called from the Language screen's confirm handler 0x103df1d2 (event 0x11)
 * @end */
uint32_t first_run_flag_a_done(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = is_init_magic_c((int)(uintptr_t)self->working_copy);
  return uVar1;
}

/* @k10d first_run_flag_b_done @ 0x10484d38
 * name: verified (structural evidence: decomp: is_init_magic_10(p+0x14); readers screen_launch_by_id, 0x10434090)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   True when first-run flag B (settings block +0x24 == 0xA55A5AA5) is set; while clear,
 *   power-on shows the second first-run screen (0x103db21e, which the Language screen
 *   chains to).
 * summary:
 *   VERIFIED: decomp: is_init_magic_10(p+0x14); readers screen_launch_by_id, 0x10434090
 * @end */
uint32_t first_run_flag_b_done(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = is_init_magic_10((int)(uintptr_t)self->working_copy);
  return uVar1;
}

/* @k10d camera_settings_store_is_init_magic_14 @ 0x10484d4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t camera_settings_store_is_init_magic_14(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = is_init_magic_14((int)(uintptr_t)self->working_copy);
  return uVar1;
}

/* @k10d camera_settings_store_get_file_num @ 0x10484d60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t camera_settings_store_get_file_num(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = read_offset_0x18_field((int)(uintptr_t)self->working_copy);
  return uVar1;
}

/* @k10d camera_settings_store_get_slot_field_a @ 0x10484d74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_field_by_index with param_1 plus 0x14 and param_2, returning its result.
 * summary:
 *   A thin wrapper that forwards two arguments to get_field_by_index, adding 0x14 to the
 *   first argument before the call. The return value of the callee is passed back
 *   unchanged. No other side effects are visible in this function.
 * @end */
uint32_t camera_settings_store_get_slot_field_a(CameraSettingsStore *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_field_by_index((int)(uintptr_t)self->working_copy,param_2);
  return uVar1;
}

/* @k10d camera_settings_store_get_slot_field_b @ 0x10484d88
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_field_by_flag_10428420 with param_1 plus 0x14 as the first argument and
 *   returns its result.
 * summary:
 *   A one-line wrapper that forwards param_2 unchanged and passes param_1+0x14 to
 *   get_field_by_flag_10428420, returning the callee's value in r4. No other side effects
 *   or globals are touched. The role of get_field_by_flag_10428420 is unknown, so the
 *   subsystem cannot be inferred.
 * @end */
uint32_t camera_settings_store_get_slot_field_b(CameraSettingsStore *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_field_by_flag_10428420((int)(uintptr_t)self->working_copy,param_2);
  return uVar1;
}

/* @k10d camera_settings_store_get_slot_field_c @ 0x10484d9c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_field_by_flag_10428436 with param_1 plus 0x14 as the first argument and
 *   returns its result.
 * summary:
 *   A one-line wrapper that forwards param_2 unchanged and passes param_1 + 0x14 to
 *   get_field_by_flag_10428436, returning the callee's return value in r4. No other side
 *   effects or globals are touched. The role of get_field_by_flag_10428436 is unknown, so
 *   the subsystem cannot be inferred.
 * @end */
uint32_t camera_settings_store_get_slot_field_c(CameraSettingsStore *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_field_by_flag_10428436((int)(uintptr_t)self->working_copy,param_2);
  return uVar1;
}

/* @k10d camera_settings_store_get_slot_state @ 0x10484db0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of an object by passing a pointer offset by 0x14 to a fixed code
 *   address.
 * summary:
 *   The function takes a single parameter and passes param_1 + 0x14 to the function at
 *   0x1042844c. This matches the Cfront virtual call idiom where the offset 0x14
 *   corresponds to virtual slot 2. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */
uint32_t camera_settings_store_get_slot_state(CameraSettingsStore *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = FUN_1042844c((int)((int)(uintptr_t)self->working_copy), param_2);
  return uVar1;
}

/* @k10d camera_settings_store_get_field_1a @ 0x10484dc4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Indirectly calls a function pointer stored at offset 0x14 of the object pointed to by
 *   param_1.
 * summary:
 *   The function takes a pointer (param_1), adds 0x14 to it, dereferences the result to get
 *   a code pointer, and calls that function with the original pointer as an argument. It
 *   returns the result of that indirect call. This is a standard virtual dispatch or
 *   callback invocation pattern.
 * @end */
uint32_t camera_settings_store_get_field_1a(CameraSettingsStore *self)

{
  uint32_t uVar1;
  
  uVar1 = FUN_1042845e((int)((int)(uintptr_t)self->working_copy));
  return uVar1;
}

/* @k10d camera_settings_store_get_table38_u16 @ 0x10484dd8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer located at offset 0x14 of the object passed in param_1 with
 *   the given arguments.
 * summary:
 *   This function acts as a simple wrapper or thunk. It takes an object pointer, adds 0x14
 *   to it to access a specific member (likely a function pointer or method), and calls the
 *   function at that address with param_2 and param_3. It returns the result of that call.
 *   The specific role of the method at offset 0x14 is unknown because the callee
 *   read_two_byte_from_struct is not named and the object structure is not defined.
 * @end */
uint16_t camera_settings_store_get_table38_u16(CameraSettingsStore *self,int param_2,int param_3)

{
  uint16_t uVar1;
  
  uVar1 = read_two_byte_from_struct((int)(uintptr_t)self->working_copy,param_2,param_3);
  return uVar1;
}

/* @k10d camera_settings_store_read_table38_rows @ 0x10484dec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a function at 0x104284dc with the first argument plus 0x14.
 * summary:
 *   The function takes a single integer parameter and immediately invokes an indirect
 *   function pointer located at 0x104284dc. The argument passed to the callee is the input
 *   parameter incremented by 0x14. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */
void camera_settings_store_read_table38_rows(CameraSettingsStore *self,int param_2,int param_3,int param_4)

{
  FUN_104284dc((int)((int)(uintptr_t)self->working_copy),param_2,param_3,param_4);
  return;
}

/* @k10d camera_settings_store_get_table38_row_ptr @ 0x10484e00
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls compute_struct_offset_10428532 with param_1+0x14 and in_r5, returning its result.
 * summary:
 *   A one-line wrapper that forwards two arguments (param_1 plus a 0x14 offset and the
 *   in_r5 register) to compute_struct_offset_10428532 and returns its return value
 *   unchanged. No local state is modified and no other side effects are visible. The role
 *   of compute_struct_offset_10428532 is unknown, so the subsystem cannot be inferred.
 * @end */
int camera_settings_store_get_table38_row_ptr(CameraSettingsStore *self,int param_2)

{
  int iVar1;
  
  iVar1 = compute_struct_offset_10428532((int)(uintptr_t)self->working_copy,param_2);
  return iVar1;
}

/* @k10d camera_settings_store_get_table38_row_ptr_alt @ 0x10484e14
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with a pointer offset by 0x14 from the first argument and the
 *   second argument.
 * summary:
 *   The function takes two integer parameters. It adds 0x14 to param_1 to form a new
 *   pointer and passes it along with param_2 to the callee
 *   compute_struct_field_offset_1042853e. It then returns void. The specific role of the
 *   callee is unknown, so the behavior is described mechanically as a wrapper that adjusts
 *   the first argument before delegating.
 * @end */
void camera_settings_store_get_table38_row_ptr_alt(CameraSettingsStore *self,int param_2)

{
  compute_struct_field_offset_1042853e((char *)self->working_copy,param_2);
  return;
}

/* @k10d camera_settings_store_get_bank_table_u16 @ 0x10484e28
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Forwards four arguments to read_structured_field, adding 0x14 to the first pointer
 *   argument.
 * summary:
 *   This is a thin wrapper that takes a void pointer and three integers, adds 0x14 to the
 *   pointer, and passes all four values to read_structured_field. It returns the 16-bit
 *   result from the callee directly. The specific role of read_structured_field is unknown,
 *   so the camera subsystem cannot be determined.
 * @end */
uint16_t camera_settings_store_get_bank_table_u16(CameraSettingsStore *self,int param_2,int param_3,int param_4)

{
  uint16_t uVar1;
  
  uVar1 = read_structured_field((int)(uintptr_t)self->working_copy,param_2,param_3,param_4);
  return uVar1;
}

/* @k10d camera_settings_store_read_bank_table_rows @ 0x10484e3c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the first argument offset by 0x14 and passes the remaining four
 *   parameters unchanged.
 * summary:
 *   The function is a thin wrapper that computes param_1 + 0x14 and forwards it along with
 *   param_2 through param_5 to copy_structured_field_array. It performs no other
 *   operations, side effects, or state modifications. The role of
 *   copy_structured_field_array is unknown, so the camera subsystem cannot be determined.
 * @end */
void camera_settings_store_read_bank_table_rows(CameraSettingsStore *self,int param_2,void *param_3,int param_4,int param_5)

{
  copy_structured_field_array((char *)self->working_copy,param_2,param_3,param_4,param_5);
  return;
}

/* @k10d camera_settings_store_get_bank_table_ptr @ 0x10484e58
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single function pointer at 0x104288bc with param_1 plus 0x14 as the argument.
 * summary:
 *   The function performs a single indirect call through the code pointer at 0x104288bc,
 *   passing the first argument incremented by 0x14. No other operations, memory accesses,
 *   or side effects are visible in the pseudocode. The target of the indirect call is
 *   unknown, so the specific subsystem role cannot be determined.
 * @end */
void camera_settings_store_get_bank_table_ptr(CameraSettingsStore *self,int param_2,int param_3)

{
  FUN_104288bc((int)((int)(uintptr_t)self->working_copy), param_2, param_3);
  return;
}

/* @k10d camera_settings_store_get_bank_table_ptr_alt @ 0x10484e6c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Passes three parameters to a helper, offsetting the first by 0x14.
 * summary:
 *   The function takes three integer parameters and immediately forwards them to
 *   compute_struct_field_offset_104288de. The first parameter is adjusted by adding 0x14
 *   before being passed, while the second and third parameters are passed unchanged. No
 *   other operations or side effects are visible in this function.
 * @end */
void camera_settings_store_get_bank_table_ptr_alt(CameraSettingsStore *self,int param_2,int param_3)

{
  compute_struct_field_offset_104288de((char *)self->working_copy,param_2,param_3);
  return;
}

/* @k10d setting_get @ 0x10484e80
 * name: verified (structural evidence: decomp; setting 0xa9 = UI language (0 English, 1 French, ...))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads setting param_2 from the working copy (ids 0xb0-0x127 through per-mode sub-
 *   blocks).
 * summary:
 *   VERIFIED: decomp; setting 0xa9 = UI language (0 English, 1 French, ...)
 * @end */
uint32_t setting_get(CameraSettingsStore *self,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((param_2 < 0xb0) || (0xd7 < param_2)) {
    if ((param_2 < 0xd8) || (0xff < param_2)) {
      if ((param_2 < 0x100) || (0x127 < param_2)) {
        iVar1 = (int)(uintptr_t)self->working_copy;
        goto LAB_10484f04;
      }
      iVar1 = read_byte_from_offset((int)(uintptr_t)self->working_copy,0x100);
    }
    else {
      iVar1 = read_byte_from_offset((int)(uintptr_t)self->working_copy,0xd8);
    }
  }
  else {
    iVar1 = read_byte_from_offset((int)(uintptr_t)self->working_copy,0xb0);
  }
  if (iVar1 == 0) {
    iVar1 = (int)(uintptr_t)self->defaults_buf;
  }
  else {
    iVar1 = (int)(uintptr_t)self->working_copy;
  }
LAB_10484f04:
  uVar2 = read_byte_from_offset(iVar1,param_2);
  return uVar2;
}

/* @k10d camera_settings_store_read_raw_bytes @ 0x10484f14
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer stored at offset 0x14 of the object passed in param_1.
 * summary:
 *   The function takes a single pointer argument and dereferences a code pointer located at
 *   offset 0x14 within that object. It then calls that function, passing the address of the
 *   field at offset 0x14 as the argument. No other operations or side effects are visible
 *   in the pseudocode.
 * @end */
void camera_settings_store_read_raw_bytes(CameraSettingsStore *self,int param_2,int param_3)

{
  FUN_10428d0e((int)((int)(uintptr_t)self->working_copy),param_2,param_3);
  return;
}

/* @k10d camera_settings_store_get_raw_bytes_ptr @ 0x10484f28
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer stored at a fixed address, passing a pointer offset by 0x14
 *   from the input argument.
 * summary:
 *   The function takes a single integer parameter and calls the function pointer located at
 *   0x10428d54. It passes the value of param_1 plus 0x14 as the argument to that callee. No
 *   other operations or side effects are visible in the pseudocode.
 * @end */
void camera_settings_store_get_raw_bytes_ptr(CameraSettingsStore *self)

{
  FUN_10428d54((int)((int)(uintptr_t)self->working_copy));
  return;
}

/* @k10d camera_settings_store_get_raw_bytes_ptr_alt @ 0x10484f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_get_raw_bytes_ptr_alt(CameraSettingsStore *self)

{
  add_offset_to_pointer_10428d5c((char *)self->working_copy);
  return;
}

/* @k10d camera_settings_store_get_setting_by_bank @ 0x10484f50
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a memory buffer of a size determined by the mode parameter and a base offset.
 * summary:
 *   The function selects a base size (0xb0, 0xd8, or 0x100) based on param_3 and adds
 *   param_2 (after validation and offset adjustment) to determine the final allocation
 *   size. It calls read_byte_from_offset with a pointer derived from param_1 and the
 *   calculated size. If the first allocation attempt fails, it retries using a pointer
 *   stored at param_1 + 0x10.
 * @end */
uint32_t camera_settings_store_get_setting_by_bank(CameraSettingsStore *self,int param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  if (param_3 == 0) {
    iVar3 = (int)(uintptr_t)self->working_copy;
    iVar1 = read_byte_from_offset(iVar3,0xb0);
    if (iVar1 == 0) {
      iVar3 = (int)(uintptr_t)self->defaults_buf;
    }
  }
  else if (param_3 == 1) {
    if ((param_2 < 0xb0) || (0xd7 < param_2)) {
      return 0;
    }
    iVar3 = (int)(uintptr_t)self->working_copy;
    iVar1 = read_byte_from_offset(iVar3,0xd8);
    param_2 = param_2 + 0x28;
    if (iVar1 == 0) {
      iVar3 = (int)(uintptr_t)self->defaults_buf;
    }
  }
  else {
    if (param_3 != 2) {
      return 0;
    }
    if (param_2 < 0xb0) {
      return 0;
    }
    if (0xd7 < param_2) {
      return 0;
    }
    iVar3 = (int)(uintptr_t)self->working_copy;
    iVar1 = read_byte_from_offset(iVar3,0x100);
    param_2 = param_2 + 0x50;
    if (iVar1 == 0) {
      iVar3 = (int)(uintptr_t)self->defaults_buf;
    }
  }
  uVar2 = read_byte_from_offset(iVar3,param_2);
  return uVar2;
}

/* @k10d camera_settings_store_read_bank_bytes_a @ 0x10484ff2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Passes four parameters to a helper, offsetting the first by 0x14.
 * summary:
 *   The function takes four parameters and immediately calls copy_channel_bytes_from_struct
 *   with the first parameter offset by 0x14 (param_1 + 0x14) and the remaining three
 *   parameters unchanged. It acts as a thin wrapper or thunk that adjusts the first
 *   argument before delegating to the callee. No other operations or side effects are
 *   visible in this function.
 * @end */
void camera_settings_store_read_bank_bytes_a(CameraSettingsStore *self,void *param_2,int param_3,int param_4)

{
  copy_channel_bytes_from_struct((char *)self->working_copy,param_2,param_3,param_4);
  return;
}

/* @k10d camera_settings_store_get_bank_byte @ 0x10485006
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer stored at a fixed address, passing a pointer to a field 0x14
 *   bytes into the input object.
 * summary:
 *   The function takes a single pointer argument and calls the code located at 0x10428ee4.
 *   It passes the address of the field at offset 0x14 within the object pointed to by
 *   param_1. No other operations or side effects are visible in the pseudocode.
 * @end */
void camera_settings_store_get_bank_byte(CameraSettingsStore *self,int param_2,int param_3)

{
  FUN_10428ee4((int)((int)(uintptr_t)self->working_copy), param_2, param_3);
  return;
}

/* @k10d camera_settings_store_read_bank_bytes_b @ 0x1048501a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a pointer offset by 0x14 from the first argument, passing the
 *   remaining parameters unchanged.
 * summary:
 *   The function takes four parameters and immediately forwards them to
 *   copy_rgb_triplets_from_struct, adjusting the first argument by adding 0x14 to form a
 *   pointer into a structure. It acts as a thin wrapper or thunk that targets a specific
 *   field within the object pointed to by param_1. No other operations, side effects, or
 *   state changes are visible in this function itself.
 * @end */
void camera_settings_store_read_bank_bytes_b(CameraSettingsStore *self,void *param_2,int param_3,int param_4)

{
  copy_rgb_triplets_from_struct((char *)self->working_copy,param_2,param_3,param_4);
  return;
}

/* @k10d camera_settings_store_reset_defaults_all @ 0x1048502e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes an unknown handler on a field at offset 8, then refreshes the working copy of
 *   the settings block.
 * summary:
 *   Takes a settings object pointer, calls write_four_values_to_sram with the value at
 *   offset 8 (role unknown), and then calls settings_refresh_working_copy to copy the
 *   master settings block into the working copy at offset 0x14. The first callee's purpose
 *   is not established, so the overall role is partially unclear.
 * @end */
void camera_settings_store_reset_defaults_all(CameraSettingsStore *self)

{
  write_four_values_to_sram(self->nv_block0);
  settings_refresh_working_copy(self);
  return;
}

/* @k10d camera_settings_store_reset_defaults_bank @ 0x10485050
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes a new value into a settings field at offset 8 of the object, then refreshes the
 *   working copy.
 * summary:
 *   Takes an object pointer and a value, passes the field at offset 8 and the value to
 *   initialize_sram_block_10429a28 (likely a setter), then calls
 *   settings_refresh_working_copy to propagate the change. The specific setting being
 *   modified is not identifiable from the pseudocode alone.
 * @end */
void camera_settings_store_reset_defaults_bank(CameraSettingsStore *self,uint32_t param_2)

{
  initialize_sram_block_10429a28(self->nv_block0,param_2);
  settings_refresh_working_copy(self);
  return;
}

/* @k10d camera_settings_store_reset_defaults_user_mode @ 0x10485072
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes a new value into a settings field at offset 8 and refreshes the working copy.
 * summary:
 *   Calls write_three_word_buffer to store param_2 into the field at param_1+8, then
 *   invokes settings_refresh_working_copy to propagate the change to the 0x344-byte working
 *   copy. The specific setting being modified is not identifiable from the pseudocode
 *   alone.
 * @end */
void camera_settings_store_reset_defaults_user_mode(CameraSettingsStore *self,uint32_t param_2)

{
  write_three_word_buffer(self->nv_block0,param_2);
  settings_refresh_working_copy(self);
  return;
}

/* @k10d camera_settings_store_copy_working_copy @ 0x10485094
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_copy_working_copy(CameraSettingsStore *self, int param_2)

{
  int iVar1;
  
  iVar1 = 0x344;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_2) = self->working_copy[iVar1];
  } while (iVar1 != 0);
  return;
}

/* @k10d camera_settings_store_export_master_blocks @ 0x104850a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0xc of param_1 and passes it with param_2 to
 *   copy_structured_data_to_buffer.
 * summary:
 *   This is a one-line wrapper that dereferences the integer at param_1+0xc and forwards it
 *   as the first argument to copy_structured_data_to_buffer along with param_2. No other
 *   side effects or state changes are visible. The caller is dispatch_settings_command.
 * @end */
void camera_settings_store_export_master_blocks(CameraSettingsStore *self,int *param_2)

{
  copy_structured_data_to_buffer((int)(uintptr_t)self->master_buf,param_2);
  return;
}

/* @k10d camera_settings_store_import_master_blocks @ 0x104850b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 4-byte field at offset 0xc of param_1 and passes it with param_2 to a helper,
 *   returning the result.
 * summary:
 *   This is a thin wrapper that dereferences the integer at param_1+0xc and forwards it as
 *   the first argument to copy_structured_data_blocks along with param_2. It returns the
 *   callee's return value unchanged. No other side effects or globals are touched.
 * @end */
uint32_t camera_settings_store_import_master_blocks(CameraSettingsStore *self,int *param_2)

{
  uint32_t uVar1;
  
  uVar1 = copy_structured_data_blocks((int)(uintptr_t)self->master_buf,param_2);
  return uVar1;
}

/* @k10d camera_settings_store_copy_bank_to_buf @ 0x104850ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_copy_bank_to_buf(CameraSettingsStore *self,int param_2,int param_3)

{
  FUN_10429806((int)((uint32_t)(uintptr_t)self->master_buf),param_2,param_3);
  return;
}

/* @k10d camera_settings_store_copy_buf_to_bank @ 0x104850dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_copy_buf_to_bank(CameraSettingsStore *self,int param_2,int param_3)

{
  FUN_1042984e((int)((uint32_t)(uintptr_t)self->master_buf),param_2,param_3);
  return;
}

/* @k10d camera_settings_store_reset_setting_default @ 0x104850ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void camera_settings_store_reset_setting_default(CameraSettingsStore *self, uint32_t param_2)

{
  call_two_helpers_with_param_10429b46(self->nv_block0,param_2);
  settings_refresh_working_copy(self);
  return;
}

/* @k10d camera_settings_store_sync_fields_to_master @ 0x10485110
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes copy_struct_fields_to_buffer_10429056 twice on fields of the object pointed to
 *   by param_1.
 * summary:
 *   The function takes an object pointer in param_1 and calls
 *   copy_struct_fields_to_buffer_10429056 with param_1+0x14, then calls it again with the
 *   value stored at param_1+0xc and param_2. No other operations or side effects are
 *   visible in the pseudocode.
 * @end */
void camera_settings_store_sync_fields_to_master(CameraSettingsStore *self,uint32_t param_2)

{
  copy_struct_fields_to_buffer_10429056((int)(uintptr_t)self->working_copy, (uint32_t)param_2);
  copy_struct_fields_to_buffer_10429056((uint32_t)(uintptr_t)self->master_buf,param_2);
  return;
}
