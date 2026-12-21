/* ---------------------------------------------------------------------------
 * nv_settings_block_base.c — NvSettingsBlockBase (vtable 0x105ab830, 0x04 bytes: abstract base of all 32 NV flash settings blocks), 6 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

/* @k10d nv_settings_block_base_new @ 0x10483458
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105ab830; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab830 (vtable 0x105ab830, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105ab830; returns param_1
 * @end */
void nv_settings_block_base_new(NvSettingsBlockBase *self)

{
  if ((self != NULL) ||
     (self = (NvSettingsBlockBase *)heap_alloc((void *)sizeof(NvSettingsBlockBase)), self != NULL)) {
    self->vtable = (uint32_t)&DAT_105ab830/*ROM*/;
  }
}

/* @k10d nv_settings_block_base_delete @ 0x10483478
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_block_base_delete(NvSettingsBlockBase *self, uint flags)

{
  if ((self != (NvSettingsBlockBase *)0x0) && (self->vtable = (uint32_t)&DAT_105ab830/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d nv_settings_block_base_verify @ 0x10483498
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_block_base_delete 0x10483478)
 * purpose:
 *   Reached from the candidate only through 31 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t nv_settings_block_base_verify(void)

{
  return 0;
}

/* @k10d nv_settings_block_base_is_dirty @ 0x1048349c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_block_base_delete 0x10483478)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t nv_settings_block_base_is_dirty(void)

{
  return 0;
}

/* @k10d nv_settings_block_base_reset @ 0x104834a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_block_base_delete 0x10483478)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t nv_settings_block_base_reset(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d nv_settings_block_base_get_status @ 0x104834a2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_block_base_delete 0x10483478)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t nv_settings_block_base_get_status(void)

{
  return 0xffffffff;
}
