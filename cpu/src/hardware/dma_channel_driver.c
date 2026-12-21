/* Target #108 Phase A: DmaChannelDriver (cls_105a0cd0) verbatim consolidation (32 -> 1).
 * 0x10441a78..0x10442711 (FR30 DMA Channel Driver) consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a0cd0_new @ 0x10441a78
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105a0cd0; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0cd0 (vtable 0x105a0cd0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105a0cd0; returns param_1
 * @end */

/* WARNING: Struct "cls_105a0cd0": ignoring multiple overlapping fields */

void * cls_105a0cd0_new(cls_105a0cd0 *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105a0cd0 *)0x0) ||
     (param_1 = (cls_105a0cd0 *)heap_alloc((void *)0x34), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0cd0/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0d00/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = *param_2;
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[1];
    uVar1 = param_2[2];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = uVar1;
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x1c = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x20 = param_2[4];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x24 = param_2[5];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x28 = param_2[6];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x2c = param_2[7];
    ((cls_1059e2e0 *)param_1)->field27_0x30 = param_2[8];
    irq_source_driver_base_bind_irq((IrqSourceDriverBase *)param_1,param_2[10]);
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[9]);
  }
  return (void *)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a0cd0_delete @ 0x10441b1c
 * name: verified (structural evidence: stores vtable 0x105a0cd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0cd0 (vtable 0x105a0cd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0cd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105a0cd0": ignoring multiple overlapping fields */

void cls_105a0cd0_delete(cls_105a0cd0 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0cd0 *)0x0) {
    param_1->field_0x4 = 0x105a0cd0/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0d00/*ROM*/);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_10441b5e @ 0x10441b5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10441b5e(void)

{
  return 1;
}

/* @k10d return_zero_stub_10441b62 @ 0x10441b62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_zero_stub_10441b62(void)

{
  return 0;
}

/* @k10d empty_stub_10441b66 @ 0x10441b66
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_zero_stub_10441b62 0x10441b62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10441b66(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d osdc_sub_isr_vec56 @ 0x10441b68
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed call_virtual_slot_two_then_helper)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object at param_1+8, then calls a helper on param_1,
 *   returning the virtual call's result.
 * summary:
 *   The function passes param_1+8 to irq_source_slot_dispatch, which is a verified virtual
 *   method slot 2 of class cls_1059e408, and stores its return value. It then calls
 *   clear_flag_in_object_field_10442118 with param_1 as the sole argument. The return value
 *   of the virtual call is returned to the caller. The role of
 *   clear_flag_in_object_field_10442118 is unknown from the provided information.
 * @end */

/* WARNING: Struct "cls_105a0cd0": ignoring multiple overlapping fields */

uint32_t osdc_sub_isr_vec56(cls_105a0cd0 *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = irq_source_slot_dispatch((IrqSourceSlot *)(&param_1->sub_1059e408),param_2);
  clear_flag_in_object_field_10442118((int)(param_1));
  return uVar1;
}

/* @k10d split_copy_by_alignment @ 0x10441b9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10441bbc) overlaps instruction at (ram,0x10441bba)
    */

uint32_t split_copy_by_alignment(uint32_t param_1,uint param_2,uint param_3,uint param_4)

{
  uint32_t stk_frame[14];   /* frame slots Ghidra left untyped (stack0xffffffc8..) */
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint32_t *puVar4;
  uint32_t *puVar5;
  uint32_t *puVar6;
  uint32_t *puVar7;
  uint32_t *puVar8;
  uint32_t *puVar9;
  uint32_t uVar10;
  
  puVar6 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar5 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar4 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar8 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar7 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar9 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  if (((param_2 & 0x1f) == 0) && ((param_3 & 0x1f) == 0)) {
    if (param_4 < 0x20) {
      if (param_4 < 4) {
        if (param_4 < 2) {
          if (param_4 == 0) {
            return 0;
          }
          uVar10 = 0;
        }
        else {
          iVar1 = param_4 - (param_4 & 0xfffffffe);
          if (iVar1 != 0) {
            uVar2 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 & 0xfffffffe,1);
            *puVar6 = 0;
            uVar3 = configure_and_wait_for_device(param_1,param_2,param_3,iVar1,*puVar6);
            if ((uVar2 & uVar3) == 0) {
              return 0;
            }
            return 1;
          }
          uVar10 = 1;
        }
      }
      else {
        iVar1 = param_4 - (param_4 & 0xfffffffc);
        if (iVar1 != 0) {
          uVar2 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 & 0xfffffffc,2);
          *puVar5 = 0;
          uVar3 = configure_and_wait_for_device(param_1,param_2,param_3,iVar1,*puVar5);
          if ((uVar2 & uVar3) == 0) {
            return 0;
          }
          return 1;
        }
        uVar10 = 2;
      }
    }
    else {
      if (param_4 != (param_4 & 0xffffffe0)) {
        uVar2 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 & 0xffffffe0,5);
        *puVar4 = 0;
        uVar3 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 - (param_4 & 0xffffffe0),*puVar4);
        if ((uVar2 & uVar3) == 0) {
          return 0;
        }
        return 1;
      }
      uVar10 = 5;
    }
  }
  else if (((param_2 & 3) == 0) && ((param_3 & 3) == 0)) {
    if (param_4 < 4) {
      if (param_4 < 2) {
        if (param_4 == 0) {
          return 0;
        }
        uVar10 = 0;
      }
      else {
        iVar1 = param_4 - (param_4 & 0xfffffffe);
        if (iVar1 != 0) {
          uVar2 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 & 0xfffffffe,1);
          *puVar8 = 0;
          uVar3 = configure_and_wait_for_device(param_1,param_2,param_3,iVar1,*puVar8);
          if ((uVar2 & uVar3) == 0) {
            return 0;
          }
          return 1;
        }
        uVar10 = 1;
      }
    }
    else {
      iVar1 = param_4 - (param_4 & 0xfffffffc);
      if (iVar1 != 0) {
        uVar2 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 & 0xfffffffc,2);
        *puVar7 = 0;
        uVar3 = configure_and_wait_for_device(param_1,param_2,param_3,iVar1,*puVar7);
        if ((uVar2 & uVar3) == 0) {
          return 0;
        }
        return 1;
      }
      uVar10 = 2;
    }
  }
  else if (((param_2 & 1) == 0) && ((param_3 & 1) == 0)) {
    if (param_4 < 2) {
      if (param_4 == 0) {
        return 0;
      }
      uVar10 = 0;
    }
    else {
      iVar1 = param_4 - (param_4 & 0xfffffffe);
      if (iVar1 != 0) {
        uVar2 = configure_and_wait_for_device(param_1,param_2,param_3,param_4 & 0xfffffffe,1);
        *puVar9 = 0;
        uVar3 = configure_and_wait_for_device(param_1,param_2,param_3,iVar1,*puVar9);
        if ((uVar2 & uVar3) == 0) {
          return 0;
        }
        return 1;
      }
      uVar10 = 1;
    }
  }
  else {
    uVar10 = 0;
  }
  uVar10 = configure_and_wait_for_device(param_1,param_2,param_3,param_4,uVar10);
  return uVar10;
}

/* @k10d init_object_with_alignment_check @ 0x10441df4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t
init_object_with_alignment_check(uint32_t param_1,uint param_2,uint param_3,uint param_4,uint8_t param_5)

{
  uint32_t uVar1;
  
  if (((param_4 == (param_4 & 0xffffffe0)) && ((param_2 & 0x1f) == 0)) && ((param_3 & 0x1f) == 0)) {
    uVar1 = 5;
  }
  else if (((param_4 == (param_4 & 0xfffffffc)) && ((param_2 & 3) == 0)) && ((param_3 & 3) == 0)) {
    uVar1 = 2;
  }
  else if (((param_4 != (param_4 & 0xfffffffe)) || ((param_2 & 1) != 0)) ||
          (uVar1 = 1, (param_3 & 1) != 0)) {
    uVar1 = 0;
  }
  clear_struct_flags_and_fields(param_1);
  set_low_nibble_of_word(param_1,0);
  set_bits_10_11_in_word(param_1,0x400);
  set_bits_4_to_6_in_word(param_1,0);
  set_bits_5_7_of_word_at_offset_0x18(param_1,uVar1);
  set_low_three_bits_of_word(param_1,uVar1);
  set_bits_3_4_in_word_10442052(param_1,8);
  set_bits_3_4_in_word_10442090(param_1,8);
  set_bits_8_9_in_word(param_1,0);
  store_value_at_offset_0x1c_104420c0(param_1,param_2);
  store_value_at_offset_0x20_104420c8(param_1,param_3);
  store_value_at_offset_0x24_104420d0(param_1,0);
  store_value_at_offset_0x28_104420d8(param_1,0);
  store_value_at_offset_0x2c(param_1,param_4);
  store_value_at_offset_0x30_104420e8(param_1,0);
  set_bit_14_in_word_at_offset_0x18(param_1,param_5);
  set_bit15_of_word_at_offset_0x18(param_1);
  return 1;
}

/* @k10d clear_struct_flags_and_fields @ 0x10441ec4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_struct_flags_and_fields(int param_1)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xf080;
  **(volatile ushort **)(param_1 + 0x14) = **(volatile ushort **)(param_1 + 0x14) & 0x80;
  set_bit_12_in_word_at_offset_0x18(param_1,1);
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0x400;
  **(uint32_t **)(param_1 + 0x1c) = 0;
  **(uint32_t **)(param_1 + 0x20) = 0;
  **(uint32_t **)(param_1 + 0x24) = 0;
  **(uint32_t **)(param_1 + 0x28) = 0;
  **(uint32_t **)(param_1 + 0x2c) = 0;
  **(uint32_t **)(param_1 + 0x30) = 0;
  return;
}

/* @k10d set_bits_10_11_in_word @ 0x10441f2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bits_10_11_in_word(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xf3ff | param_2 & 0xc00;
  return;
}

/* @k10d set_bits_8_9_in_word @ 0x10441f46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bits_8_9_in_word(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xfcff | param_2 & 0x300;
  return;
}

/* @k10d set_bits_4_to_6_in_word @ 0x10441f62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bits_4_to_6_in_word(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xff8f | param_2 & 0x70;
  return;
}

/* @k10d set_low_nibble_of_word @ 0x10441f7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_low_nibble_of_word(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xfff0 | param_2 & 0xf;
  return;
}

/* @k10d set_bit15_of_word_at_offset_0x18 @ 0x10441f92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bit15_of_word_at_offset_0x18(int param_1)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0x7fff | 0x8000;
  return;
}

/* @k10d set_bit_14_in_word_at_offset_0x18 @ 0x10441faa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bit_14_in_word_at_offset_0x18(int param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x4000;
  }
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xbfff | uVar1;
  return;
}

/* @k10d set_bit_12_in_word_at_offset_0x18 @ 0x10442028
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bit_12_in_word_at_offset_0x18(int param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x800;
  }
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xf7ff | uVar1;
  return;
}

/* @k10d set_bits_3_4_in_word_10442052 @ 0x10442052
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bits_3_4_in_word_10442052(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xfcff | (param_2 & 0x18) << 5;
  return;
}

/* @k10d set_bits_5_7_of_word_at_offset_0x18 @ 0x10442072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bits_5_7_of_word_at_offset_0x18(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xff1f | (param_2 & 7) << 5;
  return;
}

/* @k10d set_bits_3_4_in_word_10442090 @ 0x10442090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bits_3_4_in_word_10442090(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xffe7 | param_2 & 0x18;
  return;
}

/* @k10d set_low_three_bits_of_word @ 0x104420a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_low_three_bits_of_word(int param_1,ushort param_2)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xfff8 | param_2 & 7;
  return;
}

/* @k10d store_value_at_offset_0x1c_104420c0 @ 0x104420c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x1c_104420c0(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x20_104420c8 @ 0x104420c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x20_104420c8(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x20) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x24_104420d0 @ 0x104420d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x24_104420d0(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x24) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x28_104420d8 @ 0x104420d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x28_104420d8(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x28) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x2c @ 0x104420e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x2c(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x2c) = param_2;
  return;
}

/* @k10d store_value_at_offset_0x30_104420e8 @ 0x104420e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_at_offset_0x30_104420e8(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x30) = param_2;
  return;
}

/* @k10d test_bit15_of_vtable_slot @ 0x104420f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool test_bit15_of_vtable_slot(int param_1)

{
  return (**(volatile ushort **)(param_1 + 0x14) & 0x8000) != 0;
}

/* @k10d clear_flag_in_object_field_10442118 @ 0x10442118
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears all bits except bit 7 of the 16-bit field at offset 0x14 in the object pointed
 *   to by param_1.
 * summary:
 *   The function reads a 16-bit value from offset 0x14 of the structure passed in param_1,
 *   masks it with 0x80, and writes the result back. This operation preserves only bit 7
 *   (value 0x80) and clears bits 0-6 and 8-15 of that field. No other memory locations are
 *   accessed and no functions are called.
 * @end */

void clear_flag_in_object_field_10442118(int param_1)

{
  **(volatile ushort **)(param_1 + 0x14) = **(volatile ushort **)(param_1 + 0x14) & 0x80;
  return;
}

/* @k10d test_bit_8_of_vtable_slot @ 0x1044218e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool test_bit_8_of_vtable_slot(int param_1)

{
  return (**(volatile ushort **)(param_1 + 0x14) & 0x100) != 0;
}

/* @k10d configure_and_wait_for_device @ 0x104421b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Configures a device via a series of register writes and waits for a status flag to
 *   clear.
 * summary:
 *   The function calls a sequence of 18 helper functions, passing param_1 as the first
 *   argument to all of them. Several callees receive specific constants (0, 0x400, 8) or
 *   the other parameters (param_2 through param_5). After the configuration sequence, it
 *   enters a loop calling test_bit15_of_vtable_slot until it returns 0. Finally, it calls
 *   test_bit_8_of_vtable_slot and returns its result. The pattern suggests initializing a
 *   peripheral or subsystem and waiting for it to be ready.
 * @end */

uint32_t
configure_and_wait_for_device(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
            uint32_t param_5)

{
  int iVar1;
  uint32_t uVar2;
  
  /* B-3c FIX (d329): r4 (param slot 0) IS param_1; line 48 calls clear_struct_flags_and_fields(param_1)
   * on the same object. The decompiler dropped the arg to __frv_reg_unset(4) (stub->0). Masked at
   * runtime only because r4 still holds param_1 at this first statement; substitute the real param. */
  clear_struct_flags_and_fields(param_1);
  set_low_nibble_of_word(param_1,0);
  set_bits_10_11_in_word(param_1,0x400);
  set_bits_4_to_6_in_word(param_1,0);
  set_bits_5_7_of_word_at_offset_0x18(param_1,param_5);
  set_low_three_bits_of_word(param_1,param_5);
  set_bits_3_4_in_word_10442052(param_1,8);
  set_bits_3_4_in_word_10442090(param_1,8);
  set_bits_8_9_in_word(param_1,0);
  store_value_at_offset_0x1c_104420c0(param_1,param_2);
  store_value_at_offset_0x20_104420c8(param_1,param_3);
  store_value_at_offset_0x24_104420d0(param_1,0);
  store_value_at_offset_0x28_104420d8(param_1,0);
  store_value_at_offset_0x2c(param_1,param_4);
  store_value_at_offset_0x30_104420e8(param_1,0);
  set_bit15_of_word_at_offset_0x18(param_1);
  iVar1 = test_bit15_of_vtable_slot(param_1);
  while (iVar1 != 0) {
    iVar1 = test_bit15_of_vtable_slot(param_1);
  }
  uVar2 = test_bit_8_of_vtable_slot(param_1);
  clear_struct_flags_and_fields(param_1);
  return uVar2;
}

/* @k10d alloc_and_zero_struct_1044223e @ 0x1044223e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_1044223e(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_10442282 @ 0x10442282
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_if_flag_set_10442282(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

