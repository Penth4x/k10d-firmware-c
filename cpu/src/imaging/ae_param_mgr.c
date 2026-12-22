/* Target #162 Phase A: AeParamMgr274 (274_ae_param_manager) verbatim consolidation (184 -> 1). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_metering_sensor_ops.h"
#include "display_channel_manager.h"
#include "rtos_mutex.h"
#include "tiff_header_reader.h"
#include "rtos_heap_pool.h"
#include "exif_tag_entry.h"
#include "gui_leaf.h"
#include "exif_photo_info.h"
#include "exif_tag_factory_base.h"
#include "exif_mem_stream.h"
#include "exif_packer_base.h"
#include "exif_mn_tag_filler.h"
#include "exif_ifd_table.h"
#include "exif_makernote_wrapper.h"
#include "exif_builder_base.h"
#include "exif_ifd_tag_filler_base.h"
#include "exif_image_reader_base.h"
#include "ptr_vec.h"
#include "gui_rect.h"
#include "object_base.h"
#include "gui_filled_rect.h"
#include "exif_subifd_tag_entry.h"
#include "exif_image_slot_table.h"
#include "ae_register_writer_ops.h"
#include "tiff_byte_order_util.h"
#include "exif_tag_filler_base.h"
#include "exif_mn_tag_factory.h"
#include "exif_ifd_tag_factory.h"
#include "rtos_event_flag.h"

/* @k10d FUN_10516a20 @ 0x10516a20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after remove_entry_from_array_105169e8 0x105169e8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10516a20(int param_1)

{
  return *(uint32_t *)(param_1 + 0x7c);
}

/* @k10d FUN_105170ec @ 0x105170ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 274_ae_param_manager (address-natural: after dispatch_param_by_range 0x1051707a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_105170ec(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((param_2 == 0x14a) || (param_2 == 0x8769)) || (param_2 == 0x8825)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_10517110 @ 0x10517110
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_105170ec 0x105170ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10517110(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  if (param_2 == 0x14a) {
    uVar1 = 0;
  }
  else if (param_2 == 0x8769) {
    uVar1 = 1;
  }
  else if (param_2 == 0x8825) {
    uVar1 = 3;
  }
  return uVar1;
}

/* @k10d FUN_1051713a @ 0x1051713a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_105170ec 0x105170ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1051713a(int param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0x14a) {
    iVar1 = 4;
  }
  else if (param_2 == 0x8769) {
    iVar1 = 8;
  }
  else {
    if (param_2 != 0x8825) {
      return 0;
    }
    iVar1 = 0xc;
  }
  return *(uint32_t *)(iVar1 + param_1);
}

/* @k10d FUN_10517624 @ 0x10517624
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 274_ae_param_manager (address-natural: after invoke_virtual_slot_5_on_member 0x1051760a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_10517624(uint32_t param_1,int param_2)

{
  return param_2 == 0xc634;
}

/* @k10d FUN_10517f70 @ 0x10517f70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 274_ae_param_manager (address-natural: after init_object_with_pointer_and_virtual_call 0x10517f32)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10517f70(int param_1)

{
  return **(uint32_t **)(param_1 + 0x20);
}

/* @k10d FUN_10517f78 @ 0x10517f78
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_10517f70 0x10517f70)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10517f78(int param_1,int param_2)

{
  return param_1 + 0x38 + param_2 * 0xc;
}

/* @k10d FUN_1051a950 @ 0x1051a950
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d6684_delete 0x1051a8fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1051a950(int param_1)

{
  *(uint32_t *)(param_1 + 0xc) = 0x100000;
  return 1;
}

/* @k10d FUN_1051b046 @ 0x1051b046
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 274_ae_param_manager (address-natural: after dispatch_on_mode_param 0x1051b024)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1051b046(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 == 0x8769) || (param_2 == 0x14a)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_1051b656 @ 0x1051b656
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after read_byte_at_offset_0x20_1051b650 0x1051b650)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_1051b656(int param_1)

{
  return *(uint8_t *)(param_1 + 0x21);
}

/* @k10d FUN_1051b65c @ 0x1051b65c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after read_byte_at_offset_0x20_1051b650 0x1051b650)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1051b65c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  return;
}

/* @k10d FUN_1051b662 @ 0x1051b662
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after read_byte_at_offset_0x20_1051b650 0x1051b650)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1051b662(int param_1)

{
  return *(uint32_t *)(param_1 + 0x24);
}

/* @k10d accumulate_lens_data_values @ 0x105165cc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Iterates a list of lens objects, summing values from offset 0x67a or counting entries
 *   based on a flag at 0x2c.
 * summary:
 *   The function retrieves a count from param_1+0x58 and allocates a temporary array of
 *   pointers. It iterates through the list, reading a pointer from each entry and checking
 *   a byte at offset 0x2c. If the byte is zero, it increments a counter; otherwise, it adds
 *   the value at offset 0x67a. The running total is stored at param_1+0x324. Finally, it
 *   stores the sum plus a constant 250000 at param_1+0x800. The use of 0x67a and 0x2c
 *   suggests lens data fields, but the specific camera subsystem is not definitively
 *   identified.
 * @end */

void accumulate_lens_data_values(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  if (param_2 != 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x344)));
  }
  iVar6 = 0;
  iVar4 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)));
  iVar5 = heap_alloc_2((iVar4 + 1) * 4);
  capture_ring_pool_list_in_flight((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)), (void **)(uintptr_t)iVar5, iVar4 + 1);
  *(uint32_t *)(param_1 + 0x324) = 0;
  iVar2 = 0;
  if (0 < iVar4) {
    iVar4 = iVar4 + -3;
    iVar3 = 0;
    if (2 < iVar4) {
      do {
        iVar1 = *(int *)(iVar5 + iVar3);
        iVar7 = *(int *)(iVar1 + 0x698);
        if (*(char *)(iVar1 + 0x2c) == '\0') {
          iVar2 = iVar2 + 1;
        }
        else {
          iVar2 = (uint)*(ushort *)(iVar1 + 0x67a) + iVar2;
        }
        *(int *)(param_1 + 0x324) = iVar2;
        iVar1 = *(int *)(iVar5 + iVar3 + 4);
        iVar8 = *(int *)(iVar1 + 0x698);
        if (*(char *)(iVar1 + 0x2c) == '\0') {
          iVar2 = iVar2 + 1;
          *(int *)(param_1 + 0x324) = iVar2;
        }
        else {
          iVar2 = (uint)*(ushort *)(iVar1 + 0x67a) + iVar2;
          *(int *)(param_1 + 0x324) = iVar2;
        }
        iVar1 = *(int *)(iVar5 + iVar3 + 8);
        iVar6 = *(int *)(iVar1 + 0x698) + iVar8 + iVar7 + iVar6;
        if (*(char *)(iVar1 + 0x2c) == '\0') {
          iVar2 = iVar2 + 1;
          *(int *)(param_1 + 0x324) = iVar2;
        }
        else {
          iVar2 = (uint)*(ushort *)(iVar1 + 0x67a) + iVar2;
          *(int *)(param_1 + 0x324) = iVar2;
        }
        iVar4 = iVar4 + -3;
        iVar3 = iVar3 + 0xc;
      } while (-1 < iVar4);
    }
    for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
      iVar2 = *(int *)(iVar5 + iVar3);
      iVar6 = *(int *)(iVar2 + 0x698) + iVar6;
      if (*(char *)(iVar2 + 0x2c) == '\0') {
        *(int *)(param_1 + 0x324) = *(int *)(param_1 + 0x324) + 1;
      }
      else {
        *(uint *)(param_1 + 0x324) = *(int *)(param_1 + 0x324) + (uint)*(ushort *)(iVar2 + 0x67a);
      }
      iVar3 = iVar3 + 4;
    }
  }
  heap_free_2((void *)(uintptr_t)(iVar5));
  if (param_2 != 0) {
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x344)));
  }
  *(int *)(param_1 + 800) = iVar6 + 250000;
  return;
}

/* @k10d alloc_and_zero_small_struct_10516a66 @ 0x10516a66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void alloc_and_zero_small_struct_10516a66(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d alloc_and_zero_twelve_bytes_10516f56 @ 0x10516f56
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if the input pointer is null, then zeroes the first 12
 *   bytes of the resulting pointer.
 * summary:
 *   Takes a pointer parameter; if it is null, calls heap_alloc for 0xc (12) bytes. If
 *   allocation succeeds (or the input was non-null), it writes zero to the first two 32-bit
 *   words and the third byte of the buffer. Returns void, but the allocated pointer is not
 *   returned to the caller.
 * @end */

void alloc_and_zero_twelve_bytes_10516f56(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d alloc_and_zero_twelve_bytes_10517dfa @ 0x10517dfa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if param_1 is NULL, then zeroes the first three words
 *   of the buffer.
 * summary:
 *   The function accepts a pointer in param_1. If it is NULL, it calls heap_alloc to obtain
 *   0xc (12) bytes. If the allocation succeeds, it sets the first three 32-bit words of the
 *   resulting buffer to 0. If param_1 was non-NULL, it simply zeroes the first three words
 *   of the provided buffer. The function returns void, so the allocated pointer is not
 *   returned to the caller.
 * @end */

void alloc_and_zero_twelve_bytes_10517dfa(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d alloc_one_byte_if_null_10516fc6 @ 0x10516fc6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void alloc_one_byte_if_null_10516fc6(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d allocate_and_bind_resource @ 0x1051ac98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a resource via tiff_header_reader_read_ifd0, stores the handle in param_2,
 *   and binds it to param_1 if successful.
 * summary:
 *   Calls get_or_init_singleton_object_10517512 to get a parameter, then calls
 *   tiff_header_reader_read_ifd0 with offsets from param_1. If the result is non-zero,
 *   it writes the handle to param_2+8, updates a pointer at param_1+0x40, and calls
 *   traverse_tree_with_virtual_handlers. If that also succeeds, it calls
 *   dispatch_virtual_event_handler. Returns the result of
 *   traverse_tree_with_virtual_handlers or 0.
 * @end */

int allocate_and_bind_resource(int param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = get_or_init_singleton_object_10517512();
  iVar2 = tiff_header_reader_read_ifd0((TiffHeaderReader *)(uintptr_t)((char *)(param_1 + 0x3c)),(int *)(param_1 + 0x14),(uint32_t)(uVar1));
  iVar3 = 0;
  if (iVar2 != 0) {
    *(int *)(param_2 + 8) = iVar2;
    **(uint32_t **)(param_1 + 0x40) = *(uint32_t *)(param_1 + 4);
    iVar3 = traverse_tree_with_virtual_handlers(*(uint32_t *)(param_1 + 0x40),iVar2,0,0);
    if (iVar3 != 0) {
      dispatch_virtual_event_handler(param_1,param_2,iVar2);
    }
  }
  return iVar3;
}

/* @k10d allocate_buffer_segment @ 0x1051b6b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t allocate_buffer_segment(int param_1,uint param_2,uint param_3)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  int iStack_10;
  
  uVar4 = 1;
  iVar3 = check_range_within_bounds((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
  if (iVar3 == 0) {
    if (*(uint *)(param_1 + 8) < param_3) {
      *(uint8_t *)(param_1 + 0x21) = 1;
      uVar4 = 0;
    }
    else {
      iVar3 = return_max_of_two_1051b2a4(param_3,0x800);
      iStack_10 = *(int *)(param_1 + 0x10) + *(int *)(param_1 + 0x1c);
      if (param_3 + iStack_10 < *(uint *)(param_1 + 8)) {
        if ((*(uint *)(param_1 + 0xc) < param_2) &&
           (uVar2 = *(uint *)(param_1 + 0xc) + iStack_10, param_2 < uVar2)) {
          iStack_10 = *(int *)(param_1 + 4) + iStack_10;
          bVar1 = true;
          param_2 = uVar2;
        }
        else {
          iStack_10 = *(int *)(param_1 + 4);
          bVar1 = false;
        }
      }
      else {
        iStack_10 = *(int *)(param_1 + 4);
        bVar1 = false;
      }
      iVar5 = **(int **)(param_1 + 0x14);
      iVar5 = (((vtbl_entry*)(iVar5))[6].fn)
                        ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar5))[6].adj,
                         *(uint32_t *)(param_1 + 0x18),param_2,0);
      if ((iVar5 == 0) ||
         (iVar5 = **(int **)(param_1 + 0x14),
         iVar5 = (((vtbl_entry*)(iVar5))[4].fn)
                           ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar5))[4].adj,
                            *(uint32_t *)(param_1 + 0x18),iStack_10,iVar3), iVar5 == 0)) {
        *(uint8_t *)(param_1 + 0x21) = 1;
        uVar4 = 0;
      }
      else {
        if (bVar1) {
          *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + iVar3;
        }
        else {
          *(int *)(param_1 + 0x10) = iVar3;
          *(uint *)(param_1 + 0xc) = param_2;
        }
        uVar4 = 1;
      }
    }
  }
  return uVar4;
}

/* @k10d allocate_or_reallocate_heap_block @ 0x10516aa4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Frees an existing heap block if present, then allocates a new block of the requested
 *   size from the system heap.
 * summary:
 *   Takes a pointer to a struct containing a current allocation pointer (offset 0) and a
 *   size (offset 4). If the current pointer is non-null, it calls
 *   release_heap_block_and_null to release it. It then retrieves the system heap descriptor
 *   and calls mempool_get_block with pool index 0 to allocate a new block of the specified
 *   size. The new pointer is stored back into the struct, and the function returns true if
 *   the allocation succeeded.
 * @end */

bool allocate_or_reallocate_heap_block(int *param_1)

{
  void *pvVar1;
  int iVar2;
  
  if (*param_1 != 0) {
    release_heap_block_and_null(param_1);
  }
  pvVar1 = (void *)get_system_heap();
  iVar2 = mempool_get_block(pvVar1,(void *)param_1[1],0);
  *param_1 = iVar2;
  return iVar2 != 0;
}

/* @k10d allocate_pool_block_by_index @ 0x1051b856
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a block of param_2*4 bytes from memory pool param_2 of the system heap.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and calls mempool_get_block
 *   with pool index param_2 and size param_2<<2. The returned block pointer is discarded.
 *   This is virtual slot 2 of cls_105d67dc.
 * @end */

void allocate_pool_block_by_index(uint32_t param_1,int param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,(void *)(param_2 << 2),2);
  return;
}

/* @k10d append_word_to_dynamic_array @ 0x10516b48
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Appends a 16-bit value to a heap-allocated array tracked by a header struct.
 * summary:
 *   Checks that the struct pointer is non-null and the current count (at offset 0xc) is
 *   non-zero. If valid, writes param_2 to the array element at offset 0x10 plus twice the
 *   current count, then increments the count. The struct layout suggests a dynamic array
 *   with a header containing a type/flag byte, a size or capacity field, and a current
 *   element count.
 * @end */

void append_word_to_dynamic_array(char *param_1,uint16_t param_2)

{
  if ((*param_1 != '\0') && (*(int *)(param_1 + 4) != 0)) {
    *(uint16_t *)(param_1 + *(int *)(param_1 + 0xc) * 2 + 0x10) = param_2;
    *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  }
  return;
}

/* @k10d build_status_bitmask_and_notify @ 0x10516740
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void build_status_bitmask_and_notify(int param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = FUN_10507948((int)(*(uint32_t *)(param_1 + 0x44)), (int)(param_3));
  if (iVar1 != 0) {
    iVar2 = check_struct_has_nonzero_bytes(iVar1);
    if (iVar2 != 0) {
      if (*(char *)(iVar1 + 1) == '\0') {
        uVar3 = 0x1000000;
      }
      else {
        uVar3 = 0;
      }
      if (*(char *)(iVar1 + 3) == '\0') {
        uVar3 = uVar3 | 0x2000000;
      }
      if (*(char *)(iVar1 + 5) == '\0') {
        uVar3 = uVar3 | 0x4000000;
      }
      if (*(char *)(iVar1 + 6) == '\x01') {
        uVar3 = uVar3 | 0x8000000;
      }
      if (*(char *)(iVar1 + 7) == '\x01') {
        uVar3 = uVar3 | 0x10000000/*ROM*/;
      }
      if (*(char *)(iVar1 + 0x10) == '\x01') {
        uVar3 = uVar3 | 0x20000000;
      }
      if (*(char *)(iVar1 + 0x11) == '\x01') {
        uVar3 = uVar3 | 0x40000000;
      }
      if (*(char *)(iVar1 + 4) == '\x01') {
        uVar3 = uVar3 | 0x80000000/*SDRAM*/;
      }
      if (param_3 == 0) {
        *(uint *)(param_1 + 0x33c) = uVar3;
        (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0xf00006,uVar3);
      }
      else {
        *(uint *)(param_1 + 0x340) = uVar3;
        (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0xf00008,uVar3);
      }
    }
    if (*(char *)(iVar1 + 8) != '\0') {
      if (param_3 == 0) {
        (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0xf00007,0x10000);
      }
      else {
        (((vtbl_entry*)(*param_2))[2].fn)
                  ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0xf00009,0x10000);
      }
      FUN_1050709e((int)(iVar1));
    }
  }
  return;
}

/* @k10d call_four_initializers_1051aac0 @ 0x1051aac0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes four consecutive helper functions with the same argument and returns 1.
 * summary:
 *   The function takes a single integer parameter and passes it to four callees
 *   (check_and_set_status_flags_1051aadc, check_and_set_struct_flags,
 *   check_object_state_flags_1051ab82, check_and_set_struct_flag) in sequence. It returns
 *   the constant value 1 upon completion. The specific roles of the callees are unknown, so
 *   the overall purpose is described mechanically as a sequence of initialization or setup
 *   calls.
 * @end */

uint32_t call_four_initializers_1051aac0(int param_1)

{
  check_and_set_status_flags_1051aadc(param_1);
  check_and_set_struct_flags(param_1);
  check_object_state_flags_1051ab82(param_1);
  check_and_set_struct_flag(param_1);
  return 1;
}

/* @k10d call_helper_if_check_passes_10519ffa @ 0x10519ffa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls an init helper, then conditionally calls a second helper based on a check
 *   function's result.
 * summary:
 *   The function first calls clear_five_word_fields unconditionally. It then calls
 *   call_helper_and_branch_on_result with the input parameter; if that returns non-zero, it
 *   calls populate_struct_from_object with the same parameter and returns its result. If
 *   the check returns zero, it returns zero. The specific subsystem is not identifiable
 *   from the available information.
 * @end */

uint32_t call_helper_if_check_passes_10519ffa(cls_105d6608 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  clear_five_word_fields(param_1);
  iVar1 = call_helper_and_branch_on_result((cls_105d6c2c *)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = populate_struct_from_object(param_1);
  }
  return uVar2;
}

/* @k10d call_helper_on_five_slots @ 0x10516966
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls release_heap_block_and_null on five consecutive 0x3c-byte slots within the buffer
 *   at param_1.
 * summary:
 *   Iterates once (loop counter starts at 1 and decrements to 0), invoking
 *   release_heap_block_and_null at offsets 0x00, 0x0c, 0x18, 0x24, and 0x30 from param_1.
 *   The callee's role is unknown, so the operation is described mechanically as applying a
 *   helper to five sub-objects or fields within a 0x3c-byte structure.
 * @end */

void call_helper_on_five_slots(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 1;
  iVar1 = 0;
  do {
    release_heap_block_and_null((int *)(param_1 + iVar1));
    release_heap_block_and_null((int *)(param_1 + iVar1 + 0xc));
    release_heap_block_and_null((int *)(param_1 + iVar1 + 0x18));
    release_heap_block_and_null((int *)(param_1 + iVar1 + 0x24));
    release_heap_block_and_null((int *)(param_1 + iVar1 + 0x30));
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x3c;
  } while (-1 < iVar2);
  return;
}

/* @k10d call_helper_three_times_with_indices @ 0x1051a34e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_byte_to_struct_offset_104a8be2 three times with param_2 and index pairs
 *   (0,0), (1,1), (2,2).
 * summary:
 *   The function ignores param_1 and invokes the callee
 *   write_byte_to_struct_offset_104a8be2 three times. Each call passes param_2 as the first
 *   argument and a matching index pair (0,0), (1,1), and (2,2) as the second and third
 *   arguments. The role of write_byte_to_struct_offset_104a8be2 is unknown, so the specific
 *   subsystem cannot be determined.
 * @end */

void call_helper_three_times_with_indices(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,1);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,2);
  return;
}

/* @k10d call_helper_twice_with_indices_1051a398 @ 0x1051a398
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper twice with the same first argument and second argument values 0 and 1,
 *   third argument 2.
 * summary:
 *   The function takes two parameters and invokes write_word_to_dynamic_array twice. The
 *   first call passes param_2, 0, and 2. The second call passes param_2, 1, and 2. The
 *   first parameter param_1 is unused in the visible pseudocode. No other side effects or
 *   global accesses are evident.
 * @end */

void call_helper_twice_with_indices_1051a398(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,2);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,2);
  return;
}

/* @k10d call_helper_twice_with_indices_1051a804 @ 0x1051a804
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_to_dynamic_array twice with param_2 and indices 0 and 1, passing 1 as the
 *   third argument.
 * summary:
 *   The function takes two parameters and invokes the callee write_to_dynamic_array twice.
 *   The first call uses index 0, and the second uses index 1, both with the second
 *   parameter as the first argument and 1 as the third argument. No other operations or
 *   side effects are visible in the pseudocode.
 * @end */

void call_helper_twice_with_indices_1051a804(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,1);
  return;
}

/* @k10d call_helper_with_fixed_args_1051a654 @ 0x1051a654
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper with param_2 and two fixed constants (0, 0x11).
 * summary:
 *   The function forwards its second argument to write_word_to_dynamic_array along with the
 *   constants 0 and 0x11, then returns. No other operations or side effects are visible in
 *   the pseudocode. The role of the callee is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_1051a654(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,0x11);
  return;
}

/* @k10d call_helper_with_fixed_args_1051a668 @ 0x1051a668
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Forwards param_2 to a helper with two fixed arguments 0 and 0x15.
 * summary:
 *   Single-statement wrapper that calls write_word_to_dynamic_array with (param_2, 0,
 *   0x15). No local state, no side effects beyond the callee. The role of
 *   write_word_to_dynamic_array is unknown, so the subsystem cannot be inferred.
 * @end */

void call_helper_with_fixed_args_1051a668(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,0x15);
  return;
}

/* @k10d call_helper_with_shifted_mask @ 0x1051a520
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_to_dynamic_array with a value derived from a 4-bit field in a struct
 *   member.
 * summary:
 *   Reads a 4-bit field from a pointer located at offset 0x5c+0x24 of the object in
 *   param_1. It shifts 1 by that field value and subtracts 1 to create a bitmask. This mask
 *   is passed as the third argument to write_to_dynamic_array, along with param_2 and 0.
 *   The function acts as a thin wrapper to compute a specific mask before delegating to the
 *   callee.
 * @end */

void call_helper_with_shifted_mask(int param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,(1 << ((byte)*(uint16_t *)(*(int *)(param_1 + 0x5c) + 0x24) & 0xf)) + -1)
  ;
  return;
}

/* @k10d call_helper_with_two_args_1051a384 @ 0x1051a384
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two parameters to a single helper function with a fixed third argument of
 *   1.
 * summary:
 *   The function takes an undefined4 and an int, then immediately calls
 *   write_word_to_dynamic_array with the int as the first argument, 0 as the second, and 1
 *   as the third. It returns void. The specific role of write_word_to_dynamic_array is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_two_args_1051a384(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  return;
}

/* @k10d call_helper_with_two_args_1051a82c @ 0x1051a82c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Forwards param_2 to write_to_dynamic_array with two zero arguments and returns.
 * summary:
 *   A one-line wrapper that calls write_to_dynamic_array(param_2, 0, 0). The role of
 *   write_to_dynamic_array is unknown, so the subsystem cannot be determined. No side
 *   effects beyond the callee.
 * @end */

void call_helper_with_two_args_1051a82c(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,0);
  return;
}

/* @k10d call_single_helper_1051b986 @ 0x1051b986
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to gui_leaf_render with
 *   no arguments and no local state manipulation. It acts as a thin wrapper or thunk around
 *   the callee. No camera-specific behavior or side effects are visible in this function's
 *   own code.
 * @end */

void call_single_helper_1051b986(cls_105d67fc *param_1)

{
  gui_leaf_render((GuiLeaf *)(void *)(param_1));
  return;
}

/* @k10d call_subroutine_on_offset_field_1051654c @ 0x1051654c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Passes a pointer to a field at offset 0x2b8 of the object in param_1 to a single
 *   callee.
 * summary:
 *   The function takes a single pointer argument, adds the constant offset 0x2b8, and
 *   passes the resulting address to append_word_to_dynamic_array. It performs no other
 *   operations and returns void. The role of the callee and the specific field at offset
 *   0x2b8 are unknown.
 * @end */

void call_subroutine_on_offset_field_1051654c(int param_1, uint32_t param_x1)
{
  append_word_to_dynamic_array((char *)(param_1 + 0x2b8), (uint32_t)param_x1);
  return;
}

/* @k10d call_with_field_at_offset_0x70 @ 0x10519f60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void call_with_field_at_offset_0x70(cls_105d6608 *param_1)

{
  heap_free_2((void *)(uintptr_t)(param_1->field_0x70));
  return;
}

/* @k10d check_and_set_status_flags_1051aadc @ 0x1051aadc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint8_t check_and_set_status_flags_1051aadc(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)*(int *)(param_1 + 4),2);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[0xc] != 0)) &&
     (((piVar1[6] != 0 && (piVar1[7] == 1)) && (piVar1[10] == 1)))) {
    piVar1[8] = -1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d check_and_set_struct_flag @ 0x1051abfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint8_t check_and_set_struct_flag(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)*(int *)(param_1 + 4),3);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[0xc] != 0)) &&
     (((piVar1[6] != 0 && (piVar1[7] == 0)) && ((piVar1[8] == 3 && (piVar1[10] == 1)))))) {
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d check_and_set_struct_flags @ 0x1051ab30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint8_t check_and_set_struct_flags(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)*(int *)(param_1 + 4),1);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[6] != 0)) && (piVar1[0xc] != 0)) {
    piVar1[0xc] = piVar1[0xc];
    piVar1[7] = 1;
    piVar1[8] = -1;
    piVar1[10] = 1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d check_object_state_flags_1051ab82 @ 0x1051ab82
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object via a helper and returns a specific flag byte based on internal
 *   state conditions.
 * summary:
 *   Calls exif_image_rec_get_subimage with a field from param_1 to obtain a pointer to a
 *   structure. It checks if four specific integer fields (offsets 0, 4, 0xc, 0x18) are non-
 *   zero. If valid, it inspects further fields at offsets 0x1c, 0x20, 0x24, and 0x28 to
 *   potentially set the byte at offset 0x34 to 1. Finally, it returns the value of the byte
 *   at offset 0x34.
 * @end */

uint8_t check_object_state_flags_1051ab82(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)*(int *)(param_1 + 4),0);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[0xc] != 0)) && (piVar1[6] != 0)) {
    if (piVar1[7] == 1) {
      if (piVar1[10] == 1) {
        piVar1[8] = -1;
        *(uint8_t *)(piVar1 + 0xd) = 1;
      }
    }
    else if (((piVar1[7] == 0) && (piVar1[8] == 0)) &&
            ((*(short *)(piVar1 + 9) == 8 && (piVar1[10] == 1)))) {
      *(uint8_t *)(piVar1 + 0xd) = 1;
    }
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d check_range_within_bounds @ 0x1051b794
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a range [param_2, param_2+param_3) fits within the bounds defined by a
 *   structure at param_1.
 * summary:
 *   The function takes a pointer to a structure (param_1) where offset 0xc holds a
 *   size/length and offset 0x10 holds a base offset or start index. It verifies that
 *   param_2 is less than the size and that the sum of the base offset, size, and param_3
 *   does not exceed param_2. It returns 1 if the range is valid, 0 otherwise. No callees
 *   are invoked.
 * @end */

uint32_t check_range_within_bounds(int param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  
  if ((param_2 < *(uint *)(param_1 + 0xc)) ||
     (uVar1 = 1, *(int *)(param_1 + 0x10) + *(uint *)(param_1 + 0xc) < param_2 + param_3)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d clear_byte_at_offset_eight @ 0x10516b20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void clear_byte_at_offset_eight(int param_1)

{
  *(uint8_t *)(param_1 + 8) = 0;
  return;
}

/* @k10d clear_five_word_fields @ 0x1051a020
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void clear_five_word_fields(cls_105d6608 *param_1)

{
  param_1->field_0x58 = 0;
  param_1->field_0x5c = 0;
  param_1->field_0x60 = 0;
  param_1->field_0x64 = 0;
  param_1->field_0x68 = 0;
  return;
}

/* @k10d cls_105d6484_delete @ 0x105174dc
 * name: verified (structural evidence: stores vtable 0x105d6484 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6484 (vtable 0x105d6484): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6484 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6484_delete(cls_105d6484 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6484 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105d6484/*ROM*/;
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6484_new @ 0x1051749a
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d6484; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6484 (vtable 0x105d6484, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d6484; returns param_1
 * @end */

cls_105b6a50 * cls_105d6484_new(cls_105d6484 *obj)

{
  if ((obj != (cls_105d6484 *)0x0) ||
     (obj = (cls_105d6484 *)heap_alloc((void *)0x10), obj != (cls_105d6484 *)0x0)) {
    
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&obj->base_105b6a50));
    obj->field_0x0 = (uint32_t)&DAT_105d6484/*ROM*/;
    obj->field_0x4 = 0;
    obj->field_0x8 = 0;
    obj->field_0xc = 0;
  }
  return (obj != (cls_105d6484 *)0x0) ? &obj->base_105b6a50 : (cls_105b6a50 *)0x0;
}

/* @k10d cls_105d6524_delete @ 0x10517dc4
 * name: verified (structural evidence: stores vtable 0x105d6524 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6524 (vtable 0x105d6524): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6524 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6524_delete(cls_105d6524 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6524 *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_105d6524/*ROM*/;
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6524_new @ 0x10517d8a
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105d6524; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6524 (vtable 0x105d6524, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105d6524; returns param_1
 * @end */

cls_105b6a50 * cls_105d6524_new(cls_105d6524 *obj)

{
  if ((obj != (cls_105d6524 *)0x0) ||
     (obj = (cls_105d6524 *)heap_alloc((void *)8), obj != (cls_105d6524 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&obj->base_105b6a50));
    obj->field_0x0 = (uint32_t)&DAT_105d6524/*ROM*/;
    obj->field_0x4 = (uint32_t)(void *)0x0;
  }
  return (obj != (cls_105d6524 *)0x0) ? &obj->base_105b6a50 : (cls_105b6a50 *)0x0;
}

/* @k10d cls_105d6574_delete @ 0x10517e94
 * name: verified (structural evidence: stores vtable 0x105d6574 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6574 (vtable 0x105d6574): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6574 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6574_delete(cls_105d6574 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6574 *)0x0) {
    param_1->field_0x1c = 0x105d6574/*ROM*/;
    lens_fw_update_teardown(0x38 + (uint32_t)param_1,0x3,0xc,(void *)free_heap_if_flag_set_10517e1e,0);
    exif_mem_stream_delete((ExifMemStream *)&param_1->field_0x24,2);
    exif_packer_base_delete((ExifPackerBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6574_new @ 0x10517e36
 * name: verified (structural evidence: heap_alloc(0x5c) when NULL; stores vtable 0x105d6574; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6574 (vtable 0x105d6574, 0x5c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x5c) when NULL; stores vtable 0x105d6574; returns param_1
 * @end */

cls_105b6358 * cls_105d6574_new(cls_105d6574 *param_1)

{
  if ((param_1 != (cls_105d6574 *)0x0) ||
     (param_1 = (cls_105d6574 *)heap_alloc((void *)0x5c), (cls_105b6358 *)param_1 != (cls_105b6358 *)0x0)) {
    exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)param_1));
    ((cls_105b6358 *)param_1)->field_0x1c = 0x105d6574/*ROM*/;
    ((cls_105b6358 *)param_1)->field_0x20 = 0;
    exif_mem_stream_new((ExifMemStream *)&((cls_105b6358 *)param_1)->field_0x24);
    get_lens_fw_update_status((char *)param_1 + 0x38, 3, 0xc, (vec_ctor_fn)alloc_and_zero_twelve_bytes_10517dfa);
  }
  return (cls_105b6358 *)param_1;
}

/* @k10d cls_105d65d0_delete @ 0x10518176
 * name: verified (structural evidence: stores vtable 0x105d65d0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d65d0 (vtable 0x105d65d0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d65d0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

void cls_105d65d0_delete(cls_105d65d0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d65d0 *)0x0) {
    param_1->field_0x8 = 0x105d65d0/*ROM*/;
    exif_mn_tag_filler_delete((ExifMakerNoteTagFiller *)(uintptr_t)((cls_105b6554 *)&((uint32_t *)&(param_1->field_0x1b4))[12]),2);
    exif_ifd_tag_filler_base_delete((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)&param_1->field_0x1b4), 2);
    cls_105d6608_delete((cls_105d6608 *)&param_1->field_0x140,2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0xfc),2);
    exif_makernote_wrapper_delete((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)&param_1->field_0xec),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0xb4),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0x7c),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0x44),2);
    exif_ifd_table_delete((ExifIfdTable *)(uintptr_t)(&param_1->field_0xc),2);
    exif_builder_base_delete((ExifBuilderBase *)param_1,(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d65d0_new @ 0x105180b0
 * name: verified (structural evidence: heap_alloc(0x254) when NULL; stores vtable 0x105d65d0; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d65d0 (vtable 0x105d65d0, 0x254 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x254) when NULL; stores vtable 0x105d65d0; returns param_1
 * @end */

/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

int cls_105d65d0_new(cls_105d65d0 *param_1)

{
  if ((param_1 != (cls_105d65d0 *)0x0) ||
     (param_1 = (cls_105d65d0 *)heap_alloc((void *)0x254), param_1 != (cls_105d65d0 *)0x0)) {
    exif_builder_base_new((ExifBuilderBase *)param_1);
    param_1->field_0x8 = 0x105d65d0/*ROM*/;
    exif_ifd_table_new((ExifIfdTable *)(uintptr_t)(&param_1->field_0xc),0x25);
    exif_ifd_table_new((ExifIfdTable *)(uintptr_t)(&param_1->field_0x44),0x1c);
    exif_ifd_table_new((ExifIfdTable *)(uintptr_t)(&param_1->field_0x7c),0x13);
    exif_ifd_table_new((ExifIfdTable *)(uintptr_t)(&param_1->field_0xb4),0x14);
    exif_makernote_wrapper_new((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)&param_1->field_0xec),1);
    exif_ifd_table_new((ExifIfdTable *)(uintptr_t)(&param_1->field_0xfc),0x5a);
    param_1->field_0x134 = 0;
    param_1->field_0x138 = 0;
    param_1->field_0x13c = 0;
    cls_105d6608_new((cls_105d6608 *)&param_1->field_0x140);
    exif_ifd_tag_filler_base_new((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)&param_1->field_0x1b4));
    exif_mn_tag_filler_new((ExifMakerNoteTagFiller *)(uintptr_t)((cls_105b6554 *)&((uint32_t *)&(param_1->field_0x1b4))[12]));
  }
  return (int)param_1;
}

/* @k10d cls_105d6608_delete @ 0x10519eba
 * name: verified (structural evidence: stores vtable 0x105d6608 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6608 (vtable 0x105d6608): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6608 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6608_delete(cls_105d6608 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6608 *)0x0) {
    param_1->field_0x4 = 0x105d6608/*ROM*/;
    cls_105d6c2c_delete((cls_105d6c2c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6608_new @ 0x10519e5a
 * name: verified (structural evidence: heap_alloc(0x74) when NULL; stores vtable 0x105d6608; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6608 (vtable 0x105d6608, 0x74 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x74) when NULL; stores vtable 0x105d6608; returns param_1
 * @end */

cls_105d6608 * cls_105d6608_new(cls_105d6608 *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105d6608 *)0x0) ||
     (param_1 = (cls_105d6608 *)heap_alloc((void *)0x74), param_1 != (cls_105d6608 *)0x0)) {
    cls_105d6c2c_new((cls_105d6c2c *)param_1);
    param_1->field_0x4 = 0x105d6608/*ROM*/;
    param_1->field_0x58 = 0;
    param_1->field_0x5c = 0;
    param_1->field_0x60 = 0;
    param_1->field_0x64 = 0;
    param_1->field_0x68 = 0;
    param_1->field_0x6c = 0;
    param_1->field_0x70 = 0;
    uVar1 = get_or_init_sram_buffer_1052c5b8();
    param_1->field_0x6c = uVar1;
  }
  return param_1;
}

/* @k10d cls_105d6684_delete @ 0x1051a8fc
 * name: verified (structural evidence: stores vtable 0x105d6684 to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6684 (vtable 0x105d6684): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6684 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6684_delete(cls_105d6684 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6684 *)0x0) {
    param_1->field_0x10 = 0x105d6684/*ROM*/;
    tiff_header_reader_delete((TiffHeaderReader *)(uintptr_t)(&param_1->field_0x3c),2);
    cls_105d677c_delete((cls_105d677c *)&param_1->field_0x14,2);
    exif_image_reader_base_delete((ExifImageReaderBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6684_new @ 0x1051a890
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105d6684; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6684 (vtable 0x105d6684, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105d6684; returns param_1
 * @end */

cls_105b56ec * cls_105d6684_new(cls_105d6684 *param_1)

{
  if ((param_1 != (cls_105d6684 *)0x0) ||
     (param_1 = (cls_105d6684 *)heap_alloc((void *)0x58), (cls_105b56ec *)param_1 != (cls_105b56ec *)0x0)) {
    exif_image_reader_base_new((ExifImageReaderBase *)(uintptr_t)((cls_105b56ec *)param_1));
    ((cls_105b56ec *)param_1)->field_0x10 = 0x105d6684/*ROM*/;
    cls_105d677c_new((cls_105d677c *)&((cls_105b56ec *)param_1)->field_0x14);
    tiff_header_reader_new((TiffHeaderReader *)(uintptr_t)(&((cls_105b56ec *)param_1)->field_0x3c));
    ((cls_105b56ec *)param_1)->field49_0x40 = 0;
    ((cls_105b56ec *)param_1)->field50_0x44 = 0;
    ((cls_105b56ec *)param_1)->field51_0x48 = 0;
    ((cls_105b56ec *)param_1)->field52_0x4c = 0;
    ((cls_105b56ec *)param_1)->field53_0x50 = 0;
    ((cls_105b56ec *)param_1)->field54_0x54 = 0xffffffff;
  }
  return (cls_105b56ec *)param_1;
}

/* @k10d cls_105d66dc_delete @ 0x1051af90
 * name: verified (structural evidence: stores vtable 0x105d66dc to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d66dc (vtable 0x105d66dc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d66dc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d66dc_delete(cls_105d66dc *param_1,uint param_2)

{
  if (param_1 != (cls_105d66dc *)0x0) {
    param_1->field_0x4 = 0x105d66dc/*ROM*/;
    cls_105d6dc8_delete((void *)&param_1->field_0x18,2);
    reset_vtable_and_free_if_flagged_104cee74(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d66dc_new @ 0x1051af3c
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105d66dc; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d66dc (vtable 0x105d66dc, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105d66dc; returns param_1
 * @end */

int cls_105d66dc_new(cls_105d66dc *param_1)

{
  if ((param_1 != (cls_105d66dc *)0x0) ||
     (param_1 = (cls_105d66dc *)heap_alloc((void *)0x1c), param_1 != (cls_105d66dc *)0x0)) {
    cls_105b9734_new((cls_105b9734 *)param_1);
    param_1->field_0x4 = 0x105d66dc/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    cls_105d6dc8_new((cls_105d6dc8 *)&param_1->field_0x18);
  }
  return (int)param_1;
}

/* @k10d cls_105d677c_delete @ 0x1051b310
 * name: verified (structural evidence: stores vtable 0x105d677c to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d677c (vtable 0x105d677c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d677c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d677c_delete(cls_105d677c *param_1,uint param_2)

{
  if (param_1 != (cls_105d677c *)0x0) {
    param_1->field_0x0 = 0x105d677c/*ROM*/;
    cls_105b999c_delete((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d677c_new @ 0x1051b2ac
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105d677c; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d677c (vtable 0x105d677c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105d677c; returns param_1
 * @end */

cls_105b999c * cls_105d677c_new(cls_105d677c *param_1)

{
  if ((param_1 != (cls_105d677c *)0x0) ||
     (param_1 = (cls_105d677c *)heap_alloc((void *)0x28), (cls_105b999c *)param_1 != (cls_105b999c *)0x0)) {
    cls_105b999c_new((cls_105b999c *)param_1);
    ((cls_105b999c *)param_1)->field_0x0 = 0x105d677c/*ROM*/;
    ((cls_105b999c *)param_1)->field1_0x4 = 0;
    ((cls_105b999c *)param_1)->field2_0x8 = 0;
    ((cls_105b999c *)param_1)->field3_0xc = 0;
    ((cls_105b999c *)param_1)->field4_0x10 = 0;
    ((cls_105b999c *)param_1)->field5_0x14 = 0;
    ((cls_105b999c *)param_1)->field6_0x18 = 0;
    ((cls_105b999c *)param_1)->field7_0x1c = 0;
    ((cls_105b999c *)param_1)->field8_0x20 = 1;
    ((cls_105b999c *)param_1)->field9_0x21 = 0;
    ((cls_105b999c *)param_1)->field12_0x24 = 0;
  }
  return (cls_105b999c *)param_1;
}

/* @k10d cls_105d67cc_delete @ 0x1051b7ec
 * name: verified (structural evidence: stores vtable 0x105d67cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d67cc (vtable 0x105d67cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d67cc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d67cc_delete(cls_105d67cc *param_1,uint param_2)

{
  if (param_1 != (cls_105d67cc *)0x0) {
    param_1->field_0x28 = 0x105d67cc/*ROM*/;
    cls_105b9664_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d67cc_new @ 0x1051b7ae
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105d67cc; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d67cc (vtable 0x105d67cc, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105d67cc; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x1051b7c8) overlaps instruction at (ram,0x1051b7c6)
    */

int cls_105d67cc_new(cls_105d67cc *param_1)

{
  if ((param_1 != (cls_105d67cc *)0x0) ||
     (param_1 = (cls_105d67cc *)heap_alloc((void *)0x30), param_1 != (cls_105d67cc *)0x0)) {
    cls_105b9664_new((cls_105b9664 *)param_1,1);
    param_1->field_0x28 = 0x105d67cc/*ROM*/;
    param_1->field_0x2c = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105d67dc_delete @ 0x1051b8ca
 * name: verified (structural evidence: stores vtable 0x105d67dc to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d67dc (vtable 0x105d67dc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d67dc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d67dc_delete(cls_105d67dc *param_1,uint param_2)

{
  if (param_1 != (cls_105d67dc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d67dc/*ROM*/);
    ptr_vec_alloc_delete((PtrVecAllocator *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d67dc_new @ 0x1051b896
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d67dc; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d67dc (vtable 0x105d67dc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d67dc; returns param_1
 * @end */

cls_105a5c3c * cls_105d67dc_new(cls_105d67dc *param_1)

{
  if ((param_1 != (cls_105d67dc *)0x0) ||
     (param_1 = (cls_105d67dc *)heap_alloc((void *)4), param_1 != (cls_105d67dc *)0x0)) {
    ptr_vec_alloc_new((PtrVecAllocator *)param_1);
    ((cls_105a5c3c *)param_1)->field_0x0 = (uintptr_t)((void *)0x105d67dc/*ROM*/);
  }
  return (cls_105a5c3c *)param_1;
}

/* @k10d cls_105d67fc_delete @ 0x1051b94a
 * name: verified (structural evidence: stores vtable 0x105d67fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d67fc (vtable 0x105d67fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d67fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d67fc_delete(cls_105d67fc *param_1,uint param_2)

{
  if (param_1 != (cls_105d67fc *)0x0) {
    param_1->field_0xc = (uint32_t)&DAT_105d67fc/*ROM*/;
    gui_rect_delete((GuiRect *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d67fc_new @ 0x1051b908
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d67fc; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d67fc (vtable 0x105d67fc, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d67fc; returns param_1
 * @end */

cls_105d67fc * cls_105d67fc_new(cls_105d67fc *param_1)

{
  void *pvVar1;
  
  if ((param_1 != (cls_105d67fc *)0x0) ||
     (param_1 = (cls_105d67fc *)heap_alloc((void *)0x10), param_1 != (cls_105d67fc *)0x0)) {
    gui_rect_new((GuiRect *)(void *)(param_1));
    param_1->field_0xc = (uint32_t)&DAT_105d67fc/*ROM*/;
    pvVar1 = (void *)cls_105d6afc_new(0);
    param_1->field_0x0 = (uint32_t)pvVar1;
  }
  return param_1;
}

/* @k10d cls_105d6afc_delete @ 0x1051b9e0
 * name: verified (structural evidence: stores vtable 0x105d6afc to *this; heap_free(this) under (param_2 & 1))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6afc (vtable 0x105d6afc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6afc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d6afc_delete(cls_105d6afc *param_1,uint param_2)

{
  if (param_1 != (cls_105d6afc *)0x0) {
    *(uint32_t *)&param_1->field_0x20 = (uint32_t)&DAT_105d6afc/*ROM*/;
    *(uint32_t *)&param_1->field_0x2c = (uint32_t)&DAT_105d6b3c/*ROM*/;
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    gui_filled_rect_delete((GuiFilledRect *)(uintptr_t)((cls_105b3d9c *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105d6afc_new @ 0x1051b994
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105d6afc; returns param_1)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d6afc (vtable 0x105d6afc, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105d6afc; returns param_1
 * @end */

uint16_t * cls_105d6afc_new(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x30), param_1 != (uint16_t *)0x0)) {
    gui_filled_rect_new((GuiFilledRect *)(uintptr_t)((void *)param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x16)));
    *(void **)(param_1 + 0x10) = &DAT_105d6afc/*ROM*/;
    *(void **)(param_1 + 0x16) = &DAT_105d6b3c/*ROM*/;
  }
  return param_1;
}

/* @k10d compute_cumulative_offsets_10519cb4 @ 0x10519cb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calculates cumulative sums of four values from a struct and stores them in offset
 *   fields.
 * summary:
 *   The function reads a base value from param_1[1] and then iteratively adds results from
 *   sum_two_values_plus_six on four consecutive sub-structures (at offsets 3, 0x11, 0x1f,
 *   0x2d). It stores the running total into specific fields (0xd, 0x1b, 0x29, 0x37) and
 *   calls store_pointer_in_array_and_notify with these values. Finally, it sums the four
 *   values again plus 8 and stores the result in param_1[0].
 * @end */

void compute_cumulative_offsets_10519cb4(cls_105d65d0 *_self_p1)

{
  int *param_1 = (int *)(void *)_self_p1;
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  
  iVar6 = param_1[1];
  piVar1 = param_1 + 3;
  param_1[0xd] = iVar6;
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)piVar1));
  iVar2 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar1));
  iVar6 = iVar6 + iVar2;
  piVar8 = param_1 + 0x11;
  param_1[0x1b] = iVar6;
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)piVar8));
  iVar2 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar8));
  iVar2 = iVar2 + iVar6;
  piVar7 = param_1 + 0x1f;
  param_1[0x29] = iVar2;
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)piVar7));
  iVar3 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar7));
  piVar4 = param_1 + 0x2d;
  param_1[0x37] = iVar3 + iVar2;
  exif_ifd_table_layout_offsets((ExifIfdTable *)(uintptr_t)((int)piVar4));
  exif_subifd_tag_entry_set_subifd((ExifSubIfdTagEntry *)(uintptr_t)((void *)param_1[0x4d]),piVar8,iVar6,0);
  exif_subifd_tag_entry_set_subifd((ExifSubIfdTagEntry *)(uintptr_t)((void *)param_1[0x4d]),piVar7,iVar2,1);
  exif_subifd_tag_entry_set_subifd((ExifSubIfdTagEntry *)(uintptr_t)((void *)param_1[0x4e]),piVar4,iVar3 + iVar2,0);
  exif_makernote_wrapper_set_offset((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)(param_1 + 0x3b)),*(int *)(param_1[0x4f] + 8));
  iVar2 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar1));
  iVar3 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar8));
  iVar6 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar7));
  iVar5 = exif_ifd_table_get_total_size((ExifIfdTable *)(uintptr_t)(piVar4));
  *param_1 = iVar2 + 8 + iVar3 + iVar6 + iVar5;
  return;
}

/* @k10d compute_four_buffer_offsets @ 0x10519dc6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calculates and stores four 32-bit offset values into slots of a structure array.
 * summary:
 *   The function calls exif_image_slot_table_get_slot four times with indices 0, 1, 3,
 *   and 2 to obtain pointers to specific elements within a structure array. It writes a
 *   value from param_1 to the offset 0x30 of the first element. For the second element, it
 *   sums a value from param_1[0x4f] and a virtual call result. For the third and fourth
 *   elements, it calculates offsets by adding a masked value from offset 0x18 to the value
 *   at offset 0x30 of the previous element in the sequence.
 * @end */

void compute_four_buffer_offsets(cls_105d65d0 *_self_p1,void *param_2)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),0);
  *(uint32_t *)(iVar1 + 0x30) = *param_1;
  iVar2 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),1);
  iVar4 = *(int *)(param_1[0x4f] + 8);
  iVar3 = exif_makernote_wrapper_get_total_size((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)(param_1 + 0x3b)));
  *(int *)(iVar2 + 0x30) = iVar4 + iVar3;
  iVar2 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),3);
  *(uint *)(iVar2 + 0x30) = *(int *)(iVar1 + 0x30) + (*(int *)(iVar1 + 0x18) + 3U & 0xfffffffc);
  iVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(param_2),2);
  *(uint *)(iVar1 + 0x30) = *(int *)(iVar2 + 0x30) + (*(int *)(iVar2 + 0x18) + 3U & 0xfffffffc);
  return;
}

/* @k10d construct_specialized_object @ 0x10517196
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint construct_specialized_object(uint32_t param_1,int param_2)

{
  uint32_t uVar1;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar2;
  uint16_t uVar3;
  
  if (param_2 == 0xfe) {
    uVar2 = 0xfe;
    uVar3 = 4;
  }
  else {
    if (param_2 != 0xff) {
      return 0;
    }
    uVar2 = 0xff;
    uVar3 = 3;
  }
  uVar1 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar2,uVar3,1,0);
  return (uint)uVar1;
}

/* @k10d convert_bytes_to_uint_array @ 0x1051b4ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies a byte buffer into an array of 32-bit integers, handling endianness based on a
 *   flag.
 * summary:
 *   The function calculates a source pointer using offsets from param_1 and calls
 *   allocate_buffer_segment to validate or retrieve the buffer. It then iterates through
 *   param_3 elements, reading 4 bytes at a time and assembling them into 32-bit integers in
 *   param_2. The byte order (endianness) is determined by the value at param_1 + 0x20: if
 *   zero, it uses little-endian assembly (LSB first); otherwise, it uses big-endian
 *   assembly (MSB first). It returns 1 on success (if allocate_buffer_segment returns non-
 *   zero) and 0 otherwise.
 * @end */

uint32_t convert_bytes_to_uint_array(cls_105d677c *param_1,uint *param_2,int param_3,int param_4)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  int iVar7;
  int iVar8;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar8 = param_1->field_0x1c + param_4 + param_1->field_0x24;
  iVar7 = allocate_buffer_segment((int)(param_1),(uint)(iVar8),(uint)(param_3 << 2));
  if (iVar7 != 0) {
    pbVar5 = (byte *)(param_1->field_0x4 + (iVar8 - param_1->field_0xc));
    if (param_1->field_0x20 == '\0') {
      if (param_3 != 0) {
        iVar7 = param_3 + -3;
        if (2 < iVar7) {
          do {
            *param_2 = (uint)pbVar5[3] << 0x18 | (uint)pbVar5[2] << 0x10 | (uint)pbVar5[1] << 8 |
                       (uint)*pbVar5;
            param_2[1] = (uint)pbVar5[7] << 0x18 | (uint)pbVar5[6] << 0x10 | (uint)pbVar5[5] << 8 |
                         (uint)pbVar5[4];
            pbVar6 = pbVar5 + 8;
            pbVar2 = pbVar5 + 0xb;
            pbVar3 = pbVar5 + 10;
            pbVar4 = pbVar5 + 9;
            pbVar5 = pbVar5 + 0xc;
            param_2[2] = (uint)*pbVar2 << 0x18 | (uint)*pbVar3 << 0x10 | (uint)*pbVar4 << 8 |
                         (uint)*pbVar6;
            iVar7 = iVar7 + -3;
            param_2 = param_2 + 3;
          } while (-1 < iVar7);
        }
        for (iVar7 = iVar7 + 2; -1 < iVar7; iVar7 = iVar7 + -1) {
          pbVar2 = pbVar5 + 3;
          pbVar3 = pbVar5 + 2;
          pbVar4 = pbVar5 + 1;
          bVar1 = *pbVar5;
          pbVar5 = pbVar5 + 4;
          *param_2 = (uint)*pbVar2 << 0x18 | (uint)*pbVar3 << 0x10 | (uint)*pbVar4 << 8 |
                     (uint)bVar1;
          param_2 = param_2 + 1;
        }
      }
    }
    else if (param_3 != 0) {
      iVar7 = param_3 + -3;
      if (2 < iVar7) {
        do {
          *param_2 = (uint)*pbVar5 << 0x18 | (uint)pbVar5[1] << 0x10 | (uint)pbVar5[2] << 8 |
                     (uint)pbVar5[3];
          param_2[1] = (uint)pbVar5[4] << 0x18 | (uint)pbVar5[5] << 0x10 | (uint)pbVar5[6] << 8 |
                       (uint)pbVar5[7];
          pbVar6 = pbVar5 + 8;
          pbVar2 = pbVar5 + 9;
          pbVar3 = pbVar5 + 10;
          pbVar4 = pbVar5 + 0xb;
          pbVar5 = pbVar5 + 0xc;
          param_2[2] = (uint)*pbVar6 << 0x18 | (uint)*pbVar2 << 0x10 | (uint)*pbVar3 << 8 |
                       (uint)*pbVar4;
          iVar7 = iVar7 + -3;
          param_2 = param_2 + 3;
        } while (-1 < iVar7);
      }
      for (iVar7 = iVar7 + 2; -1 < iVar7; iVar7 = iVar7 + -1) {
        bVar1 = *pbVar5;
        pbVar2 = pbVar5 + 1;
        pbVar3 = pbVar5 + 2;
        pbVar4 = pbVar5 + 3;
        pbVar5 = pbVar5 + 4;
        *param_2 = (uint)bVar1 << 0x18 | (uint)*pbVar2 << 0x10 | (uint)*pbVar3 << 8 | (uint)*pbVar4;
        param_2 = param_2 + 1;
      }
    }
    uStack_c = 1;
  }
  return uStack_c;
}

/* @k10d copy_bytes_from_object_offset @ 0x1051b346
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies a byte range from an object's internal buffer to a destination pointer,
 *   returning a success flag.
 * summary:
 *   Calculates a source offset within the object (param_1) using fields at +0x1c, +0x24,
 *   and param_4. Calls allocate_buffer_segment to validate or prepare the offset; if
 *   successful, it performs a byte-wise copy of param_3 bytes from the calculated source
 *   address to param_2. Returns 1 on success, 0 on failure.
 * @end */

uint32_t copy_bytes_from_object_offset(cls_105d677c *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar4 = param_1->field_0x1c + param_4 + param_1->field_0x24;
  iVar2 = allocate_buffer_segment((int)(param_1),(uint)(iVar4), (uint)((uint32_t)param_3));
  if (iVar2 != 0) {
    iVar4 = param_1->field_0x4 + (iVar4 - param_1->field_0xc);
    iVar2 = 0;
    if (param_3 != 0) {
      iVar3 = param_3 + -3;
      if (2 < iVar3) {
        do {
          *(uint8_t *)(iVar2 + param_2) = *(uint8_t *)(iVar2 + iVar4);
          iVar1 = iVar2 + 2;
          *(uint8_t *)(iVar2 + 1 + param_2) = *(uint8_t *)(iVar2 + 1 + iVar4);
          iVar2 = iVar2 + 3;
          iVar3 = iVar3 + -3;
          *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + iVar4);
        } while (-1 < iVar3);
      }
      for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(uint8_t *)(iVar2 + param_2) = *(uint8_t *)(iVar2 + iVar4);
        iVar2 = iVar2 + 1;
      }
    }
    uStack_c = 1;
  }
  return uStack_c;
}

/* @k10d copy_bytes_with_byte_swap @ 0x1051b3c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 bytes from a computed offset in param_1 to param_2, byte-swapping 16-bit
 *   words if a flag is set.
 * summary:
 *   Calculates a source offset using fields at param_1+0x1c, param_4, and param_1+0x24,
 *   then calls allocate_buffer_segment to validate or prepare the region. If successful, it
 *   copies param_3 bytes from the calculated source address to param_2. If the byte at
 *   param_1+0x20 is zero, it performs a byte-swap (endianness conversion) on 16-bit words
 *   during the copy; otherwise, it performs a standard byte-wise copy. Returns 1 on
 *   success, 0 on failure.
 * @end */

uint32_t copy_bytes_with_byte_swap(cls_105d677c *param_1,uint16_t *param_2,int param_3,int param_4)

{
  uint16_t *puVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar3 = param_1->field_0x1c + param_4 + param_1->field_0x24;
  iVar2 = allocate_buffer_segment((int)(param_1),(uint)(iVar3),(uint)(param_3 << 1));
  if (iVar2 != 0) {
    puVar1 = (uint16_t *)(param_1->field_0x4 + (iVar3 - param_1->field_0xc));
    if (param_1->field_0x20 == '\0') {
      if (param_3 != 0) {
        iVar2 = param_3 + -3;
        if (2 < iVar2) {
          do {
            *param_2 = CONCAT11(*(uint8_t *)((int)puVar1 + 1),*(uint8_t *)puVar1);
            param_2[1] = CONCAT11(*(uint8_t *)((int)puVar1 + 3),*(uint8_t *)(puVar1 + 1));
            param_2[2] = CONCAT11(*(uint8_t *)((int)puVar1 + 5),*(uint8_t *)(puVar1 + 2));
            param_2 = param_2 + 3;
            iVar2 = iVar2 + -3;
            puVar1 = puVar1 + 3;
          } while (-1 < iVar2);
        }
        for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
          *param_2 = CONCAT11(*(uint8_t *)((int)puVar1 + 1),*(uint8_t *)puVar1);
          param_2 = param_2 + 1;
          puVar1 = puVar1 + 1;
        }
      }
    }
    else if (param_3 != 0) {
      iVar2 = param_3 + -3;
      if (2 < iVar2) {
        do {
          *param_2 = *puVar1;
          param_2[1] = puVar1[1];
          param_2[2] = puVar1[2];
          param_2 = param_2 + 3;
          iVar2 = iVar2 + -3;
          puVar1 = puVar1 + 3;
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        *param_2 = *puVar1;
        param_2 = param_2 + 1;
        puVar1 = puVar1 + 1;
      }
    }
    uStack_c = 1;
  }
  return uStack_c;
}

/* @k10d copy_string_to_heap_field @ 0x10519ef2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t copy_string_to_heap_field(cls_105d6608 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  uVar2 = populate_ui_text_fields((cls_105d6ce0 *)param_1);
  iVar3 = count_string_bytes((char *)&param_1->field_0x2c);
  if (0 < iVar3) {
    iVar1 = iVar3 + -1;
    do {
      if (((uint8_t *)&param_1->field_0x2c)[iVar1] != ' ') break;
      iVar1 = iVar1 + -1;
      iVar3 = iVar3 + -1;
    } while (-1 < iVar1);
  }
  iVar4 = heap_alloc_2(iVar3 + 1);
  param_1->field_0x70 = iVar4;
  iVar1 = iVar3;
  while (iVar1 != 0) {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + iVar4) = ((uint8_t *)&param_1->field_0x2c)[iVar1];
  }
  *(uint8_t *)(param_1->field_0x70 + iVar3) = 0;
  return uVar2;
}

/* @k10d copy_two_buffers_and_pack_metadata_10517fcc @ 0x10517fcc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void copy_two_buffers_and_pack_metadata_10517fcc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)(param_1 + 4)),1);
  iVar1 = *(int *)(iVar4 + 0x30);
  iVar2 = *(int *)(param_1 + 0x14);
  iVar3 = *(int *)(iVar4 + 0x2c);
  iVar4 = *(int *)(iVar4 + 0x18);
  while (iVar4 != 0) {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar2 + iVar1) = *(uint8_t *)(iVar4 + iVar3);
  }
  iVar5 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)(param_1 + 4)),0);
  iVar1 = *(int *)(iVar5 + 0x30);
  iVar2 = *(int *)(param_1 + 0x14);
  iVar3 = *(int *)(iVar5 + 0x2c);
  iVar4 = *(int *)(iVar5 + 0x18);
  while (iVar4 != 0) {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar2 + iVar1) = *(uint8_t *)(iVar4 + iVar3);
  }
  iVar4 = *(int *)(iVar5 + 0x30);
  iVar1 = *(int *)(iVar5 + 0x18);
  *(uint32_t *)(param_1 + 0x38) = 0;
  *(uint32_t *)(param_1 + 0x3c) = *(uint32_t *)(param_1 + 0x14);
  *(uint *)(param_1 + 0x40) = iVar4 + (iVar1 + 3U & 0xfffffffc);
  iVar4 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)(param_1 + 4)),3);
  *(uint32_t *)(param_1 + 0x44) = *(uint32_t *)(iVar4 + 0x30);
  *(uint32_t *)(param_1 + 0x48) = *(uint32_t *)(iVar4 + 0x2c);
  *(uint *)(param_1 + 0x4c) = *(int *)(iVar4 + 0x18) + 3U & 0xfffffffc;
  iVar4 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(*(void **)(param_1 + 4)),2);
  *(uint32_t *)(param_1 + 0x50) = *(uint32_t *)(iVar4 + 0x30);
  *(uint32_t *)(param_1 + 0x54) = *(uint32_t *)(iVar4 + 0x2c);
  *(uint32_t *)(param_1 + 0x58) = *(uint32_t *)(iVar4 + 0x18);
  return;
}

/* @k10d copy_two_words_and_init_field @ 0x10517efa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t copy_two_words_and_init_field(cls_105d6574 *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  param_1->field_0x14 = *param_2;
  uVar1 = param_2[1];
  param_1->field_0x18 = uVar1;
  param_1->field_0x28 = param_1->field_0x14;
  param_1->field_0x2c = uVar1;
  exif_mem_stream_set_big_endian((ExifMemStream *)&param_1->field_0x24, (uint8_t)(1));
  return 1;
}

/* @k10d dispatch_by_two_flags @ 0x1051b05e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of two callees based on the values of param_3 and param_4, returning
 *   1 on success or 0 on invalid input.
 * summary:
 *   The function acts as a small dispatcher. If param_3 is non-zero, it returns 0. If
 *   param_3 is 0, it checks param_4: if 0, it calls dispatch_on_short_code; if 1, it calls
 *   dispatch_on_two_byte_code with a value from offset 0x14 of param_1; if 2, it calls
 *   dispatch_on_two_byte_code with a value from offset 0xc of param_1. It returns 1 for
 *   these valid cases and 0 otherwise. It is called as virtual method slot 3 of class
 *   cls_105d66dc.
 * @end */

uint32_t dispatch_by_two_flags(int param_1,void *param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if (param_3 == 0) {
    if (param_4 == 0) {
      dispatch_on_short_code(param_1,param_2);
      uVar1 = 1;
    }
    else if (param_4 == 1) {
      dispatch_on_two_byte_code(param_1,*(uint32_t *)(param_1 + 0x14),param_2);
      uVar1 = 1;
    }
    else if (param_4 == 2) {
      dispatch_on_two_byte_code(param_1,*(uint32_t *)(param_1 + 0xc),param_2);
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d dispatch_class_constructor_by_id_10517404 @ 0x10517404
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Selects and invokes a constructor for one of two class types based on an integer ID
 *   parameter.
 * summary:
 *   The function branches on param_2 to determine which object class to instantiate. For
 *   IDs 0x828d and 0x828e, it calls construct_object_with_vtable (constructor for
 *   cls_105b6a30) with specific arguments. For IDs 0x8769 and 0x8825, it calls
 *   construct_cls_105b6d0c (constructor for cls_105b6d0c). It returns the result of the
 *   constructor call or 0 if the ID is unrecognized.
 * @end */

uint dispatch_class_constructor_by_id_10517404(uint32_t param_1,int param_2)

{
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  int iVar1;
  uint16_t uVar4;
  uint32_t uVar3;
  uint16_t uVar5;
  
  if (param_2 == 0x828d) {
    uVar4 = 0x828d;
    uVar5 = 3;
    uVar3 = 2;
  }
  else {
    if (param_2 != 0x828e) {
      if (param_2 == 0x8769) {
        uVar3 = 0x8769;
      }
      else {
        if (param_2 != 0x8825) {
          return 0;
        }
        uVar3 = 0x8825;
      }
      iVar1 = (uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),uVar3,4,1,0);
      return iVar1;
    }
    uVar4 = 0x828e;
    uVar5 = 1;
    uVar3 = 0;
  }
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar4,uVar5,uVar3,0);
  return (uint)uVar2;
}

/* @k10d dispatch_event_by_code_1051a08a @ 0x1051a08a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to a specific handler based on a 16-bit event code read from param_2.
 * summary:
 *   Reads the first ushort from param_2 and uses a binary-search-like if/else chain to call
 *   one of ~25 distinct handler functions if the code matches a known value. If no specific
 *   handler matches, it falls through to a generic handler dispatch_command_by_id_1051c540
 *   passing all four original parameters. Returns 1 for specific matches or the result of
 *   the generic handler otherwise.
 * @end */

/* WARNING: Instruction at (ram,0x1051a0a0) overlaps instruction at (ram,0x1051a09e)
    */

uint32_t dispatch_event_by_code_1051a08a(cls_105d6608 *param_1,ushort *param_2,uint *param_3,uint32_t param_4)

{
  ushort uVar1;
  uint32_t uVar2;
  
  uVar1 = *param_2;
  if (uVar1 == 0xc61f) {
    dispatch_two_value_update((uint32_t)param_1, (uint32_t)param_2);
    return 1;
  }
  if (uVar1 < 0xc620) {
    if (uVar1 == 0xc614) {
      forward_object_field_to_helper((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0xc615) {
      if (uVar1 == 0x828e) {
        initialize_four_channel_state((uint32_t)(param_1),(void *)(param_2),(int)(0));
        return 1;
      }
      if (uVar1 < 0x828f) {
        if (uVar1 == 0x103) {
          map_mode_to_flag_and_send((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
          return 1;
        }
        if (uVar1 == 0x828d) {
          set_two_flags_by_param((uint32_t)(param_1),(void *)(param_2),(int)(0));
          return 1;
        }
      }
      else {
        if (uVar1 == 0xc612) {
          write_four_bytes_to_fixed_address((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc613) {
          write_four_bytes_to_rodata((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0xc619) {
        call_helper_twice_with_indices_1051a398((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xc61a) {
        if (uVar1 == 0xc616) {
          call_helper_three_times_with_indices((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc617) {
          call_helper_with_two_args_1051a384((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xc61a) {
          write_four_values_by_mode((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc61d) {
          call_helper_with_shifted_mask((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc61e) {
          iterate_over_structured_entries((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
  }
  else {
    if (uVar1 == 0xc62b) {
      enable_two_channels_1051a7dc((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0xc62c) {
      if (uVar1 == 0xc622) {
        iterate_and_call_with_deref_values_1051a6ba((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xc623) {
        if (uVar1 == 0xc620) {
          dispatch_param_update_by_type((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc621) {
          iterate_and_call_with_deref_values_1051a67c((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xc627) {
          iterate_over_double_length_array((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc628) {
          write_six_values_to_target((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc62a) {
          write_two_values_to_object((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0xc62e) {
        enable_two_channels_1051a840((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xc62f) {
        if (uVar1 == 0xc62c) {
          call_helper_twice_with_indices_1051a804((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc62d) {
          call_helper_with_two_args_1051a82c((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xc632) {
          enable_two_channels_1051a868((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc65a) {
          call_helper_with_fixed_args_1051a654((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xc65b) {
          call_helper_with_fixed_args_1051a668((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
  }
  uVar2 = dispatch_command_by_id_1051c540((cls_105d6c2c *)param_1,param_2,param_3,param_4);
  return uVar2;
}

/* @k10d dispatch_event_to_class_ctor @ 0x105171c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit event code to a class constructor call with specific parameters.
 * summary:
 *   The function acts as a switch statement on param_2, selecting one of several class
 *   constructors (construct_object_with_vtable or construct_cls_105b6d0c) based on the
 *   input value. It passes the event code and other constants (uVar4, uVar5) as arguments
 *   to the selected constructor. The caller is a virtual method, suggesting this is part of
 *   an event handling or object creation mechanism.
 * @end */

/* WARNING: Instruction at (ram,0x105171dc) overlaps instruction at (ram,0x105171da)
    */

uint dispatch_event_to_class_ctor(uint32_t param_1,uint param_2)

{
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  int iVar1;
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar3 = (uint16_t)param_2;
  if (param_2 == 0x116) goto code_r0x1051731c;
  if ((int)param_2 < 0x117) {
    if (param_2 != 0x106) {
      if ((int)param_2 < 0x107) {
        if ((param_2 == 0x100) || (param_2 == 0x101)) goto code_r0x1051731c;
        if (param_2 == 0x102) {
          uVar3 = 0x102;
          uVar4 = 3;
          uVar5 = 0;
          goto code_r0x1051737a;
        }
        if (param_2 != 0x103) {
          return 0;
        }
      }
      else {
        if (param_2 == 0x111) {
code_r0x1051731c:
          uVar4 = 4;
          goto code_r0x105172bc;
        }
        if ((int)param_2 < 0x112) {
          if ((param_2 != 0x10f) && (param_2 != 0x110)) {
            return 0;
          }
          goto code_r0x105172e8;
        }
        if (param_2 == 0x112) {
          uVar3 = 0x112;
        }
        else {
          if (param_2 != 0x115) {
            return 0;
          }
          uVar3 = 0x115;
        }
      }
    }
code_r0x10517346:
    uVar4 = 3;
  }
  else {
    if (param_2 == 0x128) goto code_r0x10517346;
    if (0x128 < (int)param_2) {
      if (param_2 == 0x13e) {
        uVar3 = 0x13e;
        uVar4 = 5;
        uVar5 = 2;
        goto code_r0x1051737a;
      }
      if (0x13e < (int)param_2) {
        if (param_2 != 0x13f) {
          if (param_2 != 0x14a) {
            return 0;
          }
          iVar1 = (uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),0x14a,4,2,0);
          return iVar1;
        }
        uVar3 = 0x13f;
        uVar4 = 5;
        uVar5 = 6;
        goto code_r0x1051737a;
      }
      if (param_2 == 0x131) {
        uVar3 = 0x131;
        uVar4 = 2;
        uVar5 = 0x18;
        goto code_r0x1051737a;
      }
      if (param_2 != 0x132) {
        return 0;
      }
code_r0x105172e8:
      uVar4 = 2;
      uVar5 = 0x14;
      goto code_r0x1051737a;
    }
    if (param_2 == 0x117) goto code_r0x1051731c;
    if (param_2 == 0x11a) {
      uVar3 = 0x11a;
      uVar4 = 5;
    }
    else {
      if (param_2 != 0x11b) {
        if (param_2 != 0x11c) {
          return 0;
        }
        goto code_r0x10517346;
      }
      uVar3 = 0x11b;
      uVar4 = 5;
    }
  }
code_r0x105172bc:
  uVar5 = 1;
code_r0x1051737a:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  return (uint)uVar2;
}

/* @k10d dispatch_event_to_object_10517672 @ 0x10517672
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit event ID to a constructor argument and instantiates a cls_105b6a30
 *   object.
 * summary:
 *   The function acts as a factory or dispatcher for a specific range of event IDs
 *   (0xc612-0xc692). It validates the input ID against a large switch statement,
 *   determining specific parameters (uVar2, uVar3) for each valid case. It then calls
 *   construct_object_with_vtable, which is the constructor for class cls_105b6a30, passing
 *   the mapped ID and parameters. The return value is the result of the constructor call
 *   (likely the object pointer or status).
 * @end */

uint32_t dispatch_event_to_object_10517672(uint32_t param_1,int param_2)

{
  uint32_t uVar1;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar2;
  uint32_t uVar3;
  
  if (param_2 == 0xc629) {
    uVar1 = 0xc629;
    uVar2 = 5;
    goto code_r0x10517af8;
  }
  if (param_2 < 0xc62a) {
    if (param_2 == 0xc61d) {
      uVar1 = 0xc61d;
      uVar2 = 4;
      goto code_r0x10517ad6;
    }
    if (param_2 < 0xc61e) {
      if (param_2 != 0xc617) {
        if (param_2 < 0xc618) {
          if (param_2 == 0xc614) {
            uVar1 = 0xc614;
            uVar2 = 2;
            uVar3 = 0x14;
            goto code_r0x10517d78;
          }
          if (0xc614 < param_2) {
            if (param_2 == 0xc615) {
              uVar1 = 0xc615;
              goto code_r0x10517cfc;
            }
            if (param_2 != 0xc616) {
              return 0;
            }
            uVar1 = 0xc616;
            uVar2 = 1;
code_r0x10517ab8:
            uVar3 = 3;
            goto code_r0x10517d78;
          }
          if (param_2 == 0xc612) {
            uVar1 = 0xc612;
            uVar2 = 1;
          }
          else {
            if (param_2 != 0xc613) {
              return 0;
            }
            uVar1 = 0xc613;
            uVar2 = 1;
          }
        }
        else {
          if (param_2 != 0xc61a) {
            if (0xc61a < param_2) {
              if (param_2 == 0xc61b) {
                uVar1 = 0xc61b;
              }
              else {
                if (param_2 != 0xc61c) {
                  return 0;
                }
                uVar1 = 0xc61c;
              }
              goto code_r0x10517d6e;
            }
            if (param_2 == 0xc618) {
              uVar1 = 0xc618;
              uVar2 = 3;
              goto code_r0x10517aa4;
            }
            if (param_2 != 0xc619) {
              return 0;
            }
            uVar1 = 0xc619;
            uVar2 = 3;
            goto code_r0x10517af8;
          }
          uVar1 = 0xc61a;
          uVar2 = 4;
        }
code_r0x10517a64:
        uVar3 = 4;
        goto code_r0x10517d78;
      }
      uVar1 = 0xc617;
      goto code_r0x10517cc4;
    }
    if (param_2 == 0xc623) {
      uVar1 = 0xc623;
    }
    else {
      if (param_2 < 0xc624) {
        if (param_2 == 0xc620) {
          uVar1 = 0xc620;
          uVar2 = 4;
        }
        else {
          if (0xc620 < param_2) {
            if (param_2 == 0xc621) {
              uVar1 = 0xc621;
            }
            else {
              if (param_2 != 0xc622) {
                return 0;
              }
              uVar1 = 0xc622;
            }
            goto code_r0x10517ba6;
          }
          if (param_2 == 0xc61e) {
            uVar1 = 0xc61e;
            uVar2 = 5;
          }
          else {
            if (param_2 != 0xc61f) {
              return 0;
            }
            uVar1 = 0xc61f;
            uVar2 = 4;
          }
        }
code_r0x10517af8:
        uVar3 = 2;
        goto code_r0x10517d78;
      }
      if (param_2 == 0xc626) {
        uVar1 = 0xc626;
      }
      else {
        if (0xc626 < param_2) {
          if (param_2 == 0xc627) {
            uVar1 = 0xc627;
            uVar2 = 5;
          }
          else {
            if (param_2 != 0xc628) {
              return 0;
            }
            uVar1 = 0xc628;
            uVar2 = 5;
          }
          goto code_r0x10517ab8;
        }
        if (param_2 == 0xc624) {
          uVar1 = 0xc624;
        }
        else {
          if (param_2 != 0xc625) {
            return 0;
          }
          uVar1 = 0xc625;
        }
      }
    }
code_r0x10517ba6:
    uVar2 = 10;
    uVar3 = 9;
    goto code_r0x10517d78;
  }
  if (param_2 == 0xc635) {
    uVar1 = 0xc635;
code_r0x10517cc4:
    uVar2 = 3;
    goto code_r0x10517ad6;
  }
  if (param_2 < 0xc636) {
    if (param_2 != 0xc62f) {
      if (param_2 < 0xc630) {
        if (param_2 == 0xc62c) {
          uVar1 = 0xc62c;
          goto code_r0x10517cd8;
        }
        if (param_2 < 0xc62d) {
          if (param_2 != 0xc62a) {
            if (param_2 != 0xc62b) {
              return 0;
            }
            uVar1 = 0xc62b;
            goto code_r0x10517cd8;
          }
          uVar1 = 0xc62a;
          uVar2 = 10;
        }
        else {
          if (param_2 != 0xc62d) {
            if (param_2 != 0xc62e) {
              return 0;
            }
            uVar1 = 0xc62e;
            goto code_r0x10517cd8;
          }
          uVar1 = 0xc62d;
          uVar2 = 4;
        }
      }
      else {
        if (param_2 == 0xc632) {
          uVar1 = 0xc632;
        }
        else if (param_2 < 0xc633) {
          if (param_2 == 0xc630) {
            uVar1 = 0xc630;
            uVar2 = 5;
            goto code_r0x10517a64;
          }
          if (param_2 != 0xc631) {
            return 0;
          }
          uVar1 = 0xc631;
        }
        else {
          if (param_2 != 0xc633) {
            if (param_2 != 0xc634) {
              return 0;
            }
            uVar1 = 0xc634;
            uVar2 = 1;
            goto code_r0x10517aa4;
          }
          uVar1 = 0xc633;
        }
code_r0x10517cd8:
        uVar2 = 5;
      }
code_r0x10517ad6:
      uVar3 = 1;
      goto code_r0x10517d78;
    }
    uVar1 = 0xc62f;
code_r0x10517cfc:
    uVar2 = 2;
  }
  else {
    if (param_2 == 0xc68c) {
      uVar1 = 0xc68c;
    }
    else {
      if (param_2 < 0xc68d) {
        if (param_2 == 0xc65c) {
          uVar1 = 0xc65c;
          goto code_r0x10517cd8;
        }
        if (param_2 < 0xc65d) {
          if (param_2 == 0xc65a) {
            uVar1 = 0xc65a;
          }
          else {
            if (param_2 != 0xc65b) {
              return 0;
            }
            uVar1 = 0xc65b;
          }
          goto code_r0x10517cc4;
        }
        if (param_2 == 0xc65d) {
          uVar1 = 0xc65d;
          uVar2 = 1;
          uVar3 = 0x10;
          goto code_r0x10517d78;
        }
        if (param_2 != 0xc68b) {
          return 0;
        }
        uVar1 = 0xc68b;
        goto code_r0x10517cfc;
      }
      if (param_2 != 0xc68f) {
        if (param_2 < 0xc690) {
          if (param_2 == 0xc68d) {
            uVar1 = 0xc68d;
            uVar2 = 4;
            goto code_r0x10517a64;
          }
          if (param_2 != 0xc68e) {
            return 0;
          }
          uVar1 = 0xc68e;
          uVar2 = 4;
        }
        else {
          if (param_2 == 0xc690) {
            uVar1 = 0xc690;
          }
          else {
            if (param_2 == 0xc691) {
              uVar1 = 0xc691;
              goto code_r0x10517d5a;
            }
            if (param_2 != 0xc692) {
              return 0;
            }
            uVar1 = 0xc692;
          }
code_r0x10517d6e:
          uVar2 = 10;
        }
        goto code_r0x10517aa4;
      }
      uVar1 = 0xc68f;
    }
code_r0x10517d5a:
    uVar2 = 7;
  }
code_r0x10517aa4:
  uVar3 = 0;
code_r0x10517d78:
  uVar1 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar1,uVar2,uVar3,0);
  return uVar1;
}

/* @k10d dispatch_message_by_type_1051b110 @ 0x1051b110
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_message_by_type_1051b110(int param_1,ushort *param_2)

{
  ushort uVar1;
  
  uVar1 = *param_2;
  if (uVar1 == 0x9003) {
    check_and_copy_if_type_two(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
  }
  else if (uVar1 < 0x9004) {
    if (uVar1 == 0x829a) {
      check_type_and_copy_two_values_1051e070(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
    }
    else if (uVar1 == 0x829d) {
      check_type_and_copy_two_values_1051e0ac(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
    }
    else if (uVar1 == 0x8827) {
      check_type_and_store_result(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
    }
  }
  else if (uVar1 == 0x9204) {
    check_and_extract_pair_values(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
  }
  else if (uVar1 == 0x9207) {
    map_mode_status_to_code(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
  }
  else if (uVar1 == 0x920a) {
    check_and_copy_two_values(param_1 + 0x18,*(int *)(param_1 + 8),param_2);
  }
  return 1;
}

/* @k10d dispatch_mode_transition_1051a964 @ 0x1051a964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint dispatch_mode_transition_1051a964(cls_105d6684 *param_1,int param_2)

{
  int iVar1;
  char cVar2;
  bool bVar3;
  uint uVar4;
  
  param_1->field_0x4 = param_2;
  iVar1 = exif_image_reader_base_is_ready((ExifImageReaderBase *)(uintptr_t)((int)(param_1)));
  uVar4 = 0;
  if (iVar1 != 0) {
    iVar1 = *(int *)(param_1->field_0x4 + 4);
    param_1->field_0x54 = iVar1;
    switch(iVar1) {
    case 0:
    case 1:
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        uVar4 = exif_image_reader_base_read_direct((ExifImageReaderBase *)(uintptr_t)((int)param_1),param_1->field_0x54);
      }
      break;
    case 2:
    case 3:
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        bVar3 = exif_image_reader_base_read_chunked((ExifImageReaderBase *)(uintptr_t)((int *)param_1),param_1->field_0x54);
        uVar4 = (uint)bVar3;
      }
      break;
    case -2:
    case -1:
      iVar1 = cls_105b9724_new((cls_105b9724 *)0x0);
      uVar4 = initialize_object_from_source_1051ac4e((int)param_1,iVar1);
      (((vtbl_entry*)(param_1->field_0x10))[7].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[7].adj,iVar1);
    default:
      break;
    }
  }
  return uVar4;
}

/* @k10d dispatch_on_mode_param @ 0x1051b024
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of two handlers based on the value of param_3, returning 1 for
 *   unknown modes.
 * summary:
 *   This function acts as a simple switch on param_3. If param_3 is 0, it calls
 *   dispatch_by_two_flags with all five arguments. If param_3 is 1, it calls
 *   dispatch_message_by_type_1051b110 with no arguments. For any other value, it returns 1
 *   directly. It is virtual slot 3 of class cls_105d66dc.
 * @end */

uint32_t dispatch_on_mode_param(cls_105d66dc *param_1,void *param_2,int param_3,int param_4,int param_5)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = dispatch_by_two_flags((int)param_1,param_2,param_4,param_5);
  }
  else if (param_3 == 1) {
    uVar1 = dispatch_message_by_type_1051b110((uint32_t)param_1,(ushort *)(uint32_t)param_2);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d dispatch_on_short_code @ 0x1051b0a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Reads a short code from param_2 and dispatches to one of four callees based on its
 *   value.
 * summary:
 *   The function loads the first short from param_2 and compares it against 0x110, 0x131,
 *   and 0x112. For each match, it calls a specific callee
 *   (process_type2_event_and_store_result, dispatch_param3_handler, or
 *   query_mode_state_if_type_three) passing param_1+0x18 and the value at param_1+8. If no
 *   match is found, it calls dispatch_on_two_byte_code with param_1 and the value at
 *   param_1+0x10. It always returns 1. The callees are not named, so the specific subsystem
 *   is unknown.
 * @end */

uint32_t dispatch_on_short_code(int param_1,short *param_2)

{
  short sVar1;
  
  sVar1 = *param_2;
  if (sVar1 == 0x110) {
    process_type2_event_and_store_result(param_1 + 0x18,*(uint32_t *)(param_1 + 8),(int)param_2);
  }
  else if (sVar1 == 0x131) {
    dispatch_param3_handler(param_1 + 0x18,*(uint32_t *)(param_1 + 8),(int)param_2);
  }
  else if (sVar1 == 0x112) {
    query_mode_state_if_type_three((uint32_t)(param_1 + 0x18),(int *)(*(uint32_t *)(param_1 + 8)),(uint)param_2);
  }
  else {
    dispatch_on_two_byte_code(param_1,*(uint32_t *)(param_1 + 0x10),(uint16_t *)param_2);
  }
  return 1;
}

/* @k10d dispatch_on_two_byte_code @ 0x1051b1f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Switches on a 16-bit code in param_3 and calls one of eight handlers with param_1+0x18.
 * summary:
 *   Reads the first two bytes of param_3 and branches on values 0x100-0x103, 0x106, 0x111,
 *   0x117, and 0x11c. Each case invokes a distinct callee, passing param_1 offset by 0x18
 *   (and param_2/param_3 for the 0x111 case). The return value of the selected callee is
 *   returned as the function result; no case is taken for unrecognized codes, so param_1 is
 *   returned unchanged.
 * @end */

uint dispatch_on_two_byte_code(uint param_1,int param_2,uint16_t *param_3)

{
  bool bVar1;
  
  switch(*param_3) {
  case 0x100:
    param_1 = dispatch_by_type_field_1051ddee(param_1 + 0x18,(uint *)(uint32_t)param_2,(void *)(uint32_t)param_3);
    break;
  case 0x101:
    param_1 = read_value_by_type_1051de34(param_1 + 0x18,(uint32_t)param_2,(void *)(uint32_t)param_3);
    break;
  case 0x102:
    param_1 = check_uniform_array_values(param_1 + 0x18, (uint32_t)param_2, (uint32_t)param_3);
    break;
  case 0x103:
    param_1 = query_status_code_and_map(param_1 + 0x18, (uint32_t)param_2, (uint32_t)param_3);
    break;
  case 0x106:
    param_1 = check_status_and_set_result(param_1 + 0x18, (uint32_t)param_2, (uint32_t)param_3);
    break;
  case 0x111:
    bVar1 = compute_offset_by_type(param_1 + 0x18,param_2,param_3,0);
    param_1 = (uint)bVar1;
    break;
  case 0x117:
    param_1 = accumulate_array_values_by_type(param_1 + 0x18,(uint32_t)param_2,(void *)(uint32_t)param_3);
    break;
  case 0x11c:
    param_1 = check_status_and_set_flag(param_1 + 0x18, (uint32_t)param_2, (uint32_t)param_3);
  default:
  }
  return param_1;
}

/* @k10d dispatch_param2_to_cls_constructor @ 0x105173a0
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Maps a small set of param_2 codes to (uVar3,uVar4) pairs and forwards them to the
 *   cls_105b6a30 constructor.
 * summary:
 *   Switches on param_2 (0x201/0x202/0x211/0x212/0x213/0x214) to select two small integer
 *   arguments, then calls construct_object_with_vtable (constructor/destructor body of
 *   cls_105b6a30) with (0, param_2, uVar3, uVar4, 0) and returns the ushort result as uint.
 *   param_1 is unused. No camera-subsystem semantics are visible in the code itself.
 * @end */

uint dispatch_param2_to_cls_constructor(uint32_t param_1,uint param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint32_t uVar4;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x201:
  case 0x202:
    uVar3 = 4;
    goto LAB_105173c2;
  default:
    goto LAB_105173fe;
  case 0x211:
    uVar3 = 5;
    uVar4 = 3;
    break;
  case 0x212:
    uVar3 = 3;
    uVar4 = 2;
    break;
  case 0x213:
    uVar3 = 3;
LAB_105173c2:
    uVar4 = 1;
    break;
  case 0x214:
    uVar3 = 4;
    uVar4 = 0;
  }
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,uVar3,uVar4,0);
  uVar1 = (uint)uVar2;
LAB_105173fe:
  return uVar1;
}

/* @k10d dispatch_param_by_range @ 0x1051707a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_param_by_range(cls_105d6484 *param_1,uint param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((int)param_2 < 0x100) {
    uVar1 = construct_specialized_object((uint)param_1,param_2);
  }
  else if ((int)param_2 < 0x200) {
    uVar1 = dispatch_event_to_class_ctor((uint)param_1,param_2);
  }
  else if ((int)param_2 < 0x300) {
    uVar1 = dispatch_param2_to_cls_constructor((uint)param_1,param_2);
  }
  else if (((int)param_2 < 0x8000) || (0x8fff < (int)param_2)) {
    if (((int)param_2 < 0x9000) || (0x9fff < (int)param_2)) {
      if ((0xbfff < (int)param_2) && ((int)param_2 < 0xd000)) {
        uVar1 = query_status_if_magic_id((uint)param_1,param_2);
      }
    }
    else {
      uVar1 = return_zero_stub_1051746e();
    }
  }
  else {
    uVar1 = dispatch_class_constructor_by_id_10517404((uint)param_1,param_2);
  }
  return uVar1;
}

/* @k10d dispatch_param_update_by_type @ 0x1051a5e2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Routes parameter updates to 16-bit or 32-bit setter functions based on a type field in
 *   param_2.
 * summary:
 *   Checks the short value at offset 2 of param_2. If it is 3, calls
 *   write_word_to_dynamic_array twice with 16-bit values read from offsets 0x10 and 0x14 of
 *   the pointer at param_1+0x5c. If it is 4, calls write_to_dynamic_array twice with 32-bit
 *   values from the same locations. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */

void dispatch_param_update_by_type(int param_1,int param_2)

{
  if (*(short *)(param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)*(uint32_t *)(*(int *)(param_1 + 0x5c) + 0x10));
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,(short)*(uint32_t *)(*(int *)(param_1 + 0x5c) + 0x14));
  }
  else if (*(short *)(param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(param_1 + 0x5c) + 0x10));
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,*(uint32_t *)(*(int *)(param_1 + 0x5c) + 0x14));
  }
  return;
}

/* @k10d dispatch_three_param_via_vtable @ 0x1051639e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Selects one of three helper functions based on param_3 and invokes a virtual method on
 *   an object at param_2+0x8d4 with the helper's return value.
 * summary:
 *   The function branches on param_3 (1, 2, or 3) to call arw_read_field_at_offset_0x78,
 *   arw_read_field_at_offset_248, or arw_read_field_at_offset_0x178 respectively, passing param_1.
 *   It then performs a virtual call on the object pointer stored at param_2+0x8d4, using
 *   vtable offsets 0x24, 0x4c, or 0x54 depending on the branch. The return value is true if
 *   the helper function returned non-zero.
 * @end */

bool dispatch_three_param_via_vtable(int param_1,void *param_2,int param_3)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = 0;
  if (param_3 == 1) {
    iVar1 = arw_read_field_at_offset_0x78(param_1);
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[4].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[4].adj + (int)param_2,iVar1);
    bVar2 = iVar1 == 0;
  }
  else if (param_3 == 2) {
    iVar1 = arw_read_field_at_offset_248(param_1);
    (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[9].fn)
              ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[9].adj + (int)param_2,iVar1);
    bVar2 = iVar1 == 0;
  }
  else {
    if (param_3 == 3) {
      iVar1 = arw_read_field_at_offset_0x178(param_1);
      (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[10].fn)
                ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[10].adj + (int)param_2,iVar1);
    }
    bVar2 = iVar1 == 0;
  }
  return !bVar2;
}

/* @k10d dispatch_two_value_update @ 0x1051a570
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes two values from a sub-structure into param_2 via a 16-bit or 32-bit setter based
 *   on a type tag.
 * summary:
 *   Reads a 16-bit tag at param_2+2. If the tag is 3, it calls write_word_to_dynamic_array
 *   twice with 16-bit values loaded from offsets 8 and 0xc of the structure pointed to by
 *   *(param_1+0x5c). If the tag is 4, it calls write_to_dynamic_array twice with 32-bit
 *   values from the same offsets. The function acts as a type-dispatching wrapper for
 *   updating two fields in param_2.
 * @end */

void dispatch_two_value_update(int param_1,int param_2)

{
  if (*(short *)(param_2 + 2) == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)*(uint32_t *)(*(int *)(param_1 + 0x5c) + 8));
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,(short)*(uint32_t *)(*(int *)(param_1 + 0x5c) + 0xc));
  }
  else if (*(short *)(param_2 + 2) == 4) {
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(param_1 + 0x5c) + 8));
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,*(uint32_t *)(*(int *)(param_1 + 0x5c) + 0xc));
  }
  return;
}

/* @k10d dispatch_virtual_call_on_param1_1051ad02 @ 0x1051ad02
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Performs a chain of virtual method calls on objects referenced by param_1 and stores a
 *   result in param_2.
 * summary:
 *   The function first calls find_entry_by_ushort_key with param_3 and constant 0x8769,
 *   then read_array_element_by_index, and find_entry_by_ushort_key again with constant
 *   0x927c. It then executes a virtual call (slot 2) on an object pointer found at
 *   param_1+0x44 or param_1+0x54, passing a value from the first call and param_1+0x14. If
 *   successful, it stores the result in param_2+0xc and performs two more virtual calls on
 *   objects at param_1+0x4c and param_1+0x50, with the second call conditional on a flag at
 *   *(param_1+4)+0x1b0. The return value is the result of the last virtual call executed.
 * @end */

uint32_t dispatch_virtual_call_on_param1_1051ad02(int param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(param_3),0x8769));
  uVar3 = 0;
  if (iVar1 != 0) {
    uVar2 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(iVar1),0);
    iVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(uVar2),0x927c));
    if (iVar1 != 0) {
      iVar5 = 0x48;
      if (*(int *)(param_1 + 0x54) != -1) {
        iVar5 = 0x44;
      }
      iVar4 = **(int **)(iVar5 + param_1);
      iVar1 = (((vtbl_entry*)(iVar4))[2].fn)
                        ((int)((vtbl_entry*)(iVar4))[2].adj + (int)*(int **)(iVar5 + param_1),
                         *(uint32_t *)(iVar1 + 8),param_1 + 0x14);
      if (iVar1 != 0) {
        *(int *)(param_2 + 0xc) = iVar1;
        iVar5 = **(int **)(param_1 + 0x4c);
        uVar3 = (((vtbl_entry*)(iVar5))[2].fn)
                          ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar5))[2].adj,iVar1,
                           *(uint32_t *)(param_1 + 4));
        if (*(int *)(*(int *)(param_1 + 4) + 0x1b0) != 0) {
          iVar5 = **(int **)(param_1 + 0x50);
          uVar3 = (((vtbl_entry*)(iVar5))[2].fn)
                            ((int)*(int **)(param_1 + 0x50) + (int)((vtbl_entry*)(iVar5))[2].adj,iVar1,
                             *(uint32_t *)(param_1 + 4));
        }
      }
    }
  }
  return uVar3;
}

/* @k10d dispatch_virtual_event_handler @ 0x1051adba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Performs a chain of virtual method calls on objects stored in a struct, passing a
 *   result from the first call to subsequent ones.
 * summary:
 *   The function first calls find_entry_by_ushort_key with param_3 and a constant. If
 *   successful, it retrieves an object pointer from param_1 (offset 0x48 or 0x44) and
 *   invokes its virtual slot 2. If that returns non-zero, it stores the result in param_2
 *   and invokes virtual slot 2 on two other objects found in param_1 (offsets 0x4c and
 *   0x50), passing the previous result as an argument. The final return value is the result
 *   of the last virtual call.
 * @end */

uint32_t dispatch_virtual_event_handler(int param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(param_3),0xc634));
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar4 = 0x48;
    if (*(int *)(param_1 + 0x54) != -1) {
      iVar4 = 0x44;
    }
    iVar3 = **(int **)(iVar4 + param_1);
    iVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                      ((int)((vtbl_entry*)(iVar3))[2].adj + (int)*(int **)(iVar4 + param_1),
                       *(uint32_t *)(iVar1 + 8),param_1 + 0x14);
    if (iVar1 != 0) {
      *(int *)(param_2 + 0xc) = iVar1;
      iVar4 = **(int **)(param_1 + 0x4c);
      uVar2 = (((vtbl_entry*)(iVar4))[2].fn)
                        ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar4))[2].adj,iVar1,
                         *(uint32_t *)(param_1 + 4));
      if (*(int *)(*(int *)(param_1 + 4) + 0x1b0) != 0) {
        iVar4 = **(int **)(param_1 + 0x50);
        uVar2 = (((vtbl_entry*)(iVar4))[2].fn)
                          ((int)*(int **)(param_1 + 0x50) + (int)((vtbl_entry*)(iVar4))[2].adj,iVar1,
                           *(uint32_t *)(param_1 + 4));
      }
    }
  }
  return uVar2;
}

/* @k10d dispatch_virtual_method_on_object_1051aa68 @ 0x1051aa68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void dispatch_virtual_method_on_object_1051aa68(cls_105d6684 *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  tiff_header_reader_free_tree((TiffHeaderReader *)(uintptr_t)(&param_1->field_0x3c),*(uint32_t *)(param_2 + 8));
  iVar2 = 0x48;
  if (param_1->field_0x54 != 0xffffffffu) {
    iVar2 = 0x44;
  }
  piVar1 = *(int **)((int)&param_1->field_0x0 + iVar2);
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[3].fn)
            ((int)((vtbl_entry*)(iVar2))[3].adj + (int)piVar1,*(uint32_t *)(param_2 + 0xc));
  if (param_2 != 0) {
    (((vtbl_entry*)(*(int *)(param_2 + 4)))[1].fn)(*(short *)(*(int *)(param_2 + 4) + 8) + param_2,3);
  }
  return;
}

/* @k10d dispatch_virtual_method_on_object_1051ae58 @ 0x1051ae58
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object pointer and conditionally calls helper functions
 *   based on the result.
 * summary:
 *   The function extracts an object pointer from param_1 and calls a virtual method at
 *   offset 0x24. If the call returns non-zero, it invokes several helper functions
 *   (zero_struct_and_set_flag, store_two_words_at_offset, store_three_words_at_offset_0x14)
 *   and checks the result of tiff_byte_order_util_decode to determine the return value. It also
 *   calls a virtual method at offset 0x34 before and after the main logic.
 * @end */

uint32_t dispatch_virtual_method_on_object_1051ae58(int param_1)

{
  uint8_t uVar1;
  uint32_t uVar2;
  cls_105d677c *pcVar3;
  uint32_t uVar4;
  int iVar5;
  uint8_t auStack_a [2];
  
  uVar2 = 0;
  uVar4 = *(uint32_t *)**(uint32_t **)(param_1 + 4);
  iVar5 = **(int **)(param_1 + 8);
  (((vtbl_entry*)(iVar5))[6].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar5))[6].adj,uVar4,0,0)
  ;
  iVar5 = **(int **)(param_1 + 8);
  iVar5 = (((vtbl_entry*)(iVar5))[4].fn)
                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar5))[4].adj,uVar4,auStack_a,2);
  if (iVar5 != 0) {
    iVar5 = **(int **)(param_1 + 8);
    (((vtbl_entry*)(iVar5))[6].fn)
              ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar5))[6].adj,uVar4,0,0);
    pcVar3 = (cls_105d677c *)(param_1 + 0x14);
    zero_struct_and_set_flag((uint32_t)(pcVar3));
    store_two_words_at_offset((uint32_t)(pcVar3),*(uint32_t *)(*(int *)(param_1 + 4) + 0xc),
                 *(uint32_t *)(*(int *)(param_1 + 4) + 0x10));
    store_three_words_at_offset_0x14((uint32_t)(pcVar3),*(uint32_t *)(param_1 + 8),uVar4,0);
    uVar2 = (uint32_t)(uintptr_t)tiff_byte_order_util_get_instance();
    iVar5 = tiff_byte_order_util_decode((TiffByteOrderUtil *)(uintptr_t)(uVar2),auStack_a);
    if (iVar5 == 1) {
      uVar1 = 1;
    }
    else {
      if (iVar5 != 2) {
        return 0;
      }
      uVar1 = 0;
    }
    set_byte_at_offset_0x20_1051b64a(pcVar3,uVar1);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d dispatch_virtual_slot5_with_branch @ 0x10517028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 5 of the object and branches to one of two helper functions based
 *   on the return value.
 * summary:
 *   The function performs a virtual call to slot 5 (offset 0x2c) of the object passed in
 *   param_1. It stores param_5 in a local stack variable. If the virtual call returns 0, it
 *   calls construct_object_with_vtable; otherwise, it calls construct_cls_105b6d0c. Both
 *   callees are identified as constructor/destructor bodies for related classes, suggesting
 *   this function manages object lifecycle or state transitions based on the virtual
 *   method's result.
 * @end */

void dispatch_virtual_slot5_with_branch(cls_105d6484 *param_1,uint32_t param_2,uint32_t param_3,int param_4,
                 uint32_t param_5)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t auStack_18[1];
  
  puVar2 = (uint32_t *)auStack_18;
  iVar1 = (((vtbl_entry*)(param_1->field_0x0))[5].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2,param_3,param_4);
  if (iVar1 == 0) {
    *puVar2 = param_5;
    exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,(short)param_3,param_4,*puVar2);
  }
  else {
    *puVar2 = param_5;
    exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),param_2,param_3,param_4,*puVar2);
  }
  return;
}

/* @k10d dispatch_virtual_slot_3_or_call_helper @ 0x105175e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 3 of an object if param_2 is below 0xc000, otherwise calls
 *   dispatch_event_to_object_10517672.
 * summary:
 *   The function branches on param_2. If param_2 < 0xc000, it dereferences the pointer at
 *   param_1+4 to get an object, then invokes virtual slot 3 (offset 0x24) on that object
 *   with a this-adjustment. If param_2 >= 0xc000, it calls
 *   dispatch_event_to_object_10517672. This is virtual method slot 4 of class cls_105d6524.
 * @end */

void dispatch_virtual_slot_3_or_call_helper(cls_105d6524 *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 < 0xc000) {
    iVar1 = *(int *)param_1->field_0x4;
    (((vtbl_entry*)(iVar1))[4].fn)
              ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[4].adj),param_2);
  }
  else {
    dispatch_event_to_object_10517672((uint32_t)param_1, (uint32_t)param_2);
  }
  return;
}

/* @k10d dispatch_virtual_slot_9_10519f72 @ 0x10519f72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_virtual_slot_9_10519f72(cls_105d6608 *param_1,uint32_t param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_3 == 0) {
    if (param_4 == 0) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[9].adj,
                         param_2,param_1->field_0x58,1);
    }
    else if (param_4 == 1) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[9].adj,
                         param_2,param_1->field_0x5c,0);
    }
    else if (param_4 == 2) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[9].adj,
                         param_2,param_1->field_0x60,1);
    }
  }
  return uVar1;
}

/* @k10d dispatch_virtual_slot_three_10517564 @ 0x10517564
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 5 and 6 of the object and branches to one of three helper
 *   constructors based on their return values.
 * summary:
 *   The function performs two virtual calls on param_1: slot 5 (offset 0x2c) and, if that
 *   returns 0, slot 6 (offset 0x34). Depending on the results, it calls one of three
 *   functions (construct_object_with_vtable, construct_cls_105fa778_object, or
 *   construct_cls_105b6d0c) with param_2 through param_5. The callees are identified as
 *   constructor/destructor bodies for different classes, suggesting this function
 *   initializes or finalizes an object based on state checks.
 * @end */

void dispatch_virtual_slot_three_10517564(cls_105d6524 *param_1,uint32_t param_2,uint32_t param_3,int param_4,
                 uint32_t param_5)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t auStack_1c[1];
  
  puVar2 = (uint32_t *)auStack_1c;
  iVar1 = (((vtbl_entry*)(param_1->field_0x0))[5].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2,param_3,param_4);
  if (iVar1 == 0) {
    iVar1 = (((vtbl_entry*)(param_1->field_0x0))[6].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj,param_2
                      );
    if (iVar1 == 0) {
      *puVar2 = param_5;
      exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,(short)param_3,param_4,*puVar2);
    }
    else {
      *puVar2 = param_5;
      construct_cls_105fa778_object(0,param_2,param_3,param_4);
    }
  }
  else {
    *puVar2 = param_5;
    exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),param_2,param_3,param_4,*puVar2);
  }
  return;
}

/* @k10d empty_stub_10517f30 @ 0x10517f30
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after return_1_stub_10517f2c 0x10517f2c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10517f30(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1051a962 @ 0x1051a962
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d6684_delete 0x1051a8fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051a962(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1051b900 @ 0x1051b900
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d67dc_delete 0x1051b8ca)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051b900(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1051b902 @ 0x1051b902
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d67dc_delete 0x1051b8ca)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void empty_stub_1051b902(void)

{
  return;
}

/* @k10d empty_stub_1051b982 @ 0x1051b982
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d67fc_delete 0x1051b94a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051b982(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1051b984 @ 0x1051b984
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d67fc_delete 0x1051b94a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051b984(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1051ba8e @ 0x1051ba8e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after set_flag_on_event_0x10f0001 0x1051ba6c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051ba8e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1051ba90 @ 0x1051ba90
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 274_ae_param_manager (address-natural: after set_flag_on_event_0x10f0001 0x1051ba6c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1051ba90(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d enable_two_channels_1051a7dc @ 0x1051a7dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Enables two channels (indices 0 and 1) of a device identified by param_2 via a helper
 *   call.
 * summary:
 *   Calls write_to_dynamic_array twice with the same device ID (param_2), channel indices 0
 *   and 1, and an enable flag of 1. The first argument param_1 is unused. The specific
 *   device and channel semantics are unknown because the callee is not named.
 * @end */

void enable_two_channels_1051a7dc(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,1);
  return;
}

/* @k10d enable_two_channels_1051a840 @ 0x1051a840
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Enables two channels (indices 0 and 1) of a device by calling a channel-enable routine.
 * summary:
 *   The function calls write_to_dynamic_array twice with the same first argument (param_2)
 *   and a constant third argument of 1, varying the second argument from 0 to 1. This
 *   pattern suggests enabling or activating two distinct channels, ports, or bits
 *   identified by the index. The specific device or subsystem (e.g., GPIO, SPI, display) is
 *   not identifiable from the pseudocode or the unknown callee name.
 * @end */

void enable_two_channels_1051a840(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,1);
  return;
}

/* @k10d enable_two_channels_1051a868 @ 0x1051a868
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Enables two channels (indices 0 and 1) of a device identified by param_2 by calling a
 *   channel-enable routine.
 * summary:
 *   The function calls write_to_dynamic_array twice with the same device identifier
 *   (param_2), channel indices 0 and 1, and a constant value of 1 (likely an enable flag).
 *   The first argument param_1 is unused. Without knowledge of write_to_dynamic_array's
 *   specific role, the exact subsystem (e.g., display, sensor, or companion chip) cannot be
 *   determined.
 * @end */

void enable_two_channels_1051a868(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,1);
  return;
}

/* @k10d fill_array_with_source_value @ 0x105169a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 32-bit value from a struct field into an array of entries until a helper
 *   returns zero.
 * summary:
 *   Reads a count from offset 0x7c of the object in param_1. If the count is positive, it
 *   iterates, writing the value at offset 0x78 into each 12-byte entry starting at offset
 *   4. After each write it calls allocate_or_reallocate_heap_block; if that returns 0, it
 *   calls call_helper_on_five_slots and returns 0. Otherwise it continues until the count
 *   is reached and returns the last helper result.
 * @end */

int fill_array_with_source_value(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 1;
  if (0 < *(int *)(param_1 + 0x7c)) {
    iVar1 = 0;
    do {
      *(uint32_t *)(param_1 + iVar1 + 4) = *(uint32_t *)(param_1 + 0x78);
      iVar3 = allocate_or_reallocate_heap_block((int *)(param_1 + iVar1));
      if (iVar3 == 0) {
        call_helper_on_five_slots(param_1);
        return 0;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 0xc;
    } while (iVar2 < *(int *)(param_1 + 0x7c));
  }
  return iVar3;
}

/* @k10d forward_object_field_to_helper @ 0x1051a334
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Passes a field from the first object and a field from the second object to a helper
 *   function.
 * summary:
 *   The function extracts a pointer from offset 0x70 of the object pointed to by param_1
 *   and a 32-bit value from offset 4 of the object pointed to by param_2. It then calls
 *   copy_bytes_to_struct_field with param_2, the extracted pointer, and the extracted
 *   value. The specific roles of the objects and the helper are unknown.
 * @end */

void forward_object_field_to_helper(int param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),*(void **)(param_1 + 0x70),*(uint32_t *)(param_2 + 4));
  return;
}

/* @k10d free_heap_if_flag_set_10516a8c @ 0x10516a8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10516a8c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_heap_if_flag_set_10516f7c @ 0x10516f7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10516f7c(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_heap_if_flag_set_10516fda @ 0x10516fda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10516fda(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_heap_if_flag_set_10517e1e @ 0x10517e1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10517e1e(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d get_field_at_offset_four_10516bec @ 0x10516bec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t get_field_at_offset_four_10516bec(int param_1)

{
  return *(uint32_t *)(param_1 + 4);
}

/* @k10d get_or_create_singleton_1051b824 @ 0x1051b824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_1051b824(void)

{
  if (iRam8005a158 == 0) {
    iRam8005a158 = 1;
    cls_105d67dc_new((cls_105d67dc *)0x8005a154/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80013394/*SDRAM*/);
  }
  return 0x8005a154/*SDRAM*/;
}

/* @k10d get_or_create_singleton_object_10516ff2 @ 0x10516ff2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_create_singleton_object_10516ff2(void)
{
  /* Lazy-init singleton: on first call, construct the object and link it
   * into the global list; subsequent calls just return the stored address. */
  if (_DAT_8005a144/*SDRAM*/ == 0) {
    _DAT_8005a144/*SDRAM*/ = 1;
    cls_105d6484_new((cls_105d6484 *)0x8005a134/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001336c/*SDRAM*/);
  }
  return 0x8005a134/*SDRAM*/;
}

/* @k10d get_or_init_singleton_object_10517512 @ 0x10517512
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_singleton_object_10517512(void)
{
  // Lazy-init: on first call, set the ready flag, construct the object,
  // and register its list node; always return the object address.
  if (_DAT_8005a150/*SDRAM*/ == 0) {
    _DAT_8005a150/*SDRAM*/ = 1;
    cls_105d6524_new((cls_105d6524 *)0x8005a148/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80013380/*SDRAM*/);
  }
  return 0x8005a148/*SDRAM*/;
}

/* @k10d get_or_init_sram_block_10516f94 @ 0x10516f94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_init_sram_block_10516f94(void)

{
  if (iRam8005a130 == 0) {
    iRam8005a130 = 1;
    alloc_one_byte_if_null_10516fc6(0x8005a12c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80013358/*SDRAM*/);
  }
  return 0x8005a12c/*SDRAM*/;
}

/* @k10d increment_callee_result_10519fe6 @ 0x10519fe6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a pointer field at offset 0x70 and returns the result plus one.
 * summary:
 *   Reads a pointer from param_1 + 0x70 and passes it to count_string_bytes. The return
 *   value of that call is incremented by one and returned. No other side effects or globals
 *   are touched.
 * @end */

int increment_callee_result_10519fe6(int param_1)

{
  int iVar1;
  
  iVar1 = count_string_bytes(*(char **)(param_1 + 0x70));
  return iVar1 + 1;
}

/* @k10d init_object_and_check_fields @ 0x1051831a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Initializes object fields via helper calls and conditionally invokes a virtual method
 *   if four field checks pass.
 * summary:
 *   Calls compute_four_buffer_offsets and exif_tag_filler_base_set_source to
 *   initialize or set fields at offsets 0x50, 0x6d, and 0x79. Checks the return value of
 *   write_two_byte_status_to_object and then performs four sequential boolean checks using
 *   dispatch_event_to_subscribers on fields at offsets 3, 0x11, 0x1f, and 0x2d. If all
 *   checks succeed, it calls the virtual method slot 2 (check_flag_then_delegate) on the
 *   object with parameters from offsets 0x3b and 0x79.
 * @end */

/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

void init_object_and_check_fields(cls_105d65d0 *param_1,int *param_2,void *param_3)

{
  int iVar1;
  bool bVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  
  compute_four_buffer_offsets(param_1,param_3);
  puVar4 = &param_1->field_0x140;
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(puVar4),param_3);
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x1b4))[0]),param_3);
  puVar3 = &((uint32_t *)&(param_1->field_0x1b4))[12];
  exif_tag_filler_base_set_source((ExifTagFillerBase *)(uintptr_t)(puVar3),param_3);
  iVar1 = exif_builder_base_write_tiff_header((ExifBuilderBase *)(uintptr_t)param_1,param_2);
  if ((((iVar1 != 0) && (bVar2 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)((int)&param_1->field_0xc),param_2,(int)puVar4), bVar2))
      && (bVar2 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)((int)&param_1->field_0x44),param_2,(int)puVar4), bVar2)) &&
     ((bVar2 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)((int)&param_1->field_0x7c),param_2,(int)puVar4), bVar2 &&
      (bVar2 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)((int)&param_1->field_0xb4),param_2,(int)&param_1->field_0x1b4), bVar2))))
  {
    exif_makernote_wrapper_write((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)&param_1->field_0xec),param_2,puVar3);
  }
  return;
}

/* @k10d init_object_with_callback_1051aa12 @ 0x1051aa12
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting fields and conditionally creating a sub-object via a
 *   helper.
 * summary:
 *   The function writes 0xfffffffe to offset 0x54 and param_2 to offset 4 of the object
 *   pointed to by param_1. It calls an unknown function at 0x1049a528; if the result is
 *   non-zero, it allocates a new object via cls_105b9724_new and passes it to
 *   initialize_object_from_source_1051ac4e. If initialize_object_from_source_1051ac4e
 *   returns 0 and the new object is non-null, it invokes a virtual method (slot 1) on the
 *   sub-object with argument 3. Returns the sub-object pointer or 0.
 * @end */

int init_object_with_callback_1051aa12(cls_105d6684 *param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  
  param_1->field_0x54 = 0xfffffffe;
  param_1->field_0x4 = param_2;
  iVar2 = 0;
  iVar1 = exif_image_reader_base_is_ready((ExifImageReaderBase *)(uintptr_t)((int)(param_1)));
  if (iVar1 != 0) {
    iVar2 = cls_105b9724_new((cls_105b9724 *)0x0);
    iVar1 = initialize_object_from_source_1051ac4e((int)param_1,iVar2);
    if (iVar1 == 0) {
      if (iVar2 != 0) {
        (((vtbl_entry*)(*(int *)(iVar2 + 4)))[1].fn)(*(short *)(*(int *)(iVar2 + 4) + 8) + iVar2,3);
      }
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* @k10d init_object_with_pointer_and_virtual_call @ 0x10517f32
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t init_object_with_pointer_and_virtual_call(cls_105d6574 *param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  param_1->field_0x4 = (uint32_t)(param_2);
  param_1->field_0xc = (uint32_t)((uint32_t *)*param_2);
  param_1->field_0x10 = *(uint32_t *)(*param_2 + 0x10);
  iVar1 = invoke_virtual_method_on_object_10517f8c((uint32_t)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x1c))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[8].adj);
  }
  return uVar2;
}

/* @k10d init_object_with_three_offsets_1051afd6 @ 0x1051afd6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Populates fields 2-5 of a struct using a base pointer and three calls to
 *   exif_image_rec_get_subimage.
 * summary:
 *   Checks if the first field of the input struct is non-null. If so, it sets field 2 to
 *   the base pointer plus 0xf4, then calls exif_image_rec_get_subimage with the base
 *   pointer and indices 2, 0, and 3, storing the results in fields 3, 4, and 5
 *   respectively. Returns true if the initial pointer was non-null. The specific role of
 *   exif_image_rec_get_subimage is unknown, so the operation is described mechanically as
 *   initializing struct fields based on a base pointer.
 * @end */

bool init_object_with_three_offsets_1051afd6(cls_105d66dc *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1->field_0x0;
  if (iVar1 != 0) {
    param_1->field_0x8 = iVar1 + 0xf4;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)iVar1,2);
    param_1->field_0xc = iVar2;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)param_1->field_0x0,0);
    param_1->field_0x10 = iVar2;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)param_1->field_0x0,3);
    param_1->field_0x14 = iVar2;
  }
  return iVar1 != 0;
}

/* @k10d initialize_object_from_source_1051ac4e @ 0x1051ac4e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Validates a source object and copies selected fields into a destination structure.
 * summary:
 *   Calls dispatch_virtual_method_on_object_1051ae58 to check param_1. If valid, it clears
 *   a field at offset 0x14 in param_2, copies a byte from param_1+0x14 to param_2+0x10,
 *   calls exif_image_rec_reset with a pointer from param_1+4, and then calls
 *   allocate_and_bind_resource. If that succeeds, it calls call_four_initializers_1051aac0
 *   and returns its result.
 * @end */

uint32_t initialize_object_from_source_1051ac4e(int param_1,int param_2)

{
  int iVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  iVar1 = dispatch_virtual_method_on_object_1051ae58(param_1);
  if (iVar1 != 0) {
    *(uint32_t *)(param_2 + 0x14) = 0;
    uVar2 = read_byte_at_offset_0x20_1051b650((cls_105d677c *)(param_1 + 0x14));
    *(uint8_t *)(param_2 + 0x10) = uVar2;
    exif_image_rec_reset((ExifImageRecord *)(uintptr_t)(*(void **)(param_1 + 4)));
    iVar1 = allocate_and_bind_resource(param_1,param_2);
    if (iVar1 != 0) {
      uVar3 = call_four_initializers_1051aac0(param_1);
    }
  }
  return uVar3;
}

/* @k10d initialize_object_subcomponents_10518232 @ 0x10518232
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Initializes multiple sub-objects and fields of a class instance by calling a series of
 *   helper functions.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization on
 *   various parts of it. It calls copy_string_to_heap_field on a sub-object at offset 0x50,
 *   invokes a function at 0x104a1998 with a pointer to offset 0x6d, calls
 *   initialize_object_state_104a387c on a sub-object at offset 0x79 (storing the result),
 *   and then calls six other functions (query_camera_property_table through
 *   compute_cumulative_offsets_10519cb4) passing the main object pointer. It returns the
 *   value obtained from initialize_object_state_104a387c.
 * @end */

/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

uint32_t initialize_object_subcomponents_10518232(cls_105d65d0 *param_1)

{
  uint32_t uVar1;
  
  copy_string_to_heap_field((cls_105d6608 *)&param_1->field_0x140);
  exif_ifd_tag_filler_base_init((uint32_t)(&param_1->field_0x1b4), (uint32_t)(0));
  uVar1 = exif_mn_tag_filler_init((ExifMakerNoteTagFiller *)&((uint32_t *)&(param_1->field_0x1b4))[12]);
  query_camera_property_table((int)param_1);
  populate_event_handler_table((int)param_1);
  populate_struct_with_virtual_queries((int)param_1);
  register_twelve_event_handlers((int)param_1);
  populate_struct_from_virtual_slots((int)param_1);
  compute_cumulative_offsets_10519cb4(param_1);
  return uVar1;
}

/* @k10d initialize_struct_fields_105182a6 @ 0x105182a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Initializes multiple fields of a structure by calling helper functions on specific
 *   offsets.
 * summary:
 *   The function takes a pointer to a structure and calls four instances of
 *   iterate_and_invoke_virtual_method on offsets 0xc, 0x44, 0x7c, and 0xb4. It then calls
 *   call_with_field_at_offset_0x70 on offset 0x140, a function at 0x104a199c on offset
 *   0x1b4, and release_two_handles on offset 0x1e4. The specific roles of these callees are
 *   unknown, but the pattern suggests a standard initialization routine for a complex
 *   object.
 * @end */

/* WARNING: Struct "cls_105d65d0": ignoring overlapping field "field_0x1e4" */

void initialize_struct_fields_105182a6(cls_105d65d0 *param_1)

{
  exif_ifd_table_destroy_entries((ExifIfdTable *)(uintptr_t)((int)(&param_1->field_0xc)));
  exif_ifd_table_destroy_entries((ExifIfdTable *)(uintptr_t)((int)(&param_1->field_0x44)));
  exif_ifd_table_destroy_entries((ExifIfdTable *)(uintptr_t)((int)(&param_1->field_0x7c)));
  exif_ifd_table_destroy_entries((ExifIfdTable *)(uintptr_t)((int)(&param_1->field_0xb4)));
  exif_ifd_table_destroy_entries((ExifIfdTable *)(uintptr_t)(param_1->field_0xf0));
  call_with_field_at_offset_0x70((cls_105d6608 *)&param_1->field_0x140);
  exif_ifd_tag_filler_base_noop((uint32_t)(&param_1->field_0x1b4));
  exif_mn_tag_filler_release_tables((ExifMakerNoteTagFiller *)&((uint32_t *)&(param_1->field_0x1b4))[12]);
  return;
}

/* @k10d invoke_dual_object_slot2 @ 0x1051641c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on two objects stored at offsets 0x68 and 0x6c of the input
 *   structure.
 * summary:
 *   The function retrieves pointers from param_1 + 0x68 and param_1 + 0x6c. For each non-
 *   null pointer, it performs a Cfront-style virtual call to slot 2 (offset 0x14 in the
 *   vtable) with the object (adjusted by the short at vtable offset 0x10) as the first
 *   argument, followed by param_2 and param_3. The return value from the second call (if
 *   the object exists) is returned; otherwise the result of the first call or 0 is
 *   returned. No specific camera subsystem is identifiable from the code alone.
 * @end */

uint32_t invoke_dual_object_slot2(int param_1,uint32_t param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = *(int **)(param_1 + 0x68);
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                      ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
  }
  piVar1 = *(int **)(param_1 + 0x6c);
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                      ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
  }
  return uVar2;
}

/* @k10d invoke_two_callbacks_on_struct @ 0x10516ba6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer at 0x1050a788 twice with offsets from a struct if the struct
 *   is valid.
 * summary:
 *   Checks if the first byte of param_1 is non-zero and the integer at offset 4 is non-
 *   zero. If valid, it calls the function at 0x1050a788 with param_1+0x30 and
 *   param_1+4+0x6e8, then again with param_1+0x4c and param_1+4+0x704. The function at
 *   0x1050a788 is not identified in the database.
 * @end */

void invoke_two_callbacks_on_struct(char *param_1)

{
  if ((*param_1 != '\0') && (*(int *)(param_1 + 4) != 0)) {
    FUN_1050a788((uint32_t *)(param_1 + 0x30), (uint32_t *)(*(int *)(param_1 + 4) + 0x6e8));
    FUN_1050a788((uint32_t *)(param_1 + 0x4c), (uint32_t *)(*(int *)(param_1 + 4) + 0x704));
  }
  return;
}

/* @k10d invoke_virtual_method_on_object_10517f8c @ 0x10517f8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

bool invoke_virtual_method_on_object_10517f8c(int param_1)

{
  int iVar1;
  
  exif_packer_base_zero_out_buf((ExifPackerBase *)(uintptr_t)((uint32_t)param_1));
  iVar1 = *(int *)(*(int *)(param_1 + 0x20) + 8);
  iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                    (*(int *)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar1))[5].adj,param_1 + 0x24,
                     *(uint32_t *)(param_1 + 4));
  if (iVar1 != 0) {
    copy_two_buffers_and_pack_metadata_10517fcc(param_1);
  }
  return iVar1 != 0;
}

/* @k10d invoke_virtual_slot_5_if_flag_set @ 0x1051ba48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_5_if_flag_set(cls_105d6afc *param_1)

{
  if (param_1->field_0x4 != 0) {
    (((vtbl_entry*)(param_1->field_0x20))[6].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x20))[6].adj);
  }
  return;
}

/* @k10d invoke_virtual_slot_5_on_member @ 0x1051760a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_5_on_member(cls_105d6524 *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[5].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[5].adj), param_2);
  return;
}

/* @k10d invoke_virtual_slot_if_param2_not_330_1051764c @ 0x1051764c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_if_param2_not_330_1051764c(cls_105d6524 *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != 0x14a) {
    iVar1 = *(int *)param_1->field_0x4;
    (((vtbl_entry*)(iVar1))[9].fn)
              ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[9].adj),param_2);
  }
  return;
}

/* @k10d invoke_virtual_slot_seven_10517632 @ 0x10517632
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_seven_10517632(cls_105d6524 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[7].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[7].adj));
  return;
}

/* @k10d iterate_and_call_with_deref_values_1051a67c @ 0x1051a67c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a count derived from a field in param_2, calling a helper with values
 *   dereferenced from a pointer chain in param_1.
 * summary:
 *   The function checks if the lower 31 bits of the integer at param_2+4 are non-zero. If
 *   so, it iterates, incrementing a counter uVar1 and an offset iVar2 by 4 each time. In
 *   each iteration, it calls write_to_dynamic_array with param_2, the current counter, and
 *   a value loaded from a complex pointer chain starting at param_1+0x6c. The loop
 *   continues while the counter is less than the value at param_2+4 shifted left by 1.
 * @end */

void iterate_and_call_with_deref_values_1051a67c(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if ((*(uint *)(param_2 + 4) & 0x7fffffff) != 0) {
    iVar2 = 0;
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar1,*(uint32_t *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x68) + iVar2))
      ;
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 4;
    } while (uVar1 < (uint)(*(int *)(param_2 + 4) << 1));
  }
  return;
}

/* @k10d iterate_and_call_with_deref_values_1051a6ba @ 0x1051a6ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Loops over a count derived from param_2, calling a helper with values dereferenced from
 *   a pointer chain in param_1.
 * summary:
 *   Checks if the value at param_2+4 (masked) is non-zero. If so, iterates while uVar1 is
 *   less than (param_2+4 << 1). In each iteration, it calls write_to_dynamic_array with
 *   param_2, the current index uVar1, and a value loaded from a complex pointer chain
 *   starting at param_1+0x6c. The loop increments the index and the offset iVar2 by 4 each
 *   time.
 * @end */

void iterate_and_call_with_deref_values_1051a6ba(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  if ((*(uint *)(param_2 + 4) & 0x7fffffff) != 0) {
    iVar2 = 0;
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar1,*(uint32_t *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x6c) + iVar2))
      ;
      uVar1 = uVar1 + 1;
      iVar2 = iVar2 + 4;
    } while (uVar1 < (uint)(*(int *)(param_2 + 4) << 1));
  }
  return;
}

/* @k10d iterate_and_release_entry_list @ 0x10516584
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a 16-entry array of 16-bit IDs, calling a handler for each non-zero
 *   entry, then releases the associated resource.
 * summary:
 *   Checks if the pointer at offset 0x2bc (700) is non-null. If so, loops through 16 16-bit
 *   values starting at offset 0x2c8, calling arw_release_buffer_slot_by_index with the object,
 *   the pointer at 0x2bc, and the current ID for each non-zero ID. After the loop, calls
 *   arw_forward_param_to_callee_10515fbc with the pointer at 0x2bc and
 *   zero_initialize_struct_fields with the address of the field at offset 0x2b8. The
 *   specific subsystem is not identifiable from the provided callees.
 * @end */

void iterate_and_release_entry_list(int param_1)

{
  uint uVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 700) != 0) {
    iVar2 = 0;
    do {
      uVar1 = (uint)*(ushort *)(param_1 + 0x2c8 + iVar2);
      if (uVar1 == 0) break;
      arw_release_buffer_slot_by_index(param_1,*(int *)(param_1 + 700),uVar1);
      iVar2 = iVar2 + 2;
    } while (iVar2 < 0x20);
    arw_forward_param_to_callee_10515fbc(param_1,*(void **)(param_1 + 700));
    zero_initialize_struct_fields((char *)(param_1 + 0x2b8));
  }
  return;
}

/* @k10d iterate_over_double_length_array @ 0x1051a6f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper repeatedly for twice the count stored at offset 4 of the second
 *   argument.
 * summary:
 *   Reads an unsigned count from *(param_2 + 4) and, if non-zero, loops from 0 to 2*count-1
 *   calling write_to_dynamic_array(param_2, index, 1) each iteration. The first argument
 *   param_1 is unused in the visible pseudocode. The callee write_to_dynamic_array is not
 *   named, so the specific subsystem role is not determinable from this code alone.
 * @end */

void iterate_over_double_length_array(uint32_t param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((*(uint *)(param_2 + 4) & 0x7fffffff) != 0) {
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar1,1);
      uVar1 = uVar1 + 1;
    } while (uVar1 < (uint)(*(int *)(param_2 + 4) << 1));
  }
  return;
}

/* @k10d iterate_over_structured_entries @ 0x1051a540
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls write_to_dynamic_array once per entry in a count field at param_2+4.
 * summary:
 *   Reads a 31-bit count from offset 4 of the structure pointed to by param_2. If non-zero,
 *   loops from 0 to (count << 1), invoking write_to_dynamic_array(param_2, index, 1) each
 *   iteration. The loop bound being twice the stored count suggests the structure holds
 *   count pairs or 8-byte records. No other side effects are visible.
 * @end */

void iterate_over_structured_entries(uint32_t param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((*(uint *)(param_2 + 4) & 0x7fffffff) != 0) {
    do {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar1,1);
      uVar1 = uVar1 + 1;
    } while (uVar1 < (uint)(*(int *)(param_2 + 4) << 1));
  }
  return;
}

/* @k10d iterate_struct_array_for_nonzero @ 0x10516a26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of 12-byte structs and returns the first element's first field
 *   if the callee returns non-zero.
 * summary:
 *   The function reads a count from offset 0x7c of the input structure. It loops through an
 *   array of 12-byte elements starting at the base of the structure, calling
 *   set_flag_and_return_was_zero on each element. If set_flag_and_return_was_zero returns a
 *   non-zero value, the function returns the first 4 bytes of the current element. If the
 *   loop completes without a match, it returns 0.
 * @end */

uint32_t iterate_struct_array_for_nonzero(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x7c)) {
    iVar3 = 0;
    do {
      iVar1 = set_flag_and_return_was_zero(param_1 + iVar3);
      if (iVar1 != 0) {
        return *(uint32_t *)(iVar2 * 0xc + param_1);
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 0xc;
    } while (iVar2 < *(int *)(param_1 + 0x7c));
  }
  return 0;
}

/* @k10d map_mode_to_flag_and_send @ 0x1051a2cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void map_mode_to_flag_and_send(uint32_t param_1,int param_2,int param_3)

{
  uint16_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_3 + 0x1c);
  uVar1 = 1;
  if ((iVar2 == 0) || (iVar2 == 2)) {
    uVar1 = 1;
  }
  else if (iVar2 == 1) {
    uVar1 = 7;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d populate_event_handler_table @ 0x105188ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Fills a 16-entry table at param_1+0x64 with results of virtual calls using a fixed list
 *   of event IDs.
 * summary:
 *   The function initializes a local array and copies it to param_1+0x64. It then iterates
 *   through a hardcoded list of approximately 25 event IDs (e.g., 0xfe, 0x100, 0xc617). For
 *   each ID, it invokes a virtual method (slot 4) on an object obtained from
 *   get_or_init_singleton_object_10517512 and passes the result to
 *   forward_two_params_to_helper_104a874a, which likely stores it in the table at
 *   param_1+0x44. Two specific IDs (0x102 and 0x828e) use a different virtual slot (slot 3)
 *   with additional arguments. This appears to be a setup routine for an event dispatch or
 *   handler registration system.
 * @end */

void populate_event_handler_table(int param_1)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  uint32_t *puVar8;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[1];
    uint8_t pad_0_[16];
    int aiStack_14[3];
  } frame_;
  int iVar7;
  
  puVar8 = (uint32_t *)frame_.auStack_28;
  piVar2 = (int *)get_or_init_singleton_object_10517512();
  frame_.aiStack_14[1] = 0;
  frame_.aiStack_14[2] = 1;
  iVar4 = param_1 + 0x44;
  iVar7 = 8;
  do {
    iVar6 = iVar7 + -4;
    *(uint32_t *)(iVar6 + param_1 + 100) = *(uint32_t *)((int)frame_.aiStack_14 + iVar7);
    iVar7 = iVar6;
  } while (iVar6 != 0);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xfe);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x100);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x101);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  frame_.aiStack_14[0] = 0x18;
  sVar1 = *(short *)(*piVar2 + 0x18);
  pcVar5 = *(code **)(*piVar2 + 0x1c);
  *puVar8 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x102,3,1,*puVar8);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x103);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x106);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x111);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x115);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x116);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x117);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x128);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x828d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  sVar1 = *(short *)(*piVar2 + frame_.aiStack_14[0]);
  pcVar5 = (code *)((vtbl_entry *)(*piVar2 + frame_.aiStack_14[0]))->fn;
  *puVar8 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x828e,1,4,*puVar8);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc617);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc619);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc61a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc61d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc61e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc61f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc620);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc62d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc632);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  return;
}

/* @k10d populate_struct_from_object @ 0x1051a038
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t populate_struct_from_object(cls_105d6608 *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)((void *)param_1->field_0x0),0);
  param_1->field_0x58 = uVar1;
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)((void *)param_1->field_0x0),3);
  param_1->field_0x5c = uVar1;
  uVar1 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)((void *)param_1->field_0x0),2);
  param_1->field_0x60 = uVar1;
  iVar2 = *(int *)((int)param_1->field_0x0 + 4);
  param_1->field_0x64 = iVar2;
  param_1->field_0x68 = *(uint32_t *)(iVar2 + 0x4c4);
  return 1;
}

/* @k10d populate_struct_from_virtual_slots @ 0x1051919e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values to param_1+0x11c and fills param_1+0xfc with results from ~80
 *   virtual calls.
 * summary:
 *   The function first copies 8 words from the stack to the memory region at param_1 +
 *   0x11c. It then retrieves an object pointer via get_or_create_singleton_object_104a93d0
 *   and performs a series of virtual calls (slot 4, offset 0x24) with various integer
 *   arguments. The return values of these calls are passed to
 *   forward_two_params_to_helper_104a874a along with the address param_1 + 0xfc. Finally,
 *   it stores the address param_1 + 0xfc into param_1 + 0xf0. The specific camera subsystem
 *   is not identifiable from the mechanical operations.
 * @end */

void populate_struct_from_virtual_slots(int param_1)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x4, 0x0 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)exif_mn_tag_factory_get_instance();
  iVar4 = param_1 + 0xfc;
  iVar3 = 8;
  do {
    iVar5 = iVar3 + -4;
    *(uint32_t *)(iVar5 + param_1 + 0x11c) = *(uint32_t *)((uint8_t *)pair_ + (iVar3 - 4));
    iVar3 = iVar5;
  } while (iVar5 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,1);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,2);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,3);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,4);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,5);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,6);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,7);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,8);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xc);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xd);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xe);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x12);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x13);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x14);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x16);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x17);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x18);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x19);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x22);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x23);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x24);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x25);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x26);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x27);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x28);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x2d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x33);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x34);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x35);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x37);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x38);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x39);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x47);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x48);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x49);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x4d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x4f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x50);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x53);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x54);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x55);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x56);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x57);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x58);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x59);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  iVar3 = param_1 + 0xfc;
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x62);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x200);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x201);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x205);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x206);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x207);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x208);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x209);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x210);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x211);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x212);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x213);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x214);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x215);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x216);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x221);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x222);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x223);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x224);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3ff);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x404);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x405);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  *(int *)(param_1 + 0xf0) = iVar3;
  return;
}

/* @k10d populate_struct_with_virtual_queries @ 0x10518c3e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values into a struct and fills it with results from 19 virtual method
 *   calls.
 * summary:
 *   The function first copies 8 words from the stack into the memory region at
 *   param_1+0x9c. It then retrieves a pointer via get_or_init_singleton_object_10517512 and
 *   invokes virtual slot 3 (offset 0x24) of that object with a series of integer arguments
 *   (0xfe, 0x100-0x103, 0x106, 0x111, 0x115-0x117, 0x11a-0x11c, 0x128, 0x13e-0x13f,
 *   0x211-0x213). Each return value is passed to forward_two_params_to_helper_104a874a
 *   along with the address param_1+0x7c. One call uses a different virtual slot (offset
 *   0x1c) with arguments 0x102, 3, 3.
 * @end */

void populate_struct_with_virtual_queries(int param_1)

{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t auStack_24[4];
    uint8_t _pad_4[32];
  } _frm;
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  code *pcVar5;
  uint32_t *puVar8;
  
  puVar8 = (uint32_t *)_frm.auStack_24;
  piVar2 = (int *)get_or_init_singleton_object_10517512();
  iVar4 = param_1 + 0x7c;
  /* Stock 0x10518c52..0x10518c72: stores 0 and 2 into @(r14,-8) and @(r14,-4),
   * then copies those 8 bytes into param_1 + 0x9c..0xa0. Ghidra dropped the two
   * initial stores and copied uninitialized stack bytes. */
  *(uint32_t *)(param_1 + 0x9c) = 0;
  *(uint32_t *)(param_1 + 0xa0) = 2;
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xfe);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x100);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x101);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  sVar1 = *(short *)(*piVar2 + 0x18);
  pcVar5 = *(code **)(*piVar2 + 0x1c);
  *puVar8 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x102,3,3,*puVar8);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x103);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x106);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x111);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x115);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x116);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x117);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x128);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x13e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x13f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x211);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x212);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x213);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  return;
}

/* @k10d process_event_queue_and_check_status @ 0x10516896
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

bool process_event_queue_and_check_status(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  
  *(uint8_t *)(*(int *)(param_1 + 0x44) + 0x31c) = 1;
  if (0 < param_2) {
    iVar5 = 0;
    do {
      pvVar4 = *(void **)(param_1 + 0x1f8 + iVar5);
      if (pvVar4 == 0) break;
      iVar3 = *(int *)((int)pvVar4 + 0x20);
      iVar2 = *(int *)((int)pvVar4 + 0x24);
      sVar1 = *(short *)(iVar3 + iVar2 * 2);
      while (sVar1 != 0x14) {
        if (*(short *)(iVar3 + iVar2 * 2) == 1) {
          arw_release_buffer_slot_by_index(param_1,(int)pvVar4,(uint)*(ushort *)(iVar3 + 0xa0 + iVar2 * 2));
        }
        iVar2 = *(int *)((int)pvVar4 + 0x24) + 1;
        *(int *)((int)pvVar4 + 0x24) = iVar2;
        iVar3 = *(int *)((int)pvVar4 + 0x20);
        sVar1 = *(short *)(iVar3 + iVar2 * 2);
      }
      arw_forward_param_to_callee_10515fbc(param_1,pvVar4);
      iVar5 = iVar5 + 4;
    } while (iVar5 < param_2 * 4);
  }
  iVar5 = capture_ring_pool_count_in_flight((CaptureRingPool *)(uintptr_t)(*(uint32_t *)(param_1 + 0x58)));
  if (iVar5 == 0) {
    *(uint8_t *)(param_1 + 0x29f) = 1;
    invoke_dual_object_slot2(param_1,0xf00001,0);
    pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(pvVar4,0x17,0);
  }
  return iVar5 == 0;
}

/* @k10d query_camera_property_table @ 0x105183e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Queries a sequence of property IDs from a virtual object and stores results in a
 *   struct.
 * summary:
 *   The function retrieves a virtual object pointer via
 *   get_or_init_singleton_object_10517512 and initializes a portion of the parameter
 *   struct. It then iterates through a hardcoded list of property IDs (e.g., 0xfe, 0x100,
 *   0x101, 0x102, etc.), calling virtual slot 4 (offset 0x24) or slot 3 (offset 0x1c) to
 *   fetch values. Most results are passed to forward_two_params_to_helper_104a874a, while
 *   specific values (0x14a, 0x8769, 0xc634) are stored directly into the parameter struct
 *   at offsets 0x134, 0x138, and 0x13c. The caller is a virtual method of class
 *   cls_105d65d0.
 * @end */

void query_camera_property_table(int param_1)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  code *pcVar5;
  vtbl_entry *psVar6;
  int iVar7;
  uint32_t *puVar9;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_34[1];
    uint8_t pad_0_[28];
    int aiStack_14[3];
  } frame_;
  int iVar8;
  
  puVar9 = (uint32_t *)frame_.auStack_34;
  piVar2 = (int *)get_or_init_singleton_object_10517512();
  iVar4 = param_1 + 0xc;
  frame_.aiStack_14[1] = 0;
  frame_.aiStack_14[2] = 0;
  iVar8 = 8;
  do {
    iVar7 = iVar8 + -4;
    *(uint32_t *)(iVar7 + param_1 + 0x2c) = *(uint32_t *)((int)frame_.aiStack_14 + iVar8);
    iVar8 = iVar7;
  } while (iVar7 != 0);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xfe);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x100);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x101);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  frame_.aiStack_14[0] = 0x18;
  sVar1 = *(short *)(*piVar2 + 0x18);
  pcVar5 = *(code **)(*piVar2 + 0x1c);
  *puVar9 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x102,3,3,*puVar9);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x103);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x106);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x10f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x110);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x111);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x112);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x115);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x116);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x117);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x128);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x131);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x132);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x14a);
  *(uint32_t *)(param_1 + 0x134) = uVar3;
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x8769);
  *(uint32_t *)(param_1 + 0x138) = uVar3;
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc612);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc613);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  psVar6 = (vtbl_entry *)(*piVar2 + frame_.aiStack_14[0]);
  sVar1 = psVar6->adj;
  uVar3 = increment_callee_result_10519fe6(param_1 + 0x140);
  pcVar5 = (code *)psVar6->fn;
  *puVar9 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0xc614,2,uVar3,*puVar9);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc621);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc622);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc627);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc628);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc62a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc62b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc62c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc62e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  sVar1 = *(short *)(*piVar2 + frame_.aiStack_14[0]);
  pcVar5 = (code *)((vtbl_entry *)(*piVar2 + frame_.aiStack_14[0]))->fn;
  *puVar9 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0xc634,1,0x13000,*puVar9);
  *(uint32_t *)(param_1 + 0x13c) = uVar3;
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc65a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xc65b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  return;
}

/* @k10d query_status_if_magic_id @ 0x10517472
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint query_status_if_magic_id(uint32_t param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  
  uVar1 = 0;
  if (param_2 == 0xc4a5) {
    uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),0xc4a5,7,0,0);
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}

/* @k10d read_byte_at_offset_0x20_1051b650 @ 0x1051b650
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_offset_0x20_1051b650(cls_105d677c *param_1)

{
  return param_1->field_0x20;
}

/* @k10d read_first_byte_10516be8 @ 0x10516be8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint8_t read_first_byte_10516be8(const void *param_1)

{
  return *(const uint8_t *)param_1;
}

/* @k10d register_twelve_event_handlers @ 0x10518ee4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values into a struct and registers 12 event handlers via virtual calls.
 * summary:
 *   The function first copies 8 words from the stack into the memory region starting at
 *   param_1 + 0xd4. It then retrieves a global object pointer via
 *   get_or_init_sram_object_104a7cf2 and performs 12 virtual calls (slot 3) on that object
 *   with specific hex identifiers (0x829a through 0xa40c). The return value of each virtual
 *   call is passed to forward_two_params_to_helper_104a874a along with the address param_1
 *   + 0xb4, suggesting a pattern of registering callbacks or handlers for specific event
 *   IDs.
 * @end */

void register_twelve_event_handlers(int param_1)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x1, 0x0 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)exif_ifd_tag_factory_get_instance();
  iVar3 = param_1 + 0xb4;
  iVar5 = 8;
  do {
    iVar4 = iVar5 + -4;
    *(uint32_t *)(iVar4 + param_1 + 0xd4) = *(uint32_t *)((uint8_t *)pair_ + (iVar5 - 4));
    iVar5 = iVar4;
  } while (iVar4 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x829a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x829d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x8822);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x8827);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9003);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9004);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9204);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9207);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9209);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x920a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa217);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa401);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa402);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa403);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa405);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa406);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa408);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa409);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa40a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa40c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  return;
}

/* @k10d release_heap_block_1051b878 @ 0x1051b878
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void release_heap_block_1051b878(uint32_t param_1,void *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_2);
  return;
}

/* @k10d release_heap_block_and_null @ 0x10516adc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void release_heap_block_and_null(int *param_1)

{
  void *pvVar1;
  
  if (*param_1 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,(void *)*param_1);
  }
  *param_1 = 0;
  *(uint8_t *)(param_1 + 2) = 0;
  return;
}

/* @k10d release_object_if_allocated_1051655c @ 0x1051655c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void release_object_if_allocated_1051655c(int param_1)

{
  if (*(void **)(param_1 + 700) != 0) {
    capture_ring_pool_mark_done((CaptureRingPool *)(uintptr_t)(*(int *)(param_1 + 0x58)), *(void **)(param_1 + 700));
    set_two_flags_and_call_helper((char *)(param_1 + 0x2b8));
  }
  return;
}

/* @k10d remove_entry_from_array_105169e8 @ 0x105169e8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Searches a fixed-size array for a matching value and calls a removal routine on the
 *   first match.
 * summary:
 *   Reads a count from offset 0x7c of the structure pointed to by param_1 and iterates over
 *   0xc-byte entries starting at the base. When an entry's first field equals param_2, it
 *   calls clear_byte_at_offset_eight with a pointer to that entry and returns. No other
 *   side effects are visible in this function.
 * @end */

void remove_entry_from_array_105169e8(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (0 < *(int *)(param_1 + 0x7c)) {
    iVar2 = 0;
    do {
      if (*(int *)(param_1 + iVar2) == param_2) {
        clear_byte_at_offset_eight(iVar1 * 0xc + param_1);
        return;
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 0xc;
    } while (iVar1 < *(int *)(param_1 + 0x7c));
  }
  return;
}

/* @k10d reset_sram_flag_at_0x8005a15c @ 0x1051ba30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes zero to the SDRAM location 0x8005a15c via a helper and returns 1.
 * summary:
 *   The function makes a single call to wait_flg_obj with the SDRAM address 0x8005a15c and
 *   a value of 0, then returns 1. The specific role of the memory location or the helper
 *   function is not determinable from the provided pseudocode and callees.
 * @end */

uint32_t reset_sram_flag_at_0x8005a15c(void)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((void *)0x8005a15c/*SDRAM*/), 0);
  return 1;
}

/* @k10d return_0_stub_1051710c @ 0x1051710c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_105170ec 0x105170ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051710c(void)

{
  return 0;
}

/* @k10d return_0_stub_1051766e @ 0x1051766e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 274_ae_param_manager (address-natural: after invoke_virtual_slot_if_param2_not_330_1051764c 0x1051764c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051766e(void)

{
  return 0;
}

/* @k10d return_1_stub_10517f2c @ 0x10517f2c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 274_ae_param_manager (address-natural: after copy_two_words_and_init_field 0x10517efa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10517f2c(void)

{
  return 1;
}

/* @k10d return_1_stub_105182a2 @ 0x105182a2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 274_ae_param_manager (address-natural: after initialize_object_subcomponents_10518232 0x10518232)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_105182a2(void)

{
  return 1;
}

/* @k10d return_1_stub_1051a95e @ 0x1051a95e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 274_ae_param_manager (address-natural: after cls_105d6684_delete 0x1051a8fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1051a95e(void)

{
  return 1;
}

/* @k10d return_3_stub_10517f88 @ 0x10517f88
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 274_ae_param_manager (address-natural: after FUN_10517f70 0x10517f70)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_3_stub_10517f88(void)

{
  return 3;
}

/* @k10d return_max_of_two_1051b2a4 @ 0x1051b2a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Returns the larger of two unsigned integer arguments.
 * summary:
 *   Compares param_1 and param_2. If param_1 is less than or equal to param_2, it sets
 *   param_1 to param_2. Returns the resulting maximum value in r4. No memory access or side
 *   effects are visible.
 * @end */

uint return_max_of_two_1051b2a4(uint param_1,uint param_2)

{
  if (param_1 <= param_2) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d return_one_stub_10517024 @ 0x10517024
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t return_one_stub_10517024(void)

{
  return 1;
}

/* @k10d return_zero_stub_1051746e @ 0x1051746e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_1051746e(void)

{
  return 0;
}

/* @k10d set_byte_at_offset_0x20_1051b64a @ 0x1051b64a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void set_byte_at_offset_0x20_1051b64a(cls_105d677c *param_1,uint8_t param_2)

{
  param_1->field_0x20 = param_2;
  return;
}

/* @k10d set_flag_and_return_was_zero @ 0x10516b0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

bool set_flag_and_return_was_zero(int param_1)

{
  char cVar1;
  
  cVar1 = *(char *)(param_1 + 8);
  *(uint8_t *)(param_1 + 8) = 1;
  return cVar1 == '\0';
}

/* @k10d set_flag_on_event_0x10f0001 @ 0x1051ba6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t set_flag_on_event_0x10f0001(uint32_t param_1,int param_2)

{
  if (param_2 == 0x10f0001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)0x8005a15c/*SDRAM*/), 0x1);
  }
  return 0;
}

/* @k10d set_pointer_by_type_id_10517166 @ 0x10517166
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

uint32_t set_pointer_by_type_id_10517166(cls_105d6484 *param_1,int param_2,void *param_3)

{
  int iVar1;
  
  if (param_2 == 0x14a) {
    iVar1 = 4;
  }
  else if (param_2 == 0x8769) {
    iVar1 = 8;
  }
  else {
    if (param_2 != 0x8825) {
      return 0;
    }
    iVar1 = 0xc;
  }
  *(void **)((int)&param_1->field_0x0 + iVar1) = param_3;
  return 1;
}

/* @k10d set_two_flags_and_call_helper @ 0x10516b28
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets two bytes at offsets 8 and 9 of a struct to 1 if the first byte and a dword at
 *   offset 4 are non-zero, then calls a helper.
 * summary:
 *   The function checks that the first byte of the input pointer is non-zero and that the
 *   32-bit value at offset 4 is non-zero. If both conditions are met, it writes 0x01 to
 *   bytes at offsets 8 and 9 of the structure and calls invoke_two_callbacks_on_struct. The
 *   specific subsystem or meaning of these flags is not determinable from the pseudocode
 *   alone.
 * @end */

void set_two_flags_and_call_helper(char *param_1)

{
  if ((*param_1 != '\0') && (*(int *)(param_1 + 4) != 0)) {
    param_1[8] = '\x01';
    param_1[9] = '\x01';
    invoke_two_callbacks_on_struct((char *)(uint32_t)param_1);
  }
  return;
}

/* @k10d store_helper_result_at_offset_four @ 0x1051754a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_create_singleton_object_10516ff2 and stores its return value at offset 4
 *   of the object, returning 1.
 * summary:
 *   This is virtual slot 2 of cls_105d6524. It invokes the single callee
 *   get_or_create_singleton_object_10516ff2 with no arguments, writes the 32-bit result
 *   into the second word (offset +4) of the object pointed to by param_1, and returns the
 *   constant 1. The object size is 0x8 bytes, so this fills the upper half of the object.
 *   No camera-specific behavior is evident from the code or the unnamed callee.
 * @end */

uint32_t store_helper_result_at_offset_four(cls_105d6524 *param_1)

{
  void *puVar1;
  
  puVar1 = (void *)get_or_create_singleton_object_10516ff2();
  param_1->field_0x4 = (uint32_t)puVar1;
  return 1;
}

/* @k10d store_three_words_at_offset_0x14 @ 0x1051b6a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void store_three_words_at_offset_0x14(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  *(uint32_t *)(param_1 + 0x18) = param_3;
  *(uint32_t *)(param_1 + 0x1c) = param_4;
  return;
}

/* @k10d store_two_words_at_offset @ 0x1051b69a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void store_two_words_at_offset(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  *(uint32_t *)(param_1 + 8) = param_3;
  return;
}

/* @k10d update_object_link_and_flags @ 0x1051646e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Updates a pointer at offset 700 and clears a flag at 0x354 based on a comparison of
 *   param_2 with a value from a sub-object.
 * summary:
 *   The function reads a value from param_1+0x2b8 via get_field_at_offset_four_10516bec and
 *   compares it to param_2. If they match and param_2 is non-zero, it clears the byte at
 *   param_1+0x354. In both branches, if the int at param_1+700 is non-zero, it either loops
 *   through ushort entries at param_1+0x2c8 calling arw_release_buffer_slot_by_index or calls
 *   iterate_and_release_entry_list, followed by zero_initialize_struct_fields. In the
 *   mismatch branch, it may also assign param_2 to param_1+700 if specific conditions on
 *   param_2 and param_1+0x355 are met.
 * @end */

void update_object_link_and_flags(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  void *pvVar3;
  
  pvVar3 = (void *)(param_1 + 0x2b8);
  iVar1 = get_field_at_offset_four_10516bec((int)pvVar3);
  if ((iVar1 == param_2) && (param_2 != 0)) {
    if ((*(char *)(param_1 + 0x354) != '\0') &&
       (*(uint8_t *)(param_1 + 0x354) = 0, *(int *)(param_1 + 700) != 0)) {
      if (*(char *)(param_1 + 0x2c0) == '\0') {
        iVar1 = 0;
        do {
          uVar2 = (uint)*(ushort *)(param_1 + 0x2c8 + iVar1);
          if (uVar2 == 0) break;
          arw_release_buffer_slot_by_index(param_1,*(int *)(param_1 + 700),uVar2);
          iVar1 = iVar1 + 2;
        } while (iVar1 < 0x20);
        zero_initialize_struct_fields((char *)(param_1 + 0x2b8));
      }
      else {
        iterate_and_release_entry_list(param_1);
      }
    }
  }
  else {
    if (*(int *)(param_1 + 700) != 0) {
      if (*(char *)(param_1 + 0x2c0) == '\0') {
        iVar1 = 0;
        do {
          uVar2 = (uint)*(ushort *)(param_1 + 0x2c8 + iVar1);
          if (uVar2 == 0) break;
          arw_release_buffer_slot_by_index(param_1,*(int *)(param_1 + 700),uVar2);
          iVar1 = iVar1 + 2;
        } while (iVar1 < 0x20);
        zero_initialize_struct_fields(pvVar3);
      }
      else {
        iterate_and_release_entry_list(param_1);
      }
    }
    if (((param_2 != 0) && (*(short *)(*(int *)(param_2 + 0x20) + 0x140) != 3)) &&
       (*(char *)(param_1 + 0x355) == '\0')) {
      zero_initialize_struct_fields(pvVar3);
      *(int *)(param_1 + 700) = param_2;
    }
  }
  return;
}

/* @k10d write_four_bytes_to_fixed_address @ 0x1051a300
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes 4 bytes from a source pointer to a fixed destination address via a helper.
 * summary:
 *   The function calls copy_bytes_to_struct_field with param_2 as the source, the constant
 *   address 0x105d6480 as the destination, and 4 as the length. It then returns
 *   immediately. The specific role of the destination address and the nature of the data
 *   are not determinable from the provided pseudocode and unknown callee.
 * @end */

void write_four_bytes_to_fixed_address(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105d6480/*ROM*/,4);
  return;
}

/* @k10d write_four_bytes_to_rodata @ 0x1051a31a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void write_four_bytes_to_rodata(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105d6480/*ROM*/,4);
  return;
}

/* @k10d write_four_values_by_mode @ 0x1051a3c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void write_four_values_by_mode(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  
  sVar1 = *(short *)(param_2 + 2);
  if (sVar1 == 3) {
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint16_t *)(*(int *)(param_1 + 100) + 0x4dc));
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,*(uint16_t *)(*(int *)(param_1 + 100) + 0x4de));
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),2,*(uint16_t *)(*(int *)(param_1 + 100) + 0x4e0));
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),3,*(uint16_t *)(*(int *)(param_1 + 100) + 0x4e2));
  }
  else {
    if (sVar1 == 4) {
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4dc));
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4de));
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),2,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4e0));
      uVar3 = (uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4e2);
      iVar2 = 3;
    }
    else {
      if (sVar1 != 5) {
        return;
      }
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4dc));
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,1);
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),2,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4de));
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),3,1);
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),4,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4e0));
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),5,1);
      exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),6,(uint)*(ushort *)(*(int *)(param_1 + 100) + 0x4e2));
      iVar2 = 7;
      uVar3 = 1;
    }
    exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),iVar2,uVar3);
  }
  return;
}

/* @k10d write_six_values_to_target @ 0x1051a726
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes six values to a target via a helper, alternating between 0x100 and fields from a
 *   pointer in param_1.
 * summary:
 *   Calls write_to_dynamic_array six times with param_2 as the first argument and indices
 *   0-5 as the second. Odd indices (1,3,5) pass 16-bit values read from offsets 8, 0xc, and
 *   0xe of the pointer stored at param_1+0x68. Even indices (0,2,4) pass the constant
 *   0x100. The role of write_to_dynamic_array and the data structure are unknown.
 * @end */

void write_six_values_to_target(int param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,0x100);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,(uint)*(ushort *)(*(int *)(param_1 + 0x68) + 8));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),2,0x100);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),3,(uint)*(ushort *)(*(int *)(param_1 + 0x68) + 0xc));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),4,0x100);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),5,(uint)*(ushort *)(*(int *)(param_1 + 0x68) + 0xe));
  return;
}

/* @k10d write_two_values_to_object @ 0x1051a7a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes two 32-bit values from a nested structure into a target object via a helper
 *   function.
 * summary:
 *   The function extracts two 32-bit integers from a structure pointed to by *(param_1 +
 *   0x6c) + 0x70. It calls write_to_dynamic_array twice, passing param_2 as the first
 *   argument, an index (0 or 1) as the second, and the extracted values as the third. The
 *   specific role of param_1, param_2, and the helper function is unknown.
 * @end */

void write_two_values_to_object(int param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,**(uint32_t **)(*(int *)(param_1 + 0x6c) + 0x70));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,*(uint32_t *)(*(int *)(*(int *)(param_1 + 0x6c) + 0x70) + 4));
  return;
}

/* @k10d zero_initialize_struct_fields @ 0x10516b6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes a fixed set of fields in a struct starting at offset 4 through offset 0x1f.
 * summary:
 *   The function takes a pointer to a struct and clears specific members: a 4-byte field at
 *   +4, two 1-byte fields at +8 and +9, a 4-byte field at +0xc, and then loops three times
 *   to clear four 2-byte fields each at offsets 0x10-0x16, 0x18-0x1e, and 0x20-0x26
 *   (relative to the base). It is called from a verified constructor and two other
 *   functions, suggesting it is a helper for initializing or resetting a data structure. No
 *   camera-specific subsystem is identifiable from the code alone.
 * @end */

void zero_initialize_struct_fields(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  *(uint32_t *)((int)param_1 + 4) = 0;
  *(uint8_t *)((int)param_1 + 8) = 0;
  *(uint8_t *)((int)param_1 + 9) = 0;
  *(uint32_t *)((int)param_1 + 0xc) = 0;
  iVar2 = 3;
  do {
    *(uint16_t *)((int)param_1 + iVar1 + 0x10) = 0;
    *(uint16_t *)((int)param_1 + iVar1 + 0x12) = 0;
    *(uint16_t *)((int)param_1 + iVar1 + 0x14) = 0;
    *(uint16_t *)((int)param_1 + iVar1 + 0x16) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d zero_struct_and_set_flag @ 0x1051b668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */

void zero_struct_and_set_flag(int param_1)

{
  *(uint32_t *)(param_1 + 4) = 0;
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0x18) = 0;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint8_t *)(param_1 + 0x20) = 1;
  *(uint8_t *)(param_1 + 0x21) = 0;
  *(uint32_t *)(param_1 + 0x24) = 0;
  return;
}
