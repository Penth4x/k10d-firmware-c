#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a2820_new @ 0x10457460
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a2820; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2820 (vtable 0x105a2820, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a2820; returns param_1
 * @end */

cls_1059e2e0 * cls_105a2820_new(cls_105a2820 *param_1)

{
  if ((param_1 != (cls_105a2820 *)0x0) ||
     (param_1 = (cls_105a2820 *)heap_alloc((void *)0x14), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a2820/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a2850/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = 0;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a2820_delete @ 0x104574a6
 * name: verified (structural evidence: stores vtable 0x105a2820 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2820 (vtable 0x105a2820): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2820 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a2820_delete(cls_105a2820 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2820 *)0x0) {
    param_1->field_0x4 = 0x105a2820/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a2850/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105a2820_virtual_slot_2 @ 0x104574e8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 as the implementation of virtual method slot 2 for class
 *   cls_105a2820.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is identified as virtual
 *   method slot 2 of class cls_105a2820, which is a 0x14-byte object deriving from
 *   cls_1059e2e0. No other code or side effects are present.
 * @end */

uint32_t cls_105a2820_virtual_slot_2(void)

{
  return 1;
}

/* @k10d return_true_stub_104574ec @ 0x104574ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 (true) with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is identified as virtual
 *   method slot 3 of class cls_105a2820, which is a small (0x14 byte) object in the
 *   rtos_wrappers_and_heap module. No callees are present, and no memory accesses or state
 *   modifications occur.
 * @end */

uint32_t return_true_stub_104574ec(void)

{
  return 1;
}

/* @k10d empty_stub_104574f0 @ 0x104574f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after return_true_stub_104574ec 0x104574ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104574f0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_104574f2 @ 0x104574f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object.
 * summary:
 *   Takes an object pointer in param_1, loads the member pointer at offset 8, and
 *   dispatches to virtual slot 2 of class cls_1059e408 via irq_source_slot_dispatch. No other
 *   side effects are visible in this wrapper.
 * @end */

void call_virtual_slot_two_on_member_104574f2(cls_105a2820 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d set_flag_bit_in_object_field_10457502 @ 0x10457502
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void set_flag_bit_in_object_field_10457502(int param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*(int *)(param_1 + 0x10) + 0x1000) & 0x7f;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1000) = uVar1;
  return;
}

/* @k10d set_bits_in_object_field @ 0x1045754a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void set_bits_in_object_field(int param_1,ushort param_2)

{
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1000) =
       *(ushort *)(*(int *)(param_1 + 0x10) + 0x1000) & 0xc001 | param_2;
  return;
}

/* @k10d set_flag_bit_in_object_field_1045757c @ 0x1045757c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 0 of a 16-bit field at offset 0x1000 in an object pointed to by
 *   param_1+0x10.
 * summary:
 *   The function reads a 16-bit value from memory at (*(param_1+0x10) + 0x1000), masks it
 *   with 0xc07e to preserve specific bits, and conditionally sets bit 0 based on param_2.
 *   It then writes the modified value back. No callees are used, and the specific role of
 *   the object or field is not determinable from the pseudocode alone.
 * @end */

void set_flag_bit_in_object_field_1045757c(int param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*(int *)(param_1 + 0x10) + 0x1000) & 0xc07e;
  if (param_2 != 0) {
    uVar1 = uVar1 | 1;
  }
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1000) = uVar1;
  return;
}

/* @k10d write_packed_nibble_word @ 0x104575c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Packs four 3-bit fields into a 16-bit word and stores it at a fixed offset in a heap-
 *   allocated structure.
 * summary:
 *   The function takes a base pointer (param_1), dereferences the pointer at offset 0x10,
 *   and writes a 16-bit value to offset 0x1004 of that target structure. The value is
 *   constructed by masking four input parameters to 3 bits each and shifting them into
 *   positions 12, 8, 4, and 0. It has no callees and performs a single memory write.
 * @end */

void write_packed_nibble_word(int param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1004) =
       (param_2 & 7) << 0xc | (param_3 & 7) << 8 | (param_4 & 7) << 4 | param_5 & 7;
  return;
}

/* @k10d write_masked_value_to_object_field_1045763a @ 0x1045763a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_object_field_1045763a(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1008) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_struct_offset_1045764e @ 0x1045764e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_struct_offset_1045764e(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1010) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_struct_field_10457662 @ 0x10457662
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_struct_field_10457662(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1018) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_struct_offset_10457676 @ 0x10457676
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_struct_offset_10457676(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1020) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_object_offset_1045769e @ 0x1045769e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_object_offset_1045769e(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x100c) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_object_field_104576b2 @ 0x104576b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_object_field_104576b2(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1014) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_object_field_104576c6 @ 0x104576c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_value_to_object_field_104576c6(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x101c) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_word_to_heap_offset @ 0x104576da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_masked_word_to_heap_offset(int param_1,uint param_2)

{
  *(uint *)(*(int *)(param_1 + 0x10) + 0x1024) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_ushort_pair_to_object @ 0x104576ee
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two masked 16-bit values into a fixed offset within an object pointed to by
 *   param_1.
 * summary:
 *   The function dereferences the pointer at offset 0x10 of param_1 to get a base address,
 *   then writes param_2 masked with 0x7ff0 to offset 0x1030 and param_3 masked with 0xff0
 *   to offset 0x1034 of that base. It performs no kernel calls or heap operations,
 *   consistent with a simple data update routine in the rtos_wrappers_and_heap module. The
 *   specific meaning of the masked values and the target object is not determinable from
 *   the pseudocode alone.
 * @end */

void write_masked_ushort_pair_to_object(int param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1030) = param_2 & 0x7ff0;
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1034) = param_3 & 0xff0;
  return;
}

/* @k10d write_masked_values_to_object @ 0x10457738
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two masked 16-bit values into a sub-object pointed to by a field at offset 0x10
 *   of param_1.
 * summary:
 *   The function dereferences the pointer stored at param_1+0x10 and writes param_2 masked
 *   with 0x1ff0 to offset 0x1032 and param_3 masked with 0xff0 to offset 0x1036 of that
 *   sub-object. It is a simple setter with no kernel calls or complex logic. The specific
 *   meaning of the masked values and the sub-object structure is not determinable from the
 *   pseudocode alone.
 * @end */

void write_masked_values_to_object(int param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1032) = param_2 & 0x1ff0;
  *(ushort *)(*(int *)(param_1 + 0x10) + 0x1036) = param_3 & 0xff0;
  return;
}
