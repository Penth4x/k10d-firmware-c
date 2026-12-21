/* SrActuatorCtrl (292_sr_actuator_control) — Phase-A consolidation (67 -> 1)
 * Pentax K10D Shake Reduction (SR) actuator control classes & drivers.
 * Every @k10d provenance block and function body is preserved verbatim.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_subifd_tag_entry.h"
#include "exif_tag_entry.h"
#include "exif_tag_factory_base.h"
#include "gui_component.h"
#include "gui_drawable.h"
#include "gui_leaf.h"

/* @k10d FUN_105339aa @ 0x105339aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 292_sr_actuator_control (address-natural: after invoke_virtual_slot_11_10533990 0x10533990)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_105339aa(uint32_t param_1,int param_2)

{
  return param_2 == 0xc634;
}

/* @k10d FUN_10533b3e @ 0x10533b3e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot_three_10533aa2 0x10533aa2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_10533b3e(uint32_t param_1,int param_2)

{
  return param_2 == 0xa005;
}

/* @k10d FUN_10533b4c @ 0x10533b4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot_three_10533aa2 0x10533aa2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_10533b4c(uint32_t param_1,int param_2)

{
  return param_2 == 0x927c;
}

/* @k10d FUN_10533b5a @ 0x10533b5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot_three_10533aa2 0x10533aa2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10533b5a(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  if (param_2 != 0xa005) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* @k10d FUN_10533b7e @ 0x10533b7e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 292_sr_actuator_control (address-natural: after handle_message_0xa005_10533b6a 0x10533b6a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10533b7e(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0xa005) {
    uVar1 = *(uint32_t *)(param_1 + 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d FUN_10533ed0 @ 0x10533ed0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot5_or_init 0x10533e62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10533ed0(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((param_2 == 0x14a) || (param_2 == 0x8769)) || (param_2 == 0x8825)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_10533ef4 @ 0x10533ef4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot5_or_init 0x10533e62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10533ef4(uint32_t param_1,int param_2)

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

/* @k10d FUN_10533f4e @ 0x10533f4e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 292_sr_actuator_control (address-natural: after set_pointer_by_type_id_10533f1e 0x10533f1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10533f4e(int param_1,int param_2)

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

/* @k10d FUN_10534358 @ 0x10534358
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 292_sr_actuator_control (address-natural: after write_field_by_id 0x10534330)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10534358(uint32_t *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if (param_2 == 0x2c) {
    uVar1 = *param_1;
  }
  else {
    if (param_2 == 0x1a) {
      iVar2 = 4;
    }
    else if (param_2 == 0x29) {
      iVar2 = 8;
    }
    else {
      if (param_2 != 0xb) {
        return 0;
      }
      iVar2 = 0xc;
    }
    uVar1 = *(uint32_t *)(iVar2 + (int)param_1);
  }
  return uVar1;
}

/* @k10d actuator_drive @ 0x105343f6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed iterate_char_table_and_call_helper)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Iterates a null-terminated byte string, and for each printable ASCII character
 *   (0x20-0x86) calls a helper with a table lookup and advancing offsets.
 * summary:
 *   The function loops through the byte array pointed to by param_2 until a null byte is
 *   found. For each byte in the range 0x20 to 0x86, it performs a table lookup in
 *   DAT_1061e5a8, stores five parameters into a local stack buffer, and calls
 *   expand_bayer_macro_to_rgb with the result and incrementing offsets (param_3 * 0x18 and
 *   param_4 * 0x30). The prior note suggesting this is an actuator drive function is not
 *   supported by the code, which is a generic string/table iteration routine.
 * @end */

/* Actuator drive (DMA path target of svc_ctrl_draw_text_line). */

void actuator_drive
               (uint32_t param_1,byte *param_2,short param_3,short param_4,int param_5,
               uint16_t param_6,uint16_t param_7,uint16_t param_8,uint16_t param_9)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  int local_34 [5];
  
  piVar5 = local_34;
  uVar4 = (uint)(ushort)param_3 * 0x18 & 0xffff;
  bVar1 = *param_2;
  while (uVar2 = (uint)bVar1, uVar2 != 0) {
    if ((0x1f < uVar2) && (uVar2 < 0x87)) {
      iVar3 = *(int *)(DAT_1061e5a8 + (uVar2 - 0x20) * 4);
      *piVar5 = param_5;
      *(uint16_t *)((int)piVar5 + 6) = param_6;
      *(uint16_t *)((int)piVar5 + 10) = param_7;
      *(uint16_t *)((int)piVar5 + 0xe) = param_8;
      *(uint16_t *)((int)piVar5 + 0x12) = param_9;
      expand_bayer_macro_to_rgb(param_1,DAT_1061e744 + iVar3,uVar4,(uint)(ushort)param_4 * 0x30 & 0xffff,*piVar5
                   ,*(ushort *)((int)piVar5 + 6),*(ushort *)((int)piVar5 + 10),
                   *(ushort *)((int)piVar5 + 0xe),*(ushort *)((int)piVar5 + 0x12));
      uVar4 = uVar4 + 0x18 & 0xffff;
    }
    param_2 = param_2 + 1;
    bVar1 = *param_2;
  }
  return;
}

/* @k10d call_helper_if_flag_set_10533cde @ 0x10533cde
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Calls construct_object_with_vtable with the given parameters only if
 *   validate_event_code returns non-zero.
 * summary:
 *   The function first calls validate_event_code and checks its return value. If non-zero,
 *   it stores param_5 on the stack and invokes construct_object_with_vtable (a
 *   constructor/destructor body for cls_105b6a30) with 0x0, param_2, param_3, param_4, and
 *   param_5. It is virtual slot 3 of cls_1061e420. No camera-specific behavior is evident
 *   from the code alone.
 * @end */

void call_helper_if_flag_set_10533cde(uint32_t param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t auStack_18[1];
  
  puVar2 = (uint32_t *)auStack_18;
  iVar1 = validate_event_code((uint32_t)param_1, (uint32_t)param_2);
  if (iVar1 != 0) {
    *puVar2 = param_5;
    exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),param_2,param_3,param_4,*puVar2);
  }
  return;
}

/* @k10d check_event_code_validity @ 0x10533f7a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Returns 1 if param_2 matches one of a hardcoded set of event codes, else 0.
 * summary:
 *   The function performs a series of comparisons against param_2 to see if it equals one
 *   of several specific hex values (0xfe, 0x100-0x103, 0x106, 0x10f-0x112, 0x115-0x117,
 *   0x11c, 0x131, 0x14a, 0x201, 0x202, 0x8769). It returns 1 if a match is found, otherwise
 *   0. It is called as a virtual method (slot 3) of class cls_1061e470, suggesting it acts
 *   as a predicate or filter for event/message codes within an object-oriented framework.
 *   No other callees are present.
 * @end */

uint32_t check_event_code_validity(void *param_1,int param_2)

{
  if (param_2 != 0x112) {
    if (param_2 < 0x113) {
      if (param_2 != 0x103) {
        if (param_2 < 0x104) {
          if ((((param_2 != 0xfe) && (param_2 != 0x100)) && (param_2 != 0x101)) &&
             (param_2 != 0x102)) {
            return 0;
          }
        }
        else if (((param_2 != 0x106) && (param_2 != 0x10f)) &&
                ((param_2 != 0x110 && (param_2 != 0x111)))) {
          return 0;
        }
      }
    }
    else if (param_2 != 0x131) {
      if (param_2 < 0x132) {
        if (((param_2 != 0x115) && (param_2 != 0x116)) && ((param_2 != 0x117 && (param_2 != 0x11c)))
           ) {
          return 0;
        }
      }
      else if ((((param_2 != 0x14a) && (param_2 != 0x201)) && (param_2 != 0x202)) &&
              (param_2 != 0x8769)) {
        return 0;
      }
    }
  }
  return 1;
}

/* @k10d check_event_id_allowed @ 0x10533b90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t check_event_id_allowed(void *param_1,int param_2)

{
  if (param_2 != 0x9208) {
    if (param_2 < 0x9209) {
      if (param_2 != 0x8827) {
        if (param_2 < 0x8828) {
          if ((((param_2 != 1) && (param_2 != 2)) && (param_2 != 0x829a)) && (param_2 != 0x829d)) {
            return 0;
          }
        }
        else if (((param_2 != 0x9000) && (param_2 != 0x9003)) &&
                ((param_2 != 0x9204 && (param_2 != 0x9207)))) {
          return 0;
        }
      }
    }
    else if (param_2 != 0xa003) {
      if (param_2 < 0xa004) {
        if (((param_2 != 0x9209) && (param_2 != 0x920a)) &&
           ((param_2 != 0xa001 && (param_2 != 0xa002)))) {
          return 0;
        }
      }
      else if ((((param_2 != 0xa005) && (param_2 != 0xa408)) && (param_2 != 0xa409)) &&
              (param_2 != 0xa40a)) {
        return 0;
      }
    }
  }
  return 1;
}

/* @k10d cls_1061e380_delete @ 0x10533a36
 * name: verified (structural evidence: stores vtable 0x1061e380 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e380 (vtable 0x1061e380): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e380 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e380_delete(cls_1061e380 *param_1,uint param_2)

{
  if (param_1 != (cls_1061e380 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e380);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1061e380_new @ 0x105339fc
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x1061e380; returns param_1)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e380 (vtable 0x1061e380, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x1061e380; returns param_1
 * @end */

cls_105b6a50 * cls_1061e380_new(cls_1061e380 *param_1)

{
  if ((param_1 != (cls_1061e380 *)0x0) ||
     (param_1 = (cls_1061e380 *)heap_alloc((void *)8), param_1 != (cls_1061e380 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50));
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e380);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
  }
  return (param_1 != (cls_1061e380 *)0x0) ? &param_1->base_105b6a50 : (cls_105b6a50 *)0x0;
}

/* @k10d cls_1061e3d0_delete @ 0x10533c72
 * name: verified (structural evidence: stores vtable 0x1061e3d0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e3d0 (vtable 0x1061e3d0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e3d0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e3d0_delete(cls_1061e3d0 *param_1,uint param_2)

{
  if (param_1 != (cls_1061e3d0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e3d0);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1061e3d0_new @ 0x10533c38
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x1061e3d0; returns param_1)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e3d0 (vtable 0x1061e3d0, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x1061e3d0; returns param_1
 * @end */

cls_105b6a50 * cls_1061e3d0_new(cls_1061e3d0 *param_1)

{
  if ((param_1 != (cls_1061e3d0 *)0x0) ||
     (param_1 = (cls_1061e3d0 *)heap_alloc((void *)8), param_1 != (cls_1061e3d0 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50));
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e3d0);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
  }
  return (param_1 != (cls_1061e3d0 *)0x0) ? &param_1->base_105b6a50 : (cls_105b6a50 *)0x0;
}

/* @k10d cls_1061e420_delete @ 0x10533df6
 * name: verified (structural evidence: stores vtable 0x1061e420 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e420 (vtable 0x1061e420): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e420 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e420_delete(cls_1061e420 *param_1,uint param_2)

{
  if (param_1 != (cls_1061e420 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e420);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1061e420_new @ 0x10533dc2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1061e420; returns param_1)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e420 (vtable 0x1061e420, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1061e420; returns param_1
 * @end */

cls_105b6a50 * cls_1061e420_new(cls_1061e420 *param_1)

{
  if ((param_1 != (cls_1061e420 *)0x0) ||
     (param_1 = (cls_1061e420 *)heap_alloc((void *)4), (cls_105b6a50 *)param_1 != (cls_105b6a50 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)((cls_105b6a50 *)param_1));
    ((cls_105b6a50 *)param_1)->field_0x0 = (uintptr_t)((void *)0x1061e420);
  }
  return (cls_105b6a50 *)param_1;
}

/* @k10d cls_1061e470_delete @ 0x1053406a
 * name: verified (structural evidence: stores vtable 0x1061e470 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e470 (vtable 0x1061e470): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e470 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e470_delete(cls_1061e470 *param_1,uint param_2)

{
  if (param_1 != (cls_1061e470 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e470);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1061e470_new @ 0x10534028
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x1061e470; returns param_1)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e470 (vtable 0x1061e470, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x1061e470; returns param_1
 * @end */

cls_105b6a50 * cls_1061e470_new(cls_1061e470 *param_1)

{
  if ((param_1 != (cls_1061e470 *)0x0) ||
     (param_1 = (cls_1061e470 *)heap_alloc((void *)0x10), param_1 != (cls_1061e470 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50));
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e470);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
    param_1->field_0xc = (uintptr_t)((void *)0x0);
  }
  return (param_1 != (cls_1061e470 *)0x0) ? &param_1->base_105b6a50 : (cls_105b6a50 *)0x0;
}

/* @k10d cls_1061e4c0_delete @ 0x105340e2
 * name: verified (structural evidence: stores vtable 0x1061e4c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e4c0 (vtable 0x1061e4c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e4c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e4c0_delete(cls_1061e4c0 *param_1,uint param_2)

{
  int iVar1;
  
  if (param_1 != (cls_1061e4c0 *)0x0) {
    param_1->field_0xc = (uintptr_t)(&DAT_1061e4c0);
    iVar1 = param_1->field_0x10;
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[6].fn)
                (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[6].adj + iVar1,3);
    }
    gui_leaf_delete((GuiLeaf *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1061e4c0_new @ 0x105340a6
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1061e4c0; returns param_1)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e4c0 (vtable 0x1061e4c0, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1061e4c0; returns param_1
 * @end */

cls_105b49ec * cls_1061e4c0_new(cls_1061e4c0 *param_1)

{
  if ((param_1 != (cls_1061e4c0 *)0x0) ||
     (param_1 = (cls_1061e4c0 *)heap_alloc((void *)0x14), (cls_105b49ec *)param_1 != (cls_105b49ec *)0x0)) {
    gui_leaf_new((GuiLeaf *)(void *)(param_1));
    ((cls_105b49ec *)param_1)->field_0xc = (uint32_t)&DAT_1061e4c0;
    ((cls_105b49ec *)param_1)->field_0x10 = 0;
  }
  return (cls_105b49ec *)param_1;
}

/* @k10d dispatch_event_via_vtable_chain @ 0x105338e4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Dispatches an event by trying virtual slots 5 and 6 on the object, then a helper, then
 *   a nested object's virtual slot 2, falling back to three different constructors.
 * summary:
 *   The function first calls virtual slot 5 (offset 0x2c) on param_1. If that returns 0, it
 *   calls virtual slot 6 (offset 0x34) with param_2. If that also returns 0, it calls
 *   return_zero_stub_105339f8. If that returns 0, it dereferences param_1[1] to get a
 *   nested object and calls its virtual slot 2 (offset 0x1c) with param_2, param_3, and
 *   param_4. If any of the first three checks returns non-zero, or if
 *   return_zero_stub_105339f8 returns non-zero, it calls one of three different
 *   constructor/destructor bodies (construct_object_with_vtable,
 *   construct_cls_105fa778_object, or construct_cls_105b6d0c) with the event parameters.
 *   param_5 is stored on the stack before each fallback call.
 * @end */

void dispatch_event_via_vtable_chain(cls_1061e380 *param_1,uint32_t param_2,uint32_t param_3,int param_4,
                 uint32_t param_5)

{
  short sVar1;
  code *pcVar2;
  int iVar3;
  int *piVar4;
  uint32_t *puVar5;
  uint32_t auStack_1c[1];
  
  puVar5 = (uint32_t *)auStack_1c;
  iVar3 = (((vtbl_entry*)(param_1->field_0x0))[5].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2,param_3,param_4);
  if (iVar3 == 0) {
    iVar3 = (((vtbl_entry*)(param_1->field_0x0))[6].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj,param_2
                      );
    if (iVar3 == 0) {
      iVar3 = return_zero_stub_105339f8((uint32_t)(param_1),param_2);
      if (iVar3 == 0) {
        piVar4 = (int *)param_1->field_0x4;
        iVar3 = *piVar4;
        sVar1 = *(short *)(iVar3 + 0x18);
        pcVar2 = *(code **)(iVar3 + 0x1c);
        *puVar5 = param_5;
        (*pcVar2)((void *)((int)piVar4 + (int)sVar1),param_2,param_3,param_4,*puVar5);
      }
      else {
        *puVar5 = param_5;
        exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,(short)param_3,param_4,*puVar5);
      }
    }
    else {
      *puVar5 = param_5;
      construct_cls_105fa778_object(0,param_2,param_3,param_4);
    }
  }
  else {
    *puVar5 = param_5;
    exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),param_2,param_3,param_4,*puVar5);
  }
  return;
}

/* @k10d dispatch_object_state_change_10534156 @ 0x10534156
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 9 and dispatches to a virtual method on an associated object or
 *   the object itself.
 * summary:
 *   The function branches on the byte at param_1 + 9. If zero, it retrieves a pointer from
 *   param_1 + 0x10 and calls a virtual method (slot 9) on the object at that pointer's
 *   offset 0xc. If non-zero, it calls gui_component_is_visible, and if successful, calls a
 *   virtual method (slot 18) on the object at param_1 + 0x10 + 0xc, followed by
 *   gui_drawable_bind_surface. Finally, it calls a virtual method (slot 21) on the
 *   object at param_1 + 0xc with argument 0. The return value is 0 in the non-zero branch,
 *   otherwise undefined.
 * @end */

uint32_t dispatch_object_state_change_10534156(cls_1061e4c0 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if (param_1->field_0x9 == '\0') {
    iVar1 = *(int *)(param_1->field_0x10 + 0xc);
    uVar2 = (((vtbl_entry*)(iVar1))[9].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[9].adj);
  }
  else {
    iVar1 = gui_component_is_visible((GuiComponent *)(uintptr_t)(param_1));
    if ((iVar1 != 0) && (iVar1 = param_1->field_0x10, iVar1 != 0)) {
      uVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].adj + iVar1);
      gui_drawable_bind_surface((GuiDrawable *)(uintptr_t)(uVar2));
    }
    (((vtbl_entry*)(param_1->field_0xc))[21].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[21].adj,0);
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d dispatch_virtual_if_flag_clear @ 0x10534238
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void dispatch_virtual_if_flag_clear(cls_1061e4c0 *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)gui_component_match_id((GuiComponent *)(uintptr_t)param_1, (int)param_2);
  if (iVar1 == 0) {
    iVar1 = *(int *)(param_1->field_0x10 + 0xc);
    (((vtbl_entry*)(iVar1))[25].fn)(param_1->field_0x10 + (int)*(short *)(iVar1 + 200),param_2);
  }
  return;
}

/* @k10d dispatch_virtual_slot5_or_init @ 0x10533e62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 5 of param_1; if result is zero, initializes cls_105b6a30, else
 *   initializes cls_105b6d0c.
 * summary:
 *   Invokes virtual method slot 5 (offset 0x2c) on the object in param_1. If the return
 *   value is 0, it calls check_event_code_validity and, if that succeeds, constructs a
 *   cls_105b6a30 object via construct_object_with_vtable. Otherwise, it directly constructs
 *   a cls_105b6d0c object via construct_cls_105b6d0c. Returns the result of the constructor
 *   call.
 * @end */

uint dispatch_virtual_slot5_or_init(cls_1061e470 *param_1,int param_2,uint32_t param_3,int param_4,
                 uint32_t param_5)

{
  int iVar1;
  uint uVar3;
  uint32_t *puVar4;
  uint32_t auStack_20[1];
  
  puVar4 = (uint32_t *)auStack_20;
  uVar3 = 0;
  iVar1 = (((vtbl_entry*)(param_1->field_0x0))[5].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2,param_3,param_4);
  if (iVar1 == 0) {
    iVar1 = check_event_code_validity(param_1,param_2);
    if (iVar1 != 0) {
      *puVar4 = param_5;
      uVar3 = (uint)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,(short)param_3,param_4,*puVar4);
    }
  }
  else {
    *puVar4 = param_5;
    uVar3 = (uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),param_2,param_3,param_4,*puVar4);
  }
  return uVar3;
}

/* @k10d dispatch_virtual_slot_three_10533aa2 @ 0x10533aa2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slots 5 and 6 of the object, then branches to one of three helper
 *   functions based on their return values.
 * summary:
 *   This function is virtual slot 3 of class cls_1061e3d0. It first calls virtual slot 5
 *   (offset 0x2c) on the object. If that returns 0, it calls virtual slot 6 (offset 0x34)
 *   with param_2. Depending on the results of these calls and check_event_id_allowed, it
 *   dispatches to one of three other functions (construct_object_with_vtable,
 *   construct_cls_105fa778_object, or construct_cls_105b6d0c), passing param_2 through
 *   param_5. The return value is the result of the final helper call.
 * @end */

uint dispatch_virtual_slot_three_10533aa2(cls_1061e3d0 *param_1,int param_2,uint32_t param_3,int param_4,
                 uint32_t param_5)

{
  int iVar1;
  uint uVar3;
  uint32_t *puVar4;
  uint32_t auStack_20[1];
  
  puVar4 = (uint32_t *)auStack_20;
  uVar3 = 0;
  iVar1 = (((vtbl_entry*)(param_1->field_0x0))[5].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2,param_3,param_4);
  if (iVar1 == 0) {
    iVar1 = (((vtbl_entry*)(param_1->field_0x0))[6].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[6].adj,param_2
                      );
    if (iVar1 == 0) {
      iVar1 = check_event_id_allowed(param_1,param_2);
      if (iVar1 != 0) {
        *puVar4 = param_5;
        uVar3 = (uint)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,(short)param_3,param_4,*puVar4);
      }
    }
    else {
      *puVar4 = param_5;
      uVar3 = construct_cls_105fa778_object(0,param_2,param_3,param_4);
    }
  }
  else {
    *puVar4 = param_5;
    uVar3 = (uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),param_2,param_3,param_4,*puVar4);
  }
  return uVar3;
}

/* @k10d expand_bayer_macro_to_rgb @ 0x1053447c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Decodes a 48x48 Bayer macro pattern into RGB and YCrCb pixel data in SDRAM.
 * summary:
 *   The function processes a 48x48 block of Bayer-encoded data (param_2) by first expanding
 *   it into a 576-byte intermediate buffer using a switch statement that handles specific
 *   macro codes (e.g., 0x33, 0xc0, 0xff). It then uses lookup tables (DAT_105984dc) to
 *   convert the expanded data into RGB values and writes them to a destination buffer
 *   (param_5) with a stride of param_6. Finally, it computes YCrCb values from the RGB data
 *   and writes them to a second destination buffer. The use of 48x48 blocks and Bayer-
 *   specific expansion codes strongly suggests this is part of the image pipeline, likely
 *   for demosaicing or preview generation.
 * @end */

/* WARNING: Instruction at (ram,0x10534594) overlaps instruction at (ram,0x10534592)
    */

void expand_bayer_macro_to_rgb(uint32_t param_1,byte *param_2,int param_3,uint param_4,int param_5,
                 ushort param_6,ushort param_7,ushort param_8,ushort param_9)

{
  byte bVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint8_t uVar4;
  uint8_t uVar5;
  uint8_t uVar6;
  int iVar7;
  uint8_t uVar9;
  int iVar8;
  byte bVar10;
  byte *pbVar11;
  uint8_t *puVar12;
  byte *pbVar13;
  int iVar14;
  uint uVar15;
  uint8_t *puVar16;
  ushort uVar18;
  uint uVar17;
  int iVar19;
  int iVar20;
  int iVar21;
  uint uVar22;
  /* stock frame offsets 0x294..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_294;
    uint8_t pad_0_[4];
    uint8_t* puStack_28c;
    uint8_t pad_1_[16];
    byte* pbStack_278;
    uint8_t* puStack_274;
    uint8_t* puStack_270;
    uint8_t pad_2_[28];
    byte abStack_250[576];
    uint8_t auStack_10[4];
    uint8_t auStack_c[4];
    uint8_t auStack_8[4];
  } frame_;
  uVar15 = (uint)param_6;
  iVar7 = (int)uVar15 >> 1;
  iVar20 = iVar7 * ((int)(uint)param_7 >> 1);
  iVar14 = uVar15 * param_7 + param_5;
  frame_.puStack_28c = (uint8_t *)(param_5 + param_3 + (param_4 & 0xffff) * uVar15);
  iVar8 = ((int)param_4 >> 1) * iVar7;
  iVar21 = iVar14 + iVar20;
  iVar19 = param_3 >> 1;
  frame_.puStack_270 = (uint8_t *)(iVar14 + iVar8 + iVar19);
  frame_.puStack_274 = (uint8_t *)(iVar21 + iVar8 + iVar19);
  frame_.pbStack_278 = (byte *)(iVar20 + iVar21 + param_4 * iVar7 + iVar19);
  iVar20 = (uint)param_8 * 3;
  uVar2 = (DAT_105984dc/*ROM*/)[iVar20];
  uVar3 = DAT_105984de[iVar20];
  uVar4 = DAT_105984dd[iVar20];
  if (param_9 == 0xff) {
    uVar5 = 0;
    uVar9 = 0x80;
    uVar6 = 0x80;
  }
  else {
    iVar20 = (uint)param_9 * 3;
    uVar5 = (DAT_105984dc/*ROM*/)[iVar20];
    uVar6 = DAT_105984de[iVar20];
    uVar9 = DAT_105984dd[iVar20];
  }
  for (iVar20 = 0; iVar20 < (int)sizeof(frame_.abStack_250); iVar20++) {
    frame_.abStack_250[iVar20] = 0;
  }
  pbVar11 = frame_.abStack_250;
  iVar20 = 0;
  do {
    uVar18 = 0;
    do {
      switch(*param_2) {
      case 3:
        *pbVar11 = 0;
        pbVar11[1] = 0;
        pbVar11[2] = 0;
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xc:
        iVar8 = 1;
        do {
          *pbVar11 = 0;
          pbVar11[1] = 0;
          pbVar11[2] = 0;
          iVar8 = iVar8 + -1;
          pbVar11 = pbVar11 + 3;
        } while (-1 < iVar8);
        uVar18 = uVar18 + 6;
        break;
      case 0xf:
        iVar8 = 2;
        do {
          *pbVar11 = 0;
          pbVar11[1] = 0;
          pbVar11[2] = 0;
          pbVar11[3] = 0;
          iVar8 = iVar8 + -1;
          pbVar11 = pbVar11 + 4;
        } while (-1 < iVar8);
        uVar18 = uVar18 + 0xc;
        break;
      case 0x33:
        if (pbVar11 >= frame_.abStack_250 + 3) {
          *pbVar11 = pbVar11[-3];
          pbVar11[1] = pbVar11[-2];
          pbVar11[2] = pbVar11[-1];
        }
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0x3c:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          *pbVar11 = pbVar11[-6];
          pbVar11[1] = pbVar11[-5];
        }
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0x3f:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          *pbVar11 = pbVar11[-6];
          pbVar11[1] = pbVar11[-5];
          pbVar11[2] = pbVar11[-4];
        }
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xc0:
        *pbVar11 = 0x55;
        pbVar11[1] = 0x55;
        pbVar11[2] = 0x55;
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xc3:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          pbVar13 = pbVar11 + -6;
          iVar8 = 1;
          do {
            *pbVar11 = *pbVar13;
            pbVar11[1] = pbVar13[1];
            pbVar11[2] = pbVar13[2];
            pbVar11 = pbVar11 + 3;
            iVar8 = iVar8 + -1;
            pbVar13 = pbVar13 + 3;
          } while (-1 < iVar8);
        } else {
          pbVar11 = pbVar11 + 6;
        }
        uVar18 = uVar18 + 6;
        break;
      case 0xcc:
        *pbVar11 = 0xaa;
        pbVar11[1] = 0xaa;
        pbVar11[2] = 0xaa;
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xcf:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          pbVar13 = pbVar11 + -6;
          iVar8 = 1;
          do {
            *pbVar11 = *pbVar13;
            pbVar11[1] = pbVar13[1];
            pbVar11[2] = pbVar13[2];
            pbVar11 = pbVar11 + 3;
            iVar8 = iVar8 + -1;
            pbVar13 = pbVar13 + 3;
          } while (-1 < iVar8);
        } else {
          pbVar11 = pbVar11 + 6;
        }
        uVar18 = uVar18 + 6;
        break;
      case 0xf0:
        *pbVar11 = 0;
        pbVar11[1] = 0;
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0xf3:
        *pbVar11 = 0x55;
        pbVar11[1] = 0x55;
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0xfc:
        *pbVar11 = 0xaa;
        pbVar11[1] = 0xaa;
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0xff:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          pbVar13 = pbVar11 + -6;
          iVar8 = 2;
          do {
            *pbVar11 = *pbVar13;
            pbVar11[1] = pbVar13[1];
            pbVar11[2] = pbVar13[2];
            pbVar11[3] = pbVar13[3];
            pbVar11 = pbVar11 + 4;
            iVar8 = iVar8 + -1;
            pbVar13 = pbVar13 + 4;
          } while (-1 < iVar8);
        } else {
          pbVar11 = pbVar11 + 12;
        }
        uVar18 = uVar18 + 0xc;
        break;
      default:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xd:
      case 0xe:
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
      case 0x14:
      case 0x15:
      case 0x16:
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1a:
      case 0x1b:
      case 0x1c:
      case 0x1d:
      case 0x1e:
      case 0x1f:
      case 0x20:
      case 0x21:
      case 0x22:
      case 0x23:
      case 0x24:
      case 0x25:
      case 0x26:
      case 0x27:
      case 0x28:
      case 0x29:
      case 0x2a:
      case 0x2b:
      case 0x2c:
      case 0x2d:
      case 0x2e:
      case 0x2f:
      case 0x30:
      case 0x31:
      case 0x32:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
      case 0x3a:
      case 0x3b:
      case 0x3d:
      case 0x3e:
      case 0x40:
      case 0x41:
      case 0x42:
      case 0x43:
      case 0x44:
      case 0x45:
      case 0x46:
      case 0x47:
      case 0x48:
      case 0x49:
      case 0x4a:
      case 0x4b:
      case 0x4c:
      case 0x4d:
      case 0x4e:
      case 0x4f:
      case 0x50:
      case 0x51:
      case 0x52:
      case 0x53:
      case 0x54:
      case 0x55:
      case 0x56:
      case 0x57:
      case 0x58:
      case 0x59:
      case 0x5a:
      case 0x5b:
      case 0x5c:
      case 0x5d:
      case 0x5e:
      case 0x5f:
      case 0x60:
      case 0x61:
      case 0x62:
      case 99:
      case 100:
      case 0x65:
      case 0x66:
      case 0x67:
      case 0x68:
      case 0x69:
      case 0x6a:
      case 0x6b:
      case 0x6c:
      case 0x6d:
      case 0x6e:
      case 0x6f:
      case 0x70:
      case 0x71:
      case 0x72:
      case 0x73:
      case 0x74:
      case 0x75:
      case 0x76:
      case 0x77:
      case 0x78:
      case 0x79:
      case 0x7a:
      case 0x7b:
      case 0x7c:
      case 0x7d:
      case 0x7e:
      case 0x7f:
      case 0x80:
      case 0x81:
      case 0x82:
      case 0x83:
      case 0x84:
      case 0x85:
      case 0x86:
      case 0x87:
      case 0x88:
      case 0x89:
      case 0x8a:
      case 0x8b:
      case 0x8c:
      case 0x8d:
      case 0x8e:
      case 0x8f:
      case 0x90:
      case 0x91:
      case 0x92:
      case 0x93:
      case 0x94:
      case 0x95:
      case 0x96:
      case 0x97:
      case 0x98:
      case 0x99:
      case 0x9a:
      case 0x9b:
      case 0x9c:
      case 0x9d:
      case 0x9e:
      case 0x9f:
      case 0xa0:
      case 0xa1:
      case 0xa2:
      case 0xa3:
      case 0xa4:
      case 0xa5:
      case 0xa6:
      case 0xa7:
      case 0xa8:
      case 0xa9:
      case 0xaa:
      case 0xab:
      case 0xac:
      case 0xad:
      case 0xae:
      case 0xaf:
      case 0xb0:
      case 0xb1:
      case 0xb2:
      case 0xb3:
      case 0xb4:
      case 0xb5:
      case 0xb6:
      case 0xb7:
      case 0xb8:
      case 0xb9:
      case 0xba:
      case 0xbb:
      case 0xbc:
      case 0xbd:
      case 0xbe:
      case 0xbf:
      case 0xc1:
      case 0xc2:
      case 0xc4:
      case 0xc5:
      case 0xc6:
      case 199:
      case 200:
      case 0xc9:
      case 0xca:
      case 0xcb:
      case 0xcd:
      case 0xce:
      case 0xd0:
      case 0xd1:
      case 0xd2:
      case 0xd3:
      case 0xd4:
      case 0xd5:
      case 0xd6:
      case 0xd7:
      case 0xd8:
      case 0xd9:
      case 0xda:
      case 0xdb:
      case 0xdc:
      case 0xdd:
      case 0xde:
      case 0xdf:
      case 0xe0:
      case 0xe1:
      case 0xe2:
      case 0xe3:
      case 0xe4:
      case 0xe5:
      case 0xe6:
      case 0xe7:
      case 0xe8:
      case 0xe9:
      case 0xea:
      case 0xeb:
      case 0xec:
      case 0xed:
      case 0xee:
      case 0xef:
      case 0xf1:
      case 0xf2:
      case 0xf4:
      case 0xf5:
      case 0xf6:
      case 0xf7:
      case 0xf8:
      case 0xf9:
      case 0xfa:
      case 0xfb:
      case 0xfd:
      case 0xfe:
        *pbVar11 = *param_2;
        pbVar11 = pbVar11 + 1;
        uVar18 = uVar18 + 1;
      }
      param_2 = param_2 + 1;
    } while (uVar18 < 6);
    iVar20 = iVar20 + 1;
  } while (iVar20 < 0x30);
  iVar20 = 0;
  pbVar11 = frame_.abStack_250;
  frame_.auStack_10[0] = uVar5;
  frame_.auStack_10[1] = 0;
  frame_.auStack_10[2] = uVar2;
  frame_.auStack_10[3] = uVar2;
  do {
    iVar8 = 1;
    puVar12 = frame_.puStack_28c;
    do {
      uVar15 = (uint)*pbVar11;
      *puVar12 = frame_.auStack_10[(int)uVar15 >> 6];
      puVar12[1] = frame_.auStack_10[(int)uVar15 >> 4 & 3];
      puVar12[2] = frame_.auStack_10[(int)uVar15 >> 2 & 3];
      puVar12[3] = frame_.auStack_10[uVar15 & 3];
      uVar15 = (uint)pbVar11[1];
      puVar12[4] = frame_.auStack_10[(int)uVar15 >> 6];
      puVar12[5] = frame_.auStack_10[(int)uVar15 >> 4 & 3];
      puVar12[6] = frame_.auStack_10[(int)uVar15 >> 2 & 3];
      puVar12[7] = frame_.auStack_10[uVar15 & 3];
      uVar15 = (uint)pbVar11[2];
      pbVar11 = pbVar11 + 3;
      puVar12[8] = frame_.auStack_10[(int)uVar15 >> 6];
      puVar12[9] = frame_.auStack_10[(int)uVar15 >> 4 & 3];
      puVar12[10] = frame_.auStack_10[(int)uVar15 >> 2 & 3];
      puVar12[0xb] = frame_.auStack_10[uVar15 & 3];
      iVar8 = iVar8 + -1;
      puVar12 = puVar12 + 0xc;
    } while (-1 < iVar8);
    iVar20 = iVar20 + 1;
    frame_.puStack_28c = frame_.puStack_28c + param_6;
  } while (iVar20 < 0x30);
  frame_.auStack_c[0] = uVar6;
  frame_.auStack_c[1] = 0x80;
  pbVar11 = frame_.abStack_250;
  frame_.auStack_c[2] = uVar3;
  frame_.auStack_c[3] = uVar3;
  frame_.auStack_8[1] = 0x80;
  frame_.auStack_8[0] = uVar9;
  uVar15 = 0;
  frame_.auStack_8[2] = uVar4;
  frame_.auStack_8[3] = uVar4;
  do {
    if ((uVar15 & 1) == 0) {
      pbVar11 = pbVar11 + 6;
    }
    else {
      iVar20 = 1;
      puVar12 = frame_.puStack_270;
      puVar16 = frame_.puStack_274;
      do {
        bVar10 = *pbVar11;
        uVar22 = (int)(uint)bVar10 >> 4 & 3;
        *puVar12 = frame_.auStack_c[uVar22];
        uVar17 = bVar10 & 3;
        *puVar16 = frame_.auStack_8[uVar22];
        puVar12[1] = frame_.auStack_c[uVar17];
        puVar16[1] = frame_.auStack_8[uVar17];
        bVar10 = pbVar11[1];
        uVar17 = (int)(uint)bVar10 >> 4 & 3;
        puVar12[2] = frame_.auStack_c[uVar17];
        puVar16[2] = frame_.auStack_8[uVar17];
        uVar17 = bVar10 & 3;
        puVar12[3] = frame_.auStack_c[uVar17];
        puVar16[3] = frame_.auStack_8[uVar17];
        bVar10 = pbVar11[2];
        pbVar11 = pbVar11 + 3;
        uVar17 = (int)(uint)bVar10 >> 4 & 3;
        puVar12[4] = frame_.auStack_c[uVar17];
        puVar16[4] = frame_.auStack_8[uVar17];
        uVar17 = bVar10 & 3;
        puVar12[5] = frame_.auStack_c[uVar17];
        puVar16[5] = frame_.auStack_8[uVar17];
        puVar16 = puVar16 + 6;
        iVar20 = iVar20 + -1;
        puVar12 = puVar12 + 6;
      } while (-1 < iVar20);
      frame_.puStack_270 = frame_.puStack_270 + iVar7;
      frame_.puStack_274 = frame_.puStack_274 + iVar7;
    }
    uVar15 = uVar15 + 1;
  } while ((int)uVar15 < 0x30);
  pbVar11 = frame_.abStack_250;
  frame_.iStack_294 = 0;
code_r0x105349c0:
  iVar20 = 1;
  pbVar13 = frame_.pbStack_278;
  do {
    bVar1 = *pbVar11;
    uVar15 = (uint)bVar1;
    bVar10 = 0;
    if (((int)uVar15 >> 6 != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if ((((int)uVar15 >> 4 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534a10:
      if (bVar10 == 0xf) goto LAB_10534a14;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534a10;
LAB_10534a14:
      bVar10 = 0xc;
    }
    *pbVar13 = bVar10;
    bVar10 = 0;
    if ((((int)uVar15 >> 2 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534a54:
      if (bVar10 == 0xf) goto LAB_10534a58;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534a54;
LAB_10534a58:
      bVar10 = 0xc;
    }
    pbVar13[1] = bVar10;
    bVar1 = pbVar11[1];
    uVar15 = (uint)bVar1;
    bVar10 = 0;
    if (((int)uVar15 >> 6 != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if ((((int)uVar15 >> 4 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534aa4:
      if (bVar10 == 0xf) goto LAB_10534aa8;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534aa4;
LAB_10534aa8:
      bVar10 = 0xc;
    }
    pbVar13[2] = bVar10;
    bVar10 = 0;
    if ((((int)uVar15 >> 2 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534ae8:
      if (bVar10 == 0xf) goto LAB_10534aec;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534ae8;
LAB_10534aec:
      bVar10 = 0xc;
    }
    pbVar13[3] = bVar10;
    bVar1 = pbVar11[2];
    uVar15 = (uint)bVar1;
    pbVar11 = pbVar11 + 3;
    bVar10 = 0;
    if (((int)uVar15 >> 6 != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if ((((int)uVar15 >> 4 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534b38:
      if (bVar10 == 0xf) goto LAB_10534b3c;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534b38;
LAB_10534b3c:
      bVar10 = 0xc;
    }
    pbVar13[4] = bVar10;
    bVar10 = 0;
    if ((((int)uVar15 >> 2 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534b7c:
      if (bVar10 == 0xf) goto LAB_10534b80;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534b7c;
LAB_10534b80:
      bVar10 = 0xc;
    }
    pbVar13[5] = bVar10;
    iVar20 = iVar20 + -1;
    if (iVar20 < 0) break;
    pbVar13 = pbVar13 + 6;
  } while( true );
  frame_.pbStack_278 = frame_.pbStack_278 + iVar7;
  frame_.iStack_294 = frame_.iStack_294 + 1;
  if (0x2f < frame_.iStack_294) {
    return;
  }
  goto code_r0x105349c0;
}

/* @k10d forward_virtual_call_via_member @ 0x105342a0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Calls a shared virtual helper then forwards param_2 to a virtual method of a member
 *   object.
 * summary:
 *   The function first calls gui_leaf_set_visible with the object pointer and the
 *   low byte of param_2. It then dereferences the member pointer at offset 0x10 to get a
 *   sub-object, reads its vtable, and invokes virtual slot 1 (offset 0xc) on that sub-
 *   object, passing the adjusted this pointer and the full param_2. This is a standard C++
 *   virtual call forwarding pattern.
 * @end */

void forward_virtual_call_via_member(void *param_1,uint32_t param_2)

{
  int iVar1;
  
  gui_leaf_set_visible(param_1,(char)param_2);
  iVar1 = *(int *)(*(int *)((int)param_1 + 0x10) + 0xc);
  (((vtbl_entry*)(iVar1))[1].fn)(*(int *)((int)param_1 + 0x10) + (int)*(short *)(iVar1 + 8),param_2);
  return;
}

/* @k10d free_heap_if_flag_set_105343ac @ 0x105343ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_105343ac(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d get_or_create_singleton_object_10533898 @ 0x10533898
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void * get_or_create_singleton_object_10533898(void)

{
  if (iRam8005b110 == 0) {
    iRam8005b110 = 1;
    cls_1061e380_new((cls_1061e380 *)0x8005b108/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80014890/*SDRAM*/);
  }
  return (void *)0x8005b108/*SDRAM*/;
}

/* @k10d get_or_create_singleton_object_10533ca8 @ 0x10533ca8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_object_10533ca8(void)

{
  if (iRam8005b124 == 0) {
    iRam8005b124 = 1;
    cls_1061e420_new((cls_1061e420 *)0x8005b120/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800148b8/*SDRAM*/);
  }
  return 0x8005b120/*SDRAM*/;
}

/* @k10d get_or_create_singleton_object_10533e2c @ 0x10533e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_object_10533e2c(void)

{
  if (iRam8005b138 == 0) {
    iRam8005b138 = 1;
    cls_1061e470_new((cls_1061e470 *)0x8005b128/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800148cc/*SDRAM*/);
  }
  return 0x8005b128/*SDRAM*/;
}

/* @k10d get_or_init_ram_object_10533a6c @ 0x10533a6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t get_or_init_ram_object_10533a6c(void)

{
  if (iRam8005b11c == 0) {
    iRam8005b11c = 1;
    cls_1061e3d0_new((cls_1061e3d0 *)0x8005b114/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800148a4/*SDRAM*/);
  }
  return 0x8005b114/*SDRAM*/;
}

/* @k10d get_or_init_sram_block_105342fe @ 0x105342fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_sram_block_105342fe(void)

{
  if (_DAT_8005b14c/*SDRAM*/ == 0) {
    _DAT_8005b14c/*SDRAM*/ = 1;
    init_two_word_pair_struct((void *)0x8005b13c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800148e0/*SDRAM*/);
  }
  return 0x8005b13c/*SDRAM*/;
}

/* @k10d get_or_init_sram_block_105343c4 @ 0x105343c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM block, initializing it once on first call.
 * summary:
 *   Checks the flag at 0x8005b154; if zero, sets it to 1 and calls two unnamed initializers
 *   (alloc_sysparam_store_if_null and prepend_to_singly_linked_list) with SDRAM addresses.
 *   Always returns the constant pointer 0x8005b150. The callees' roles are unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_sram_block_105343c4(void)

{
  if (_DAT_8005b154/*SDRAM*/ == 0) {
    _DAT_8005b154/*SDRAM*/ = 1;
    alloc_sysparam_store_if_null(0x8005b150/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800148f4/*SDRAM*/);
  }
  return 0x8005b150/*SDRAM*/;
}

/* @k10d handle_message_0xa005_10533b6a @ 0x10533b6a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Checks if param_2 equals 0xa005 and if so stores param_3 at offset 4 of param_1.
 * summary:
 *   The function performs a simple comparison of the integer parameter param_2 against the
 *   constant 0xa005. If the values match, it writes the pointer param_3 to the memory
 *   location at offset 4 of the object pointed to by param_1. It returns true if the
 *   condition is met, false otherwise. No other side effects or callees are present.
 * @end */

bool handle_message_0xa005_10533b6a(cls_1061e3d0 *param_1,int param_2,void *param_3)

{
  if (param_2 == 0xa005) {
    *(void **)((char *)param_1 + 4) = param_3;
  }
  return param_2 == 0xa005;
}

/* @k10d init_two_word_pair_struct @ 0x10534384
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Initializes a 16-byte heap-allocated struct with two 0xffff words and two zero words.
 * summary:
 *   If param_1 is NULL, allocates 0x10 bytes via heap_alloc. Sets the first and third
 *   32-bit words to 0xffff and the second and fourth to 0. The caller receives the pointer
 *   in r4 (return value), which Ghidra types as void. No camera-specific subsystem is
 *   indicated by the data pattern or callees.
 * @end */

void init_two_word_pair_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0xffff;
    param_1[1] = 0;
    param_1[2] = 0xffff;
  }
  return;
}

/* @k10d invoke_virtual_method_if_flag_clear_105342ce @ 0x105342ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_method_if_flag_clear_105342ce(cls_1061e4c0 *param_1)

{
  int iVar1;
  
  iVar1 = gui_component_is_dirty((GuiComponent *)(uintptr_t)param_1);
  if (iVar1 == 0) {
    iVar1 = *(int *)(param_1->field_0x10 + 0xc);
    (((vtbl_entry*)(iVar1))[22].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[22].adj);
  }
  return;
}

/* @k10d invoke_virtual_method_on_nested_object_10534202 @ 0x10534202
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_nested_object_10534202(cls_1061e4c0 *param_1,uint32_t param_2)

{
  int iVar1;
  
  gui_component_set_dirty((GuiComponent *)(uintptr_t)param_1, (uint8_t)param_2);
  iVar1 = *(int *)(param_1->field_0x10 + 0xc);
  (((vtbl_entry*)(iVar1))[21].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[21].adj,param_2);
  return;
}

/* @k10d invoke_virtual_slot_11_10533990 @ 0x10533990
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_11_10533990(cls_1061e380 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[5].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[5].adj));
  return;
}

/* @k10d invoke_virtual_slot_8_on_nested_object @ 0x10534138
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_8_on_nested_object(cls_1061e4c0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x10 + 0xc);
  (((vtbl_entry*)(iVar1))[8].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[8].adj);
  return;
}

/* @k10d invoke_virtual_slot_if_flag_set_1053426c @ 0x1053426c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_if_flag_set_1053426c(cls_1061e4c0 *param_1)

{
  int iVar1;
  
  iVar1 = gui_component_get_drawable((GuiComponent *)(void *)param_1);
  if ((iVar1 == 0) && (iVar1 = param_1->field_0x10, iVar1 != 0)) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[18].adj + iVar1);
  }
  return;
}

/* @k10d invoke_virtual_slot_if_param2_not_330_105339d2 @ 0x105339d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_if_param2_not_330_105339d2(cls_1061e380 *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 != 0x14a) {
    iVar1 = *(int *)param_1->field_0x4;
    (((vtbl_entry*)(iVar1))[9].fn)
              ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[9].adj),param_2);
  }
  return;
}

/* @k10d invoke_virtual_slot_seven_105339b8 @ 0x105339b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_seven_105339b8(cls_1061e380 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[7].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[7].adj));
  return;
}

/* @k10d invoke_virtual_then_call_helper_105341d4 @ 0x105341d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void invoke_virtual_then_call_helper_105341d4(cls_1061e4c0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x10 + 0xc);
  (((vtbl_entry*)(iVar1))[10].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[10].adj);
  gui_leaf_render((GuiLeaf *)(void *)(param_1));
  return;
}

/* @k10d return_0_stub_1053398c @ 0x1053398c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_event_via_vtable_chain 0x105338e4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1053398c(void)

{
  return 0;
}

/* @k10d return_0_stub_105339f4 @ 0x105339f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after invoke_virtual_slot_if_param2_not_330_105339d2 0x105339d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105339f4(void)

{
  return 0;
}

/* @k10d return_0_stub_10533b3a @ 0x10533b3a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot_three_10533aa2 0x10533aa2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533b3a(void)

{
  return 0;
}

/* @k10d return_0_stub_10533d12 @ 0x10533d12
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after call_helper_if_flag_set_10533cde 0x10533cde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533d12(void)

{
  return 0;
}

/* @k10d return_0_stub_10533d16 @ 0x10533d16
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after call_helper_if_flag_set_10533cde 0x10533cde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533d16(void)

{
  return 0;
}

/* @k10d return_0_stub_10533d1a @ 0x10533d1a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after call_helper_if_flag_set_10533cde 0x10533cde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533d1a(void)

{
  return 0;
}

/* @k10d return_0_stub_10533d24 @ 0x10533d24
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after call_helper_if_flag_set_10533cde 0x10533cde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533d24(void)

{
  return 0;
}

/* @k10d return_0_stub_10533d28 @ 0x10533d28
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after call_helper_if_flag_set_10533cde 0x10533cde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533d28(void)

{
  return 0;
}

/* @k10d return_0_stub_10533ecc @ 0x10533ecc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot5_or_init 0x10533e62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533ecc(void)

{
  return 0;
}

/* @k10d return_0_stub_10533ef0 @ 0x10533ef0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 292_sr_actuator_control (address-natural: after dispatch_virtual_slot5_or_init 0x10533e62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10533ef0(void)

{
  return 0;
}

/* @k10d return_0xffffffff_stub_10533d1e @ 0x10533d1e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 292_sr_actuator_control (address-natural: after call_helper_if_flag_set_10533cde 0x10533cde)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0xffffffff_stub_10533d1e(void)

{
  return 0xffffffff;
}

/* @k10d return_true_constant_10533cda @ 0x10533cda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t return_true_constant_10533cda(void)

{
  return 1;
}

/* @k10d return_true_stub_10533a9e @ 0x10533a9e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_1061e3d0. It contains no logic,
 *   memory access, or calls, simply returning 1. It likely serves as a default or no-op
 *   implementation for an interface method.
 * @end */

uint32_t return_true_stub_10533a9e(void)

{
  return 1;
}

/* @k10d return_true_stub_10533e5e @ 0x10533e5e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that returns 1. It is virtual method slot 2 of class
 *   cls_1061e470, which derives from cls_105b6a50. No other logic or side effects are
 *   present.
 * @end */

uint32_t return_true_stub_10533e5e(void)

{
  return 1;
}

/* @k10d return_zero_stub_105339f8 @ 0x105339f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

__attribute__((noipa))
uint32_t return_zero_stub_105339f8(uint32_t param_x0, uint32_t param_x1)

{
  return 0;
}

/* @k10d set_pointer_by_type_id_10533f1e @ 0x10533f1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t set_pointer_by_type_id_10533f1e(cls_1061e470 *param_1,int param_2,void *param_3)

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

/* @k10d store_result_at_offset_four_105338ca @ 0x105338ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Calls get_or_create_singleton_object_10516ff2 and stores its return value at offset 4
 *   of the object, returning 1.
 * summary:
 *   This is virtual slot 2 of cls_1061e380. It invokes the single callee
 *   get_or_create_singleton_object_10516ff2, writes the returned 32-bit value into the
 *   second word (offset +4) of the object pointed to by param_1, and returns the constant
 *   1. The role of get_or_create_singleton_object_10516ff2 is unknown, so the stored
 *   value's meaning is undetermined.
 * @end */

uint32_t store_result_at_offset_four_105338ca(cls_1061e380 *param_1)

{
  void *puVar1;
  
  puVar1 = (void *)get_or_create_singleton_object_10516ff2();
  param_1->field_0x4 = (uint32_t)puVar1;
  return 1;
}

/* @k10d validate_event_code @ 0x10533d2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

uint32_t validate_event_code(uint32_t param_1,int param_2)

{
  if (param_2 != 0x20) {
    if (param_2 < 0x21) {
      if (param_2 != 0xc) {
        if (param_2 < 0xd) {
          if ((((param_2 != 2) && (param_2 != 3)) && (param_2 != 4)) && (param_2 != 8)) {
            return 0;
          }
        }
        else if (param_2 != 0x18) {
          if (param_2 < 0x19) {
            if ((param_2 != 0xd) && (param_2 != 0xe)) {
              return 0;
            }
          }
          else if ((param_2 != 0x19) && (param_2 != 0x1f)) {
            return 0;
          }
        }
      }
    }
    else if (param_2 != 0x3e) {
      if (param_2 < 0x3f) {
        if ((((param_2 != 0x21) && (param_2 != 0x33)) && (param_2 != 0x34)) && (param_2 != 0x37)) {
          return 0;
        }
      }
      else if (param_2 != 0x4f) {
        if (param_2 < 0x50) {
          if ((param_2 != 0x3f) && (param_2 != 0x4d)) {
            return 0;
          }
        }
        else if ((param_2 != 0x50) && (param_2 != 0x222)) {
          return 0;
        }
      }
    }
  }
  return 1;
}

/* @k10d write_field_at_offset_0x10 @ 0x105340a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void write_field_at_offset_0x10(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}

/* @k10d write_field_by_id @ 0x10534330
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 292_sr_actuator_control (unit names are model-proposed)
 * @end */

void write_field_by_id(uint32_t *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  
  if (param_2 == 0x2c) {
    *param_1 = param_3;
  }
  else {
    if (param_2 == 0x1a) {
      iVar1 = 4;
    }
    else if (param_2 == 0x29) {
      iVar1 = 8;
    }
    else {
      if (param_2 != 0xb) {
        return;
      }
      iVar1 = 0xc;
    }
    *(uint32_t *)(iVar1 + (int)param_1) = param_3;
  }
  return;
}
