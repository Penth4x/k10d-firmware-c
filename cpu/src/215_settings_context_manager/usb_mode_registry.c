#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_mode_config.h"
#include "usb_mode_registry.h"

/* @k10d alloc_two_byte_pair_record @ 0x104b4150
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint8_t * usb_mode_registry_new(uint8_t *param_1,uint8_t param_2,uint8_t param_3)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0xc), param_1 != (uint8_t *)0x0)) {
    *param_1 = param_2;
    param_1[1] = param_3;
    *(uint16_t *)(param_1 + 2) = 0;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
  }
  return param_1;
}

/* @k10d free_heap_block_if_flagged_104b4186 @ 0x104b4186
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Clears a 2-byte field at offset 2 of the object and frees the heap block when the low
 *   bit of param_2 is set.
 * summary:
 *   Takes a pointer (param_1) and a flags word (param_2). If the pointer is non-NULL, it
 *   writes 0 to the 16-bit field at offset 2, then calls heap_free on the pointer only when
 *   bit 0 of param_2 is set. This matches the Cfront operator delete idiom: store a
 *   marker/vtable slot then free if the allocation flag is set. No camera-specific
 *   subsystem is indicated by the code or callees.
 * @end */
void usb_mode_registry_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint16_t *)(param_1 + 2) = 0, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_2d_array @ 0x104b41a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and zero-initializes a 2D array of 32-bit words and 16-bit elements based on
 *   dimensions in param_1.
 * summary:
 *   Reads two 8-bit dimensions from param_1[0] and param_1[1]. If their product is non-
 *   zero, it allocates a 32-bit array (size = product * 4) and a 16-bit array (size =
 *   product * 2) using heap_alloc_2. It stores the pointers in param_1+8 and param_1+4
 *   respectively, then zero-initializes both arrays. Returns 1 on success, 0 on failure or
 *   if dimensions are zero.
 * @end */
uint32_t usb_mode_registry_alloc(byte *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint16_t *puVar4;
  uint32_t uVar5;
  
  uVar5 = 0;
  uVar1 = (uint)*param_1 * (uint)param_1[1];
  if (uVar1 != 0) {
    iVar3 = heap_alloc_2(uVar1 * 4);
    *(int *)(param_1 + 8) = iVar3;
    if (iVar3 != 0) {
      puVar4 = (uint16_t *)heap_alloc_2(uVar1 * 2);
      *(uint16_t **)(param_1 + 4) = puVar4;
      uVar2 = 0;
      if (uVar1 != 0) {
        do {
          *(uint32_t *)(*(int *)(param_1 + 8) + uVar2 * 4) = 0;
          *puVar4 = 0;
          uVar2 = uVar2 + 1 & 0xff;
          puVar4 = puVar4 + 1;
        } while (uVar2 < uVar1);
      }
      uVar5 = 1;
    }
  }
  return uVar5;
}

/* @k10d release_two_pointers_104b420c @ 0x104b420c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_mode_registry_teardown(int param_1)

{
  heap_free_2(*(void **)(param_1 + 4));
  *(uint32_t *)(param_1 + 4) = 0;
  heap_free_2(*(void **)(param_1 + 8));
  *(uint32_t *)(param_1 + 8) = 0;
  return;
}

/* @k10d return_1_stub_104b423a @ 0x104b423a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 215_settings_context_manager (address-natural: after release_two_pointers_104b420c 0x104b420c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_mode_registry_stub_one(uint32_t param_x0)

{
  return 1;
}

/* @k10d insert_entry_into_ring_buffer @ 0x104b423e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint32_t usb_mode_registry_register(byte *param_1,int param_2,ushort param_3,short param_4)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 8);
  while( true ) {
    if (iVar3 == 0) {
      (*(int **)(param_1 + 8))[uVar2] = param_2;
      iVar3 = *(int *)(param_1 + 4);
      uVar1 = usb_mode_registry_pack_key(param_1,param_3,param_4);
      *(ushort *)(iVar3 + uVar2 * 2) = uVar1;
      return 1;
    }
    uVar2 = uVar2 + 1 & 0xff;
    if ((uint)*param_1 * (uint)param_1[1] <= uVar2) break;
    iVar3 = *(int *)(*(int *)(param_1 + 8) + uVar2 * 4);
  }
  return 0;
}

/* @k10d check_entry_condition_in_table @ 0x104b4296
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Scans a table for a matching key and returns success if a secondary condition is met.
 * summary:
 *   The function iterates through an array of entries defined by param_1[0] and param_1[1].
 *   It compares a 16-bit value from the first sub-array (offset 4) against a key obtained
 *   from pack_two_bytes_into_short. If a match is found, it checks a 32-bit value in the
 *   second sub-array (offset 8) and calls process_three_object_lists. If both are non-zero,
 *   it updates param_1[2] and returns 1; otherwise, it clears param_1[2] and returns 0. If
 *   no match is found, it returns 1.
 * @end */
/* WARNING: Instruction at (ram,0x104b42e0) overlaps instruction at (ram,0x104b42de)
    */

uint32_t usb_mode_registry_switch(byte *param_1,ushort r5_in,short r6_in)

{
  uint uVar1;
  ushort uVar3;
  ushort uVar4;
  int iVar2;
  
  uVar3 = usb_mode_registry_pack_key(param_1,r5_in,r6_in);
  uVar4 = usb_mode_registry_get_active_key(param_1);
  if ((uVar4 != uVar3) && (uVar1 = 0, (uint)*param_1 * (uint)param_1[1] != 0)) {
    do {
      if (*(ushort *)(*(int *)(param_1 + 4) + uVar1 * 2) == uVar3) {
        if ((*(int *)(*(int *)(param_1 + 8) + uVar1 * 4) != 0) &&
           (iVar2 = usb_mode_config_activate(*(byte **)(*(int *)(param_1 + 8) + uVar1 * 4)), iVar2 != 0)) {
          *(ushort *)(param_1 + 2) = uVar3;
          return 1;
        }
        param_1[2] = 0;
        param_1[3] = 0;
        return 0;
      }
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < (uint)*param_1 * (uint)param_1[1]);
  }
  return 1;
}

/* @k10d read_second_word_from_struct @ 0x104b4308
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint16_t usb_mode_registry_get_active_key(void *param_1)

{
  return *(uint16_t *)((int)param_1 + 2);
}

/* @k10d pack_two_bytes_into_short @ 0x104b430e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
ushort usb_mode_registry_pack_key(void *param_1,ushort param_2,short param_3)

{
  return param_3 << 8 | param_2;
}
