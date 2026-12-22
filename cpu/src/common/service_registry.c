/* service_registry.c - Unit 104 ServiceRegistry (typed consolidation)
 * Auto-generated from 8 .c files in cpu/src/104_settings_context_manager/.
 * Do not edit manually.
 */

#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "service_registry.h"

/* @k10d get_or_init_sram_buffer_104277bc @ 0x104277bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

/* Lazy-init singleton: on first call, allocate the 3072-byte SRAM buffer
   and register it in the free-list; always returns the buffer base address. */
ServiceRegistry * service_registry_get_instance(void)

{
  /* _DAT_8001de24 is a one-shot init flag: 0 = not yet allocated, 1 = done */
  if (_DAT_8001de24/*SDRAM*/ == 0) {
    _DAT_8001de24/*SDRAM*/ = 1;
    /* Allocate the 3072-byte SRAM buffer at 0x8001d224 */
    service_registry_new(0x8001d224/*SDRAM*/);
    /* Register the buffer in the free-list at 0x8000fc2c */
    prepend_to_singly_linked_list((void *)0x8000fc2c/*SDRAM*/);
  }
  /* Always return the buffer base address */
  return (ServiceRegistry *)0x8001d224/*SDRAM*/;
}

/* @k10d register_entry_in_table @ 0x104277ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Registers a new entry in a table by storing a length and calling an initialization
 *   routine.
 * summary:
 *   Checks if the slot at index param_2 in the table pointed to by param_1 is empty (first
 *   byte is 0). If so, and param_3 is non-null, it writes param_2 to the second field,
 *   calls set_pointer_field_at_offset_8 with the slot pointer and param_3, and sets the
 *   first byte to 1. Returns 1 on success, 0 otherwise. The table entries appear to be 12
 *   bytes each.
 * @end */

uint32_t service_registry_register(ServiceRegistry *self, int index, void *service)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((index < 0x100) && (self->entries[index].in_use == '\0')) &&
     (service != 0)) {
    self->entries[index].service_id = index;
    service_registry_entry_set_service(&self->entries[index], (int)service);
    self->entries[index].in_use = '\x01';
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d read_table_entry_field @ 0x10427828
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 4-byte field at offset 8 of a table entry selected by an index.
 * summary:
 *   Takes a base pointer (param_1) and an index (param_2). If the index is less than 0x100,
 *   it computes the entry address as base + index*0xc and checks that the first byte of the
 *   entry is non-zero. If valid, it returns the 32-bit value at offset 8 of that entry;
 *   otherwise it returns 0. No callees are invoked. The 0xc stride suggests a 12-byte
 *   record layout, but the specific data domain is not identifiable from this code alone.
 * @end */

uint32_t service_registry_lookup(ServiceRegistry *self, int index)

{
  uint32_t value;
  
  value = 0;
  if ((index < 0x100) && (self->entries[index].in_use != '\0')) {
    value = (uint32_t)(uintptr_t)self->entries[index].service;
  }
  return value;
}

/* @k10d alloc_3072_byte_buffer @ 0x10427848
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xc00-byte heap buffer, calling get_lens_fw_update_status on success, and
 *   returns the pointer.
 * summary:
 *   If param_1 is non-NULL it is returned directly; otherwise heap_alloc(0xc00) is called
 *   and the result stored in param_1. On successful allocation get_lens_fw_update_status()
 *   is invoked with no arguments. The allocated pointer (or the original param_1) is
 *   returned in r4. The role of get_lens_fw_update_status is unknown, so the broader
 *   subsystem purpose is not determinable.
 * @end */

int service_registry_new(int param_1)

{
  void *pv_alloc_;
  if ((param_1 != 0) || (pv_alloc_ = heap_alloc((void *)0xc00), param_1 = (uintptr_t)pv_alloc_, param_1 != 0)) {
    /* The original reaches alloc_and_init_lens_fw_buffer through the get_lens_fw_update_status
       forwarder (r4=buffer, r5=0x100 count, r6=0xc elem, r7=init_fn). The buffer is initialised
       as 0x100 elements of 0xc bytes, each zeroed by alloc_and_zero_struct_104278ce. Call it via
       the forwarder (not the callee directly) so the frame sequence matches stock. (0x100*0xc ==
       0xc00 == the heap_alloc size.) */
    get_lens_fw_update_status((cls_105a2be0 *)(param_1),0x100,0xc,(vec_ctor_fn)service_registry_entry_new);
  }
  return param_1;
}

/* @k10d free_heap_block_if_flagged_10427882 @ 0x10427882
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown helper then frees param_1 on the heap if param_2's low bit is set.
 * summary:
 *   Guards on param_1 being non-NULL. Unconditionally calls lens_fw_update_teardown (role
 *   unknown). If bit 0 of param_2 is set, calls heap_free on param_1. The heap_free callee
 *   is the standard operator delete path, suggesting param_1 is a heap-allocated object
 *   pointer. No camera-specific behavior is evident from the code or named callees.
 * @end */

void service_registry_delete(int self, uint flags)

{
  if (self != 0) {
    lens_fw_update_teardown((int)self,0x100,0xc,(void *)service_registry_entry_delete,0);
    if ((flags & 1) != 0) {
      heap_free((void *)(self));
    }
  }
  return;
}

/* @k10d set_pointer_field_at_offset_8 @ 0x104278c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

void service_registry_entry_set_service(ServiceRegistryEntry *entry, int service_ptr)

{
  if (service_ptr != 0) {
    entry->service = (void *)(uintptr_t)service_ptr;
  }
  return;
}

/* @k10d alloc_and_zero_struct_104278ce @ 0x104278ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

void service_registry_entry_new(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0xc), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104278f2 @ 0x104278f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 104_settings_context_manager (unit names are model-proposed)
 * @end */

void service_registry_entry_delete(int param_1, uint flags)

{
  if ((param_1 != 0) && ((flags & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
