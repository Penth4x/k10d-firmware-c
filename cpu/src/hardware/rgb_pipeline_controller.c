/*
 * RgbPipelineController (cls_105d4d68, 0x44 bytes) — Phase A verbatim consolidation.
 * Consolidated verbatim from cpu/src/265_settings_context_manager/ (6 functions).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "service_registry.h"

/* @k10d cls_105d4d68_new @ 0x10501a5c
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105d4d68; returns param_1)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d4d68 (vtable 0x105d4d68, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105d4d68; returns param_1
 * @end */

uint32_t * cls_105d4d68_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x44), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)((param_1 + 1)));
    *param_1 = 0x105d4d68/*ROM*/;
    param_1[1] = 0x105d4d98/*ROM*/;
    *(uint8_t *)(param_1 + 3) = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
  }
  return param_1;
}

/* @k10d cls_105d4d68_delete @ 0x10501ae2
 * name: verified (structural evidence: stores vtable 0x105d4d68 to *this; heap_free(this) under (param_2 & 1))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d4d68 (vtable 0x105d4d68): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d4d68 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d4d68_delete(cls_105d4d68 *param_1,uint param_2)

{
  if (param_1 != (cls_105d4d68 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d4d68/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d4d98/*ROM*/);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_struct_field_offsets @ 0x10501b30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Populates a series of pointer fields in a struct with offsets relative to a base
 *   address obtained from a helper function.
 * summary:
 *   The function calls get_or_init_sram_buffer_104277bc to get a base pointer and
 *   read_table_entry_field to derive an initial value. It then writes this value and a
 *   series of calculated offsets (0x10, 0x14, 0x30, etc.) into consecutive 4-byte fields of
 *   the object pointed to by param_1, starting at offset 0x14. This appears to be an
 *   initialization routine for a data structure containing multiple pointers or indices.
 * @end */

uint32_t initialize_struct_field_offsets(cls_105d4d68 *param_1)

{
  void *pvVar1;
  int iVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  iVar2 = service_registry_lookup(pvVar1,0xc1);
  param_1->field_0x14 = iVar2;
  param_1->field_0x18 = iVar2 + 0x10;
  param_1->field_0x1c = param_1->field_0x14 + 0x14;
  param_1->field_0x20 = param_1->field_0x14 + 0x30;
  param_1->field_0x24 = param_1->field_0x14 + 0x4c;
  param_1->field_0x28 = param_1->field_0x14 + 0x68;
  param_1->field_0x2c = param_1->field_0x14 + 0x6c;
  param_1->field_0x30 = param_1->field_0x14 + 0x70;
  param_1->field_0x34 = param_1->field_0x14 + 0x74;
  param_1->field_0x38 = param_1->field_0x14 + 0x78;
  param_1->field_0x3c = param_1->field_0x14 + 0x7c;
  param_1->field_0x40 = param_1->field_0x14 + 0x80;
  return 1;
}

/* @k10d reset_rgb_pipeline_channels @ 0x10501bd4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Resets and re-initializes the three image-pipeline channel objects (R/G/B) to full-
 *   scale 14-bit saturation.
 * summary:
 *   Iterates over three channel pointers stored at offsets 0x1c, 0x20, and 0x24 of the
 *   object. For each, it calls a series of reset functions (set_flag_bit_8_in_object_field,
 *   write_masked_word_to_object_offset_10456320, etc.) and finally sets the 14-bit
 *   saturation to 0x3fff (full scale) via set_channel_saturation_14bit. It also checks and
 *   clears some state via test_high_bit_of_first_word and a direct call to 0x1045453e. The
 *   function returns 1 on success.
 * @end */

uint32_t reset_rgb_pipeline_channels(cls_105d4d68 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = test_high_bit_of_first_word((uint32_t *)(param_1->field_0x20));
  if (iVar1 != 0) {
    set_bit15_of_first_word((uint32_t *)(param_1->field_0x20),0);
  }
  iVar1 = test_high_bit_of_first_word((uint32_t *)(param_1->field_0x24));
  if (iVar1 != 0) {
    set_bit15_of_first_word((uint32_t *)(param_1->field_0x24),0);
  }
  set_flag_bit_8_in_object_field((int *)(param_1->field_0x1c),(int)(0));
  set_flag_bit_8_in_object_field((int *)(param_1->field_0x20),(int)(0));
  set_flag_bit_8_in_object_field((int *)(param_1->field_0x24),(int)(0));
  iVar3 = param_1->field_0x1c + 0x14;
  iVar2 = param_1->field_0x20 + 0x14;
  iVar1 = param_1->field_0x24 + 0x14;
  write_masked_word_to_object_offset_10456320((int *)(iVar3),(ushort)(0));
  write_masked_field_to_object_1045633e((int *)(iVar3),(ushort)(0));
  write_masked_word_to_object_offset_10456320((int *)(iVar2),(ushort)(0));
  write_masked_field_to_object_1045633e((int *)(iVar2),(ushort)(0));
  write_masked_word_to_object_offset_10456320((int *)(iVar1),(ushort)(0));
  write_masked_field_to_object_1045633e((int *)(iVar1),(ushort)(0));
  write_masked_word_to_object_offset_1045635c((int *)(iVar3),(ushort)(0));
  write_masked_field_to_object_1045637a((int *)(iVar3),(ushort)(0));
  write_masked_word_to_object_offset_1045635c((int *)(iVar2),(ushort)(0));
  write_masked_field_to_object_1045637a((int *)(iVar2),(ushort)(0));
  write_masked_word_to_object_offset_1045635c((int *)(iVar1),(ushort)(0));
  write_masked_field_to_object_1045637a((int *)(iVar1),(ushort)(0));
  write_masked_word_to_object_offset_10456398((int *)(iVar3),(ushort)(0));
  write_masked_word_to_object_offset_104563b6((int *)(iVar3),(ushort)(0));
  write_masked_word_to_object_offset_10456398((int *)(iVar2),(ushort)(0));
  write_masked_word_to_object_offset_104563b6((int *)(iVar2),(ushort)(0));
  write_masked_word_to_object_offset_10456398((int *)(iVar1),(ushort)(0));
  write_masked_word_to_object_offset_104563b6((int *)(iVar1),(ushort)(0));
  set_flag_bit3_in_object_field((int *)(param_1->field_0x1c),(int)(0));
  set_object_flag_bit2_10454a2c((int *)(param_1->field_0x1c),(int)(0));
  set_object_flag_bit1((int *)(param_1->field_0x1c),(int)(0));
  set_object_flag_bit0((int *)(param_1->field_0x1c),(int)(0));
  update_14bit_saturation_field((int *)(param_1->field_0x1c),(ushort)(0x3fff));
  set_flag_bit3_in_object_field((int *)(param_1->field_0x20),(int)(0));
  set_object_flag_bit2_10454a2c((int *)(param_1->field_0x20),(int)(0));
  set_object_flag_bit1((int *)(param_1->field_0x20),(int)(0));
  set_object_flag_bit0((int *)(param_1->field_0x20),(int)(0));
  update_14bit_saturation_field((int *)(param_1->field_0x20),(ushort)(0x3fff));
  set_flag_bit3_in_object_field((int *)(param_1->field_0x24),(int)(0));
  set_object_flag_bit2_10454a2c((int *)(param_1->field_0x24),(int)(0));
  set_object_flag_bit1((int *)(param_1->field_0x24),(int)(0));
  set_object_flag_bit0((int *)(param_1->field_0x24),(int)(0));
  update_14bit_saturation_field((int *)(param_1->field_0x24),(ushort)(0x3fff));
  return 1;
}

/* @k10d empty_stub_10501e0c @ 0x10501e0c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 265_settings_context_manager (address-natural: after reset_rgb_pipeline_channels 0x10501bd4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10501e0c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_10501e0e @ 0x10501e0e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 265_settings_context_manager (address-natural: after reset_rgb_pipeline_channels 0x10501bd4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10501e0e(void)

{
  return 0;
}
