/* ---------------------------------------------------------------------------
 * dcf_settings_proxy.c — DcfSettingsProxy (vtable 0x105ab808, 0x08 bytes, singleton 0x80048870: DCF adapter onto CameraSettingsStore), 17 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "camera_settings_store.h"
#include "dcf_settings_proxy.h"

/* @k10d dcf_settings_proxy_get_instance @ 0x10483206
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_settings_proxy_get_instance(void)

{
  if (iRam80048878 == 0) {
    iRam80048878 = 1;
    dcf_settings_proxy_new((DcfSettingsProxy *)0x80048870/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010068/*SDRAM*/);
  }
  return 0x80048870/*SDRAM*/;
}

/* @k10d dcf_settings_proxy_init @ 0x10483238
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes the value from param_2 into the 4-byte field at offset 4 of the object pointed
 *   to by param_1.
 * summary:
 *   This is virtual slot 2 of cls_105ab808. It performs a single 32-bit store from *param_2
 *   to *(param_1 + 4) and returns 1. No other memory accesses or callees are present. The
 *   specific meaning of the field at offset 4 is not determinable from this code alone.
 * @end */
uint32_t dcf_settings_proxy_init(DcfSettingsProxy *self, uint32_t *store_ptr)

{
  self->store = (CameraSettingsStore *)(uintptr_t)*store_ptr;
  return 1;
}

/* @k10d dcf_settings_proxy_start @ 0x10483242
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 177_module_state_manager (address-natural: after dcf_settings_proxy_init 0x10483238)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dcf_settings_proxy_start(void)

{
  return 1;
}

/* @k10d dcf_settings_proxy_stop @ 0x10483246
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after dcf_settings_proxy_init 0x10483238)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dcf_settings_proxy_stop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dcf_settings_proxy_set_file_num @ 0x10483248
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 4 of the object pointed to by param_1 to
 *   camera_settings_store_set_file_num.
 * summary:
 *   The function dereferences param_1, reads the 32-bit field at offset +4, and passes it
 *   as the sole argument to camera_settings_store_set_file_num. It performs no other operations and
 *   returns void. The role of the field and the callee is unknown.
 * @end */
void dcf_settings_proxy_set_file_num(DcfSettingsProxy *self, uint32_t file_num)
{
  camera_settings_store_set_file_num(self->store, file_num);
  return;
}

/* @k10d dcf_settings_proxy_get_file_num @ 0x1048325a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 4 of the object pointed to by param_1 and passes it to
 *   camera_settings_store_get_file_num, returning the result.
 * summary:
 *   A one-line wrapper that dereferences param_1, extracts the integer at offset +4, and
 *   forwards it as the sole argument to camera_settings_store_get_file_num. The return value of
 *   camera_settings_store_get_file_num is returned directly to the caller. No other side effects or
 *   globals are touched.
 * @end */
uint32_t dcf_settings_proxy_get_file_num(DcfSettingsProxy *self)

{
  uint32_t uVar1;
  
  uVar1 = camera_settings_store_get_file_num(self->store);
  return uVar1;
}

/* @k10d dcf_settings_proxy_is_folder_date_mode @ 0x1048326c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
bool dcf_settings_proxy_is_folder_date_mode(DcfSettingsProxy *self)

{
  int iVar1;
  
  settings_refresh_working_copy(self->store);
  iVar1 = setting_get(self->store, 0x3d);
  return iVar1 == 0;
}

/* @k10d dcf_settings_proxy_is_file_num_mem_on @ 0x1048329c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
bool dcf_settings_proxy_is_file_num_mem_on(DcfSettingsProxy *self)

{
  int iVar1;
  
  settings_refresh_working_copy(self->store);
  iVar1 = setting_get(self->store, 0x9c);
  return iVar1 == 1;
}

/* @k10d dcf_settings_proxy_is_color_srgb @ 0x104832cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
bool dcf_settings_proxy_is_color_srgb(DcfSettingsProxy *self)

{
  int iVar1;
  
  settings_refresh_working_copy(self->store);
  iVar1 = setting_get(self->store, 0xa3);
  return iVar1 != 2;
}

/* @k10d dcf_settings_proxy_get_slot_field_a @ 0x104832fc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy, calls an unknown helper with param_2, and passes
 *   the result to another helper.
 * summary:
 *   The function first calls settings_refresh_working_copy on the object at param_1+4 to
 *   update the local settings state. It then calls dcf_settings_proxy_map_slot with the
 *   original parameters and passes the result, along with the settings pointer, to
 *   camera_settings_store_get_slot_field_a. The final return value comes from
 *   camera_settings_store_get_slot_field_a. The specific camera subsystem is not identifiable
 *   from the available callee names.
 * @end */
uint32_t dcf_settings_proxy_get_slot_field_a(DcfSettingsProxy *self, uint32_t slot)

{
  int iVar1;
  uint32_t uVar2;
  CameraSettingsStore *store;
  
  settings_refresh_working_copy(self->store);
  store = self->store;
  iVar1 = dcf_settings_proxy_map_slot(self, slot);
  uVar2 = camera_settings_store_get_slot_field_a(store, iVar1);
  return uVar2;
}

/* @k10d dcf_settings_proxy_get_slot_field_b @ 0x1048332c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy, calls an unknown helper with param_2, and passes
 *   the result to another helper.
 * summary:
 *   The function first calls settings_refresh_working_copy on the object at param_1+4 to
 *   update the local settings state. It then calls dcf_settings_proxy_map_slot with the
 *   original parameters and passes the result, along with the settings pointer, to
 *   camera_settings_store_get_slot_field_b. The final return value comes from
 *   camera_settings_store_get_slot_field_b. The specific camera subsystem is not identifiable
 *   from the available callee names.
 * @end */
uint32_t dcf_settings_proxy_get_slot_field_b(DcfSettingsProxy *self, uint32_t slot)

{
  int iVar1;
  uint32_t uVar2;
  CameraSettingsStore *store;
  
  settings_refresh_working_copy(self->store);
  store = self->store;
  iVar1 = dcf_settings_proxy_map_slot(self, slot);
  uVar2 = camera_settings_store_get_slot_field_b(store, iVar1);
  return uVar2;
}

/* @k10d dcf_settings_proxy_get_slot_field_c @ 0x1048335c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy, computes a derived value via
 *   dcf_settings_proxy_map_slot, and passes both to camera_settings_store_get_slot_field_c.
 * summary:
 *   The function takes an object pointer (param_1) and an argument (param_2). It first
 *   calls settings_refresh_working_copy on the pointer stored at param_1+4 to update the
 *   local settings state. It then calls dcf_settings_proxy_map_slot with the original
 *   parameters to obtain an intermediate value. Finally, it calls
 *   camera_settings_store_get_slot_field_c with the settings pointer and the intermediate
 *   value, returning the result. The specific camera subsystem is not identifiable from the
 *   available callee names.
 * @end */
uint32_t dcf_settings_proxy_get_slot_field_c(DcfSettingsProxy *self, uint32_t slot)

{
  int iVar1;
  uint32_t uVar2;
  CameraSettingsStore *store;
  
  settings_refresh_working_copy(self->store);
  store = self->store;
  iVar1 = dcf_settings_proxy_map_slot(self, slot);
  uVar2 = camera_settings_store_get_slot_field_c(store, iVar1);
  return uVar2;
}

/* @k10d dcf_settings_proxy_set_slot_value @ 0x1048338c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads a field from an object, fetches a value from an unknown helper, and forwards both
 *   to another function.
 * summary:
 *   The function loads a 32-bit value from offset 4 of the object pointed to by param_1. It
 *   calls dcf_settings_proxy_map_slot to obtain a second value. It then calls
 *   camera_settings_store_set_slot_state with the loaded field, param_3, and the fetched value as
 *   arguments. The specific roles of the callees and the object are unknown.
 * @end */
void dcf_settings_proxy_set_slot_value(DcfSettingsProxy *self, uint32_t slot, uint16_t value)

{
  uint32_t uVar1;
  CameraSettingsStore *store;
  
  store = self->store;
  uVar1 = dcf_settings_proxy_map_slot(self, slot);
  camera_settings_store_set_slot_state(store, value, uVar1);
  return;
}

/* @k10d dcf_settings_proxy_get_slot_state @ 0x104833ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy and passes the result through two subsequent
 *   processing steps.
 * summary:
 *   The function takes an object pointer and a second parameter. It first calls
 *   settings_refresh_working_copy on the pointer stored at offset 4 of the object. It then
 *   calls dcf_settings_proxy_map_slot with the original object and parameter, and finally
 *   passes the result along with the pointer from offset 4 to camera_settings_store_get_slot_state,
 *   returning the final value. The specific roles of dcf_settings_proxy_map_slot and
 *   camera_settings_store_get_slot_state are unknown, so the exact camera subsystem context is not
 *   determinable.
 * @end */
uint32_t dcf_settings_proxy_get_slot_state(DcfSettingsProxy *self, uint32_t slot)

{
  uint32_t uVar1;
  CameraSettingsStore *store;
  
  settings_refresh_working_copy(self->store);
  store = self->store;
  uVar1 = camera_settings_store_get_slot_state(store, (int)dcf_settings_proxy_map_slot(self, slot));
  return uVar1;
}

/* @k10d dcf_settings_proxy_map_slot @ 0x104833de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
bool dcf_settings_proxy_map_slot(DcfSettingsProxy *self, int slot)

{
  (void)self;
  return slot == 0;
}

/* @k10d dcf_settings_proxy_new @ 0x104833e8
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105ab808; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab808 (vtable 0x105ab808, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105ab808; returns param_1
 * @end */
DcfSettingsProxy *dcf_settings_proxy_new(DcfSettingsProxy *self)

{
  if ((self != (DcfSettingsProxy *)0x0) ||
     (self = (DcfSettingsProxy *)heap_alloc((void *)sizeof(DcfSettingsProxy)), self != (DcfSettingsProxy *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105ab808/*ROM*/;
    self->store = (CameraSettingsStore *)0x0;
  }
  return self;
}

/* @k10d dcf_settings_proxy_delete @ 0x10483422
 * name: verified (structural evidence: stores vtable 0x105ab808 to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab808 (vtable 0x105ab808): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab808 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_settings_proxy_delete(DcfSettingsProxy *self, uint flags)

{
  if (self != (DcfSettingsProxy *)0x0) {
    self->vtable = 0x105ab808/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
