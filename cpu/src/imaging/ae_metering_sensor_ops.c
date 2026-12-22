/* Target #139 Phase A: AeMeteringSensorOps (272_telemetry_cluster_d) verbatim consolidation (140 -> 1).
 * 0x10511a36..0x10513e8c consolidated from cpu/src/272_telemetry_cluster_d/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "cpucom_ae_info.h"
#include "irq_driver_base.h"
#include "rtos_mutex.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "irq_dispatcher.h"
#include "rtos_task.h"
#include "rtos_cyclic.h"

/* @k10d copy_object_fields_to_target @ 0x10511a36
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Copies four 32-bit fields and one byte from the source object to a target object, then
 *   invokes a virtual method on a sub-object.
 * summary:
 *   The function performs a virtual call on an object pointer stored at offset 0x8d4 of
 *   param_1, passing arguments 1, 1, and 0. It then copies four 32-bit values from offsets
 *   0xa0, 0xa4, 0x98, and 0x9c of param_1 to offsets 0x70, 0x74, 0x78, and 0x7c of an
 *   object pointed to by the pointer at offset 0x7f8. Finally, it writes a zero byte to
 *   offset 0x38 of that target object. No camera-specific subsystem is identifiable from
 *   the mechanical operations.
 * @end */

void copy_object_fields_to_target(int param_1)

{
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[24].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[24].adj + param_1,1,1,0);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x70) = *(uint32_t *)(param_1 + 0xa0);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x74) = *(uint32_t *)(param_1 + 0xa4);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x78) = *(uint32_t *)(param_1 + 0x98);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x7c) = *(uint32_t *)(param_1 + 0x9c);
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x38) = 0;
  return;
}

/* @k10d FUN_10511aac @ 0x10511aac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after copy_object_fields_to_target 0x10511a36)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10511aac(int param_1)

{
  *(uint16_t *)(param_1 + 0x8cc) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2170);
  *(uint16_t *)(param_1 + 0x8ce) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2172);
  *(uint16_t *)(param_1 + 0x8d0) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2174);
  *(uint16_t *)(param_1 + 0x8d2) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2176);
  return;
}

/* @k10d compare_two_short_pairs_10511af8 @ 0x10511af8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

uint32_t compare_two_short_pairs_10511af8(int param_1)

{
  uint32_t uVar1;
  
  if ((*(short *)(param_1 + 0x108) != *(short *)(param_1 + 0x124)) ||
     (uVar1 = 0, *(short *)(param_1 + 0x10a) != *(short *)(param_1 + 0x126))) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d FUN_10511b1e @ 0x10511b1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 56 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after compare_two_short_pairs_10511af8 0x10511af8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_10511b1e(int param_1)

{
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_c[4];
    uint uStack_8;
  } frame_;
  uint32_t w0, x;
  __trap_call_kernel_service_with_param(frame_.auStack_c);     /* stock: int #0x40, r12 = 0x1000e9d8; fills fp-8..fp-1 */
  /* stock 0x10511b32..: the 64-bit (w0:w1) - (+0x6b0:+0x6b4), shifted right 4 then left 4 -- the low word of it */
  w0 = *(uint32_t *)frame_.auStack_c;
  x = (((w0 - *(uint32_t *)(param_1 + 0x6b0)) & 0xf) << 28) | (frame_.uStack_8 >> 4);
  return (int)((x - *(uint32_t *)(param_1 + 0x6b4)) << 4);
}

/* @k10d copy_or_compute_pair_from_flags @ 0x10511b56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Copies two 16-bit values from offsets 0x108/0x10a to 0x124/0x126 if flags at 0x2a/0x2b
 *   match, otherwise calls helpers to compute them.
 * summary:
 *   Checks two byte flags at param_1+0x2a and param_1+0x2b. If they are 0x00 and 0x01
 *   respectively, it directly copies two 16-bit values from param_1+0x108 and param_1+0x10a
 *   to param_1+0x124 and param_1+0x126. Otherwise, it calls settings_getter with
 *   param_1+0x2ac and 0x52, then passes the result and the destination pointers to
 *   select_two_parameter_values_by_index. The specific subsystem is not identifiable from
 *   the provided context.
 * @end */

void copy_or_compute_pair_from_flags(int param_1)

{
  byte bVar1;
  uint8_t uStack_9;
  
  if ((*(char *)(param_1 + 0x2a) == '\0') && (*(char *)(param_1 + 0x2b) == '\x01')) {
    *(uint16_t *)(param_1 + 0x124) = *(uint16_t *)(param_1 + 0x108);
    *(uint16_t *)(param_1 + 0x126) = *(uint16_t *)(param_1 + 0x10a);
  }
  else {
    bVar1 = settings_getter(param_1 + 0x2ac,0x52);
    select_two_parameter_values_by_index(&uStack_9,(uint)bVar1,(uint16_t *)(param_1 + 0x124),
                 (uint16_t *)(param_1 + 0x126));
  }
  return;
}

/* @k10d init_sr_state_from_params @ 0x10511bc2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Initializes a Shake Reduction state object by reading SR-related parameters and storing
 *   computed values.
 * summary:
 *   Allocates a cls_1059e05c object on the stack. Reads two bytes from offsets 0x53 and
 *   0x52 of a parameter block (param_1 + 0x2ac). Calls lookup_table_entry and
 *   lookup_table_value_minus_offset with these bytes to compute values stored at
 *   param_1+300 and param_1+0x130. Finally calls virtual slot 1 of the object with argument
 *   2. The repeated use of 'SR' offsets and the specific class structure suggest
 *   initialization of Shake Reduction (sensor-shift) state.
 * @end */

void init_sr_state_from_params(int param_1)

{
  byte bVar2;
  byte bVar3;
  uint32_t uVar1;
  int iVar4;
  cls_1059e05c cStack_c;
  
  cls_1059e05c_new(&cStack_c);
  iVar4 = param_1 + 0x2ac;
  bVar2 = settings_getter(iVar4,0x53);
  bVar3 = settings_getter(iVar4,0x52);
  uVar1 = lookup_table_entry(&cStack_c,(uint)bVar2,(uint)bVar3);
  *(uint32_t *)(param_1 + 300) = uVar1;
  bVar2 = settings_getter(iVar4,0x53);
  bVar3 = settings_getter(iVar4,0x52);
  iVar4 = lookup_table_value_minus_offset(&cStack_c,(uint)bVar2,(uint)bVar3);
  *(int *)(param_1 + 0x130) = iVar4;
  virtual_destructor_free_104266ce((uint32_t *)&cStack_c, 2);
  return;
}

/* @k10d update_mode_flags_from_lookup @ 0x10511c54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void update_mode_flags_from_lookup(int param_1)

{
  char cVar1;
  int iVar2;
  
  cVar1 = settings_getter(param_1 + 0x2ac,0x51);
  if (cVar1 == '\0') {
    iVar2 = 0x2a;
  }
  else if (cVar1 == '\x01') {
    iVar2 = 0x2b;
  }
  else {
    if (cVar1 != '\x02') goto LAB_10511c9a;
    *(uint8_t *)(param_1 + 0x2a) = 1;
    iVar2 = 0x2b;
  }
  *(uint8_t *)(iVar2 + param_1) = 1;
LAB_10511c9a:
  if (*(char *)(param_1 + 0x2b) != '\0') {
    cVar1 = settings_getter(param_1 + 0x2ac,0x54);
    if (cVar1 == '\0') {
      *(uint8_t *)(param_1 + 0x28) = 1;
      *(uint8_t *)(param_1 + 0x694) = 0;
    }
    else {
      *(uint8_t *)(param_1 + 0x28) = 0;
      *(uint8_t *)(param_1 + 0x694) = 1;
    }
  }
  *(uint8_t *)(param_1 + 0x6a4) = 1;
  *(uint8_t *)(param_1 + 0x6a5) = 0;
  return;
}

/* @k10d evaluate_flash_readiness_flags @ 0x10511ce0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Sets two status flags in a control block based on virtual call results and helper
 *   function checks.
 * summary:
 *   The function initializes two byte flags at offsets 0x29 and 0x2f of the object passed
 *   in param_1. It performs a virtual call on an object pointer stored at offset 0x148,
 *   checking if the result is 0x09 or 0x0c. It then calls cpucom_ae_get_tvd and settings_getter,
 *   setting the first flag if the first helper returns a value less than 0x55 or the
 *   virtual call succeeded, and the second helper returns 0. It also calls
 *   get_sysparam_store_instance and get_sysparam_store_byte with arguments 0x19 and 0x15,
 *   setting the respective flags based on the return values and the result of cpucom_ae_get_svd.
 * @end */

void evaluate_flash_readiness_flags(int param_1)

{
  bool bVar1;
  char cVar3;
  uint32_t uVar2;
  int iVar4;
  
  *(uint8_t *)(param_1 + 0x29) = 0;
  *(uint8_t *)(param_1 + 0x2f) = 0;
  iVar4 = *(int *)(param_1 + 0x148);
  cVar3 = (((vtbl_entry*)(iVar4))[2].fn)((int)((vtbl_entry*)(iVar4))[2].adj + param_1 + 0x148,0);
  if ((cVar3 == '\t') || (cVar3 == '\f')) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  iVar4 = cpucom_ae_get_tvd((CpucomAeInfo *)((int *)(param_1 + 0x164)));
  if ((iVar4 < 0x55) || (bVar1)) {
    cVar3 = settings_getter(param_1 + 0x2ac,0xc0);
    if (cVar3 == '\0') {
      *(uint8_t *)(param_1 + 0x29) = 1;
    }
  }
  uVar2 = get_sysparam_store_instance();
  iVar4 = get_sysparam_store_byte((void*)(uVar2),0x19);
  if (iVar4 != 0) {
    *(uint8_t *)(param_1 + 0x29) = 1;
  }
  iVar4 = cpucom_ae_get_svd((CpucomAeInfo *)((int *)(param_1 + 0x164)));
  if (0x30 < iVar4) {
    uVar2 = get_sysparam_store_instance();
    iVar4 = get_sysparam_store_byte((void*)(uVar2),0x15);
    if (iVar4 == 0) {
      *(uint8_t *)(param_1 + 0x2f) = 1;
    }
  }
  return;
}

/* @k10d compute_exposure_metering_values @ 0x10511d9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10511dda) overlaps instruction at (ram,0x10511dd8)
    */

void compute_exposure_metering_values(int param_1)

{
  bool bVar1;
  ushort *puVar2;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  char cVar10;
  byte bVar11;
  char cVar12;
  uint8_t uVar13;
  uint8_t uVar14;
  ushort uVar9;
  int iVar15;
  
  iVar3 = param_1 + 0x2ac;
  cVar10 = settings_getter(iVar3,0x5b);
  if ((cVar10 == '\0') || (*(char *)(param_1 + 0x2a) == '\0')) {
    *(uint16_t *)(param_1 + 0x678) = 0;
    *(uint16_t *)(param_1 + 0x67a) = 0;
    return;
  }
  *(uint8_t *)(param_1 + 0x2c) = 1;
  *(uint16_t *)(param_1 + 0x678) = 0;
  *(uint16_t *)(param_1 + 0x67a) = 3;
  if (*(int *)(param_1 + 0x648) == 0) {
    if (*(char *)(param_1 + 0x2b) == '\0') {
      *(uint *)(param_1 + 0x648) = (uint)*(ushort *)(param_1 + 0x67a);
      *(uint32_t *)(param_1 + 0x64c) = 0;
    }
    else {
      *(uint *)(param_1 + 0x648) = *(ushort *)(param_1 + 0x67a) + 1;
      *(uint32_t *)(param_1 + 0x64c) = 0;
    }
  }
  else if (*(char *)(param_1 + 0x2b) == '\0') {
    *(uint *)(param_1 + 0x648) = *(int *)(param_1 + 0x648) * (uint)*(ushort *)(param_1 + 0x67a);
    *(uint *)(param_1 + 0x64c) =
         (*(int *)(param_1 + 0x64c) + -1) * (uint)*(ushort *)(param_1 + 0x67a);
  }
  else {
    *(uint *)(param_1 + 0x648) = (*(ushort *)(param_1 + 0x67a) + 1) * *(int *)(param_1 + 0x648);
    *(uint *)(param_1 + 0x64c) =
         (*(int *)(param_1 + 0x64c) + -1) * (*(ushort *)(param_1 + 0x67a) + 1);
  }
  if (5 < *(ushort *)(param_1 + 0x67a)) {
    *(uint16_t *)(param_1 + 0x67a) = 5;
  }
  bVar11 = settings_getter(iVar3,0x5b);
  cVar10 = settings_getter(iVar3,0xb8);
  uVar4 = 0;
  if (*(short *)(param_1 + 0x67a) != 0) {
    do {
      *(ushort *)(uVar4 * 2 + param_1 + 0x67c) = (ushort)bVar11;
      *(uint16_t *)(uVar4 * 2 + param_1 + 0x686) = 0;
      uVar4 = uVar4 + 1 & 0xffff;
    } while (uVar4 < *(ushort *)(param_1 + 0x67a));
  }
  if (bVar11 == 2) {
    iVar3 = param_1 + 0x2ac;
    cVar12 = settings_getter(iVar3,0x50);
    iVar15 = 0x59;
    if (cVar12 != '\0') {
      iVar15 = 0x56;
    }
    bVar11 = settings_getter(iVar3,iVar15);
    uVar6 = (ushort)bVar11;
    cVar12 = settings_getter(iVar3,0x5d);
    uVar5 = 0;
    if (cVar12 == '\0') {
      uVar5 = 1;
    }
    else if (cVar12 == '\x01') {
      uVar5 = 2;
    }
    else if (cVar12 == '\x02') {
      uVar5 = 3;
    }
    uVar9 = (ushort)bVar11;
    if (cVar10 == '\0') {
      *(ushort *)(param_1 + 0x686) = uVar9;
      if (uVar6 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = bVar11 - uVar5;
      }
      uVar6 = uVar6 + uVar5;
      *(short *)(param_1 + 0x688) = sVar7;
      if (6 < uVar6) {
        uVar6 = 6;
      }
    }
    else {
      if (cVar10 != '\x01') {
        if (cVar10 == '\x02') {
          *(ushort *)(param_1 + 0x688) = uVar9;
          if (uVar6 < uVar5) {
            sVar7 = 0;
          }
          else {
            sVar7 = bVar11 - uVar5;
          }
          uVar6 = uVar6 + uVar5;
          if (uVar6 < 7) {
            *(short *)(param_1 + 0x68a) = sVar7;
          }
          else {
            *(short *)(param_1 + 0x68a) = sVar7;
            uVar6 = 6;
          }
LAB_10512246:
          *(ushort *)(param_1 + 0x686) = uVar6;
          return;
        }
        *(ushort *)(param_1 + 0x686) = uVar9;
        if (uVar6 < uVar5) {
          sVar7 = 0;
        }
        else {
          sVar7 = bVar11 - uVar5;
        }
        uVar6 = uVar6 + uVar5;
        *(short *)(param_1 + 0x68a) = sVar7;
        if (6 < uVar6) {
          uVar6 = 6;
        }
LAB_10512006:
        iVar3 = 2;
        goto LAB_105124d8;
      }
      *(ushort *)(param_1 + 0x688) = uVar9;
      if (uVar6 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = bVar11 - uVar5;
      }
      uVar6 = uVar6 + uVar5;
      *(short *)(param_1 + 0x686) = sVar7;
      if (6 < uVar6) {
        uVar6 = 6;
      }
    }
LAB_10511f7c:
    iVar3 = 4;
    goto LAB_105124d8;
  }
  if (bVar11 == 4) {
    iVar3 = param_1 + 0x2ac;
    cVar12 = settings_getter(iVar3,0x50);
    iVar15 = 0x5a;
    if (cVar12 != '\0') {
      iVar15 = 0x57;
    }
    bVar11 = settings_getter(iVar3,iVar15);
    uVar6 = (ushort)bVar11;
    cVar12 = settings_getter(iVar3,0x5f);
    uVar5 = 0;
    if (cVar12 == '\0') {
      uVar5 = 1;
    }
    else if (cVar12 == '\x01') {
      uVar5 = 2;
    }
    else if (cVar12 == '\x02') {
      uVar5 = 3;
    }
    uVar9 = (ushort)bVar11;
    if (cVar10 == '\0') {
      *(ushort *)(param_1 + 0x686) = uVar9;
      if (uVar6 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = bVar11 - uVar5;
      }
      *(short *)(param_1 + 0x688) = sVar7;
      uVar6 = uVar6 + uVar5;
      if (6 < uVar6) {
        uVar6 = 6;
      }
    }
    else {
      if (cVar10 != '\x01') {
        if (cVar10 == '\x02') {
          *(ushort *)(param_1 + 0x688) = uVar9;
          if (uVar6 < uVar5) {
            sVar7 = 0;
          }
          else {
            sVar7 = bVar11 - uVar5;
          }
          *(short *)(param_1 + 0x68a) = sVar7;
          uVar6 = uVar6 + uVar5;
          if (6 < uVar6) {
            uVar6 = 6;
          }
          goto LAB_10512246;
        }
        *(ushort *)(param_1 + 0x686) = uVar9;
        if (uVar6 < uVar5) {
          sVar7 = 0;
        }
        else {
          sVar7 = bVar11 - uVar5;
        }
        *(short *)(param_1 + 0x68a) = sVar7;
        uVar6 = uVar6 + uVar5;
        if (6 < uVar6) {
          uVar6 = 6;
        }
        goto LAB_10512006;
      }
      *(ushort *)(param_1 + 0x688) = uVar9;
      if (uVar6 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = bVar11 - uVar5;
      }
      *(short *)(param_1 + 0x686) = sVar7;
      uVar6 = uVar6 + uVar5;
      if (6 < uVar6) {
        uVar6 = 6;
      }
    }
    goto LAB_10511f7c;
  }
  if (bVar11 == 3) {
    iVar3 = param_1 + 0x2ac;
    cVar12 = settings_getter(iVar3,0x50);
    iVar15 = 0x58;
    if (cVar12 != '\0') {
      iVar15 = 0x55;
    }
    bVar11 = settings_getter(iVar3,iVar15);
    uVar6 = (ushort)bVar11;
    cVar12 = settings_getter(iVar3,0x5e);
    uVar5 = 0;
    if (cVar12 == '\0') {
      uVar5 = 1;
    }
    else if (cVar12 == '\x01') {
      uVar5 = 2;
    }
    else if (cVar12 == '\x02') {
      uVar5 = 3;
    }
    uVar9 = (ushort)bVar11;
    if (cVar10 == '\0') {
      *(ushort *)(param_1 + 0x686) = uVar9;
      if (uVar6 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = bVar11 - uVar5;
      }
      uVar6 = uVar6 + uVar5;
      if (uVar6 < 7) {
        *(short *)(param_1 + 0x688) = sVar7;
      }
      else {
        *(short *)(param_1 + 0x688) = sVar7;
        uVar6 = 6;
      }
    }
    else {
      if (cVar10 != '\x01') {
        if (cVar10 == '\x02') {
          *(ushort *)(param_1 + 0x688) = uVar9;
          if (uVar6 < uVar5) {
            sVar7 = 0;
          }
          else {
            sVar7 = bVar11 - uVar5;
          }
          uVar6 = uVar6 + uVar5;
          *(short *)(param_1 + 0x68a) = sVar7;
          if (6 < uVar6) {
            uVar6 = 6;
          }
          goto LAB_10512246;
        }
        *(ushort *)(param_1 + 0x686) = uVar9;
        if (uVar6 < uVar5) {
          sVar7 = 0;
        }
        else {
          sVar7 = bVar11 - uVar5;
        }
        uVar6 = uVar6 + uVar5;
        if (uVar6 < 7) {
          *(short *)(param_1 + 0x68a) = sVar7;
        }
        else {
          *(short *)(param_1 + 0x68a) = sVar7;
          uVar6 = 6;
        }
        goto LAB_10512006;
      }
      *(ushort *)(param_1 + 0x688) = uVar9;
      if (uVar6 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = bVar11 - uVar5;
      }
      uVar6 = uVar6 + uVar5;
      if (uVar6 < 7) {
        *(short *)(param_1 + 0x686) = sVar7;
      }
      else {
        *(short *)(param_1 + 0x686) = sVar7;
        uVar6 = 6;
      }
    }
    goto LAB_10511f7c;
  }
  iVar3 = param_1 + 0x2ac;
  uVar13 = settings_getter(iVar3,0xd);
  uVar14 = settings_getter(iVar3,0x5c);
  uVar5 = 0;
  bVar1 = true;
  switch(uVar14) {
  case 0:
    uVar5 = 3;
    break;
  case 1:
    uVar5 = 2;
    break;
  case 2:
    uVar5 = 1;
    break;
  case 3:
    uVar5 = 3;
    goto LAB_105122c8;
  case 4:
    uVar5 = 2;
    goto LAB_105122c8;
  case 5:
    uVar5 = 1;
LAB_105122c8:
    bVar1 = false;
  default:
    goto switchD_105122b6_default;
  }
  bVar1 = true;
switchD_105122b6_default:
  uVar6 = 0;
  switch(uVar13) {
  case 0:
    bVar11 = settings_getter(iVar3,0x11);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x12;
    break;
  case 1:
    bVar11 = settings_getter(iVar3,0x13);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x14;
    break;
  case 2:
    bVar11 = settings_getter(iVar3,0x15);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x16;
    break;
  case 3:
    bVar11 = settings_getter(iVar3,0x17);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x18;
    break;
  case 4:
    bVar11 = settings_getter(iVar3,0x19);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x1a;
    break;
  case 5:
    bVar11 = settings_getter(iVar3,0x1b);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x1c;
    break;
  case 6:
    bVar11 = settings_getter(iVar3,0x1d);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x1e;
    break;
  case 7:
    bVar11 = settings_getter(iVar3,0x1f);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x20;
    break;
  case 8:
    bVar11 = settings_getter(iVar3,0x21);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x22;
    break;
  case 9:
    bVar11 = settings_getter(iVar3,0x23);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x24;
    break;
  case 10:
    bVar11 = settings_getter(iVar3,0x25);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x26;
    break;
  case 0xb:
    bVar11 = settings_getter(iVar3,0x27);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x28;
    break;
  case 0xc:
    bVar11 = settings_getter(iVar3,0x29);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x2a;
    break;
  case 0xd:
    bVar11 = settings_getter(iVar3,0x2c);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x2d;
    break;
  case 0xe:
    bVar11 = settings_getter(iVar3,0x2f);
    uVar9 = (ushort)bVar11;
    iVar15 = 0x30;
    break;
  default:
    uVar9 = 0;
    goto LAB_105123f0;
  }
  bVar11 = settings_getter(iVar3,iVar15);
  uVar6 = (ushort)bVar11;
LAB_105123f0:
  uVar8 = uVar9;
  if (!bVar1) {
    uVar8 = uVar6;
  }
  if (cVar10 == '\0') {
    *(ushort *)(param_1 + 0x686) = uVar8;
    if (uVar8 < uVar5) {
      sVar7 = 0;
    }
    else {
      sVar7 = uVar8 - uVar5;
    }
    uVar8 = uVar8 + uVar5;
    *(short *)(param_1 + 0x688) = sVar7;
    if (0xe < uVar8) {
      uVar8 = 0xe;
    }
    iVar3 = 4;
LAB_1051249c:
    *(ushort *)(iVar3 + param_1 + 0x686) = uVar8;
  }
  else {
    if (cVar10 == '\x01') {
      *(ushort *)(param_1 + 0x688) = uVar8;
      if (uVar8 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = uVar8 - uVar5;
      }
      uVar8 = uVar8 + uVar5;
      *(short *)(param_1 + 0x686) = sVar7;
      if (0xe < uVar8) {
        uVar8 = 0xe;
      }
      iVar3 = 4;
      goto LAB_1051249c;
    }
    if (cVar10 != '\x02') {
      *(ushort *)(param_1 + 0x686) = uVar8;
      if (uVar8 < uVar5) {
        sVar7 = 0;
      }
      else {
        sVar7 = uVar8 - uVar5;
      }
      uVar8 = uVar8 + uVar5;
      *(short *)(param_1 + 0x68a) = sVar7;
      if (0xe < uVar8) {
        uVar8 = 0xe;
      }
      iVar3 = 2;
      goto LAB_1051249c;
    }
    *(ushort *)(param_1 + 0x688) = uVar8;
    if (uVar8 < uVar5) {
      sVar7 = 0;
    }
    else {
      sVar7 = uVar8 - uVar5;
    }
    uVar8 = uVar8 + uVar5;
    *(short *)(param_1 + 0x68a) = sVar7;
    if (0xe < uVar8) {
      uVar8 = 0xe;
    }
    *(ushort *)(param_1 + 0x686) = uVar8;
  }
  puVar2 = (ushort *)(param_1 + 0x686);
  if (bVar1) {
    *puVar2 = *puVar2 << 8 | uVar6;
    *(ushort *)(param_1 + 0x688) = *(short *)(param_1 + 0x688) << 8 | uVar6;
    iVar3 = 4;
    uVar6 = *(short *)(param_1 + 0x68a) << 8 | uVar6;
  }
  else {
    uVar6 = uVar9 << 8;
    *puVar2 = *puVar2 | uVar6;
    *(ushort *)(param_1 + 0x688) = *(ushort *)(param_1 + 0x688) | uVar6;
    iVar3 = 4;
    uVar6 = *(ushort *)(param_1 + 0x68a) | uVar6;
  }
LAB_105124d8:
  *(ushort *)(iVar3 + param_1 + 0x686) = uVar6;
  return;
}

/* @k10d dispatch_status_code_by_index @ 0x105124f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Selects a status code based on a byte at an indexed offset and writes it via a helper
 *   function.
 * summary:
 *   Reads a 16-bit index from param_1+0x678 and uses it to access a table of 16-bit values
 *   starting at param_1+0x67c. Depending on the low byte of the first table entry, it calls
 *   settings_getter with specific arguments (0x50 or 0xd) to determine a secondary value.
 *   It then selects a specific integer constant (ranging from 0x11 to 0x5a) based on the
 *   secondary value or the high byte of the second table entry. Finally, it calls
 *   field_setter with param_1+0x2ac, the selected constant, and the low byte of the second
 *   table entry, and increments a counter at param_1+0x64c.
 * @end */

/* WARNING: Instruction at (ram,0x105125c4) overlaps instruction at (ram,0x105125c2)
    */

void dispatch_status_code_by_index(int param_1)

{
  uint8_t uVar1;
  int iVar2;
  char cVar3;
  uint8_t uVar4;
  int iVar5;
  int iVar6;
  uint8_t uVar7;
  
  iVar2 = (uint)*(ushort *)(param_1 + 0x678) * 2;
  iVar6 = param_1 + 0x686;
  cVar3 = (char)*(uint16_t *)(iVar2 + param_1 + 0x67c);
  uVar7 = (uint8_t)*(uint16_t *)(iVar2 + iVar6);
  if (cVar3 == '\x02') {
    cVar3 = settings_getter(param_1 + 0x2ac,0x50);
    iVar2 = 0x59;
    if (cVar3 != '\0') {
      iVar2 = 0x56;
    }
  }
  else if (cVar3 == '\x04') {
    cVar3 = settings_getter(param_1 + 0x2ac,0x50);
    if (cVar3 == '\0') {
      iVar2 = 0x5a;
    }
    else {
      iVar2 = 0x57;
    }
  }
  else if (cVar3 == '\x03') {
    cVar3 = settings_getter(param_1 + 0x2ac,0x50);
    if (cVar3 == '\0') {
      iVar2 = 0x58;
    }
    else {
      iVar2 = 0x55;
    }
  }
  else {
    iVar5 = param_1 + 0x2ac;
    uVar4 = settings_getter(iVar5,0xd);
    iVar2 = (uint)*(ushort *)(param_1 + 0x678) * 2;
    uVar1 = (uint8_t)((ushort)*(uint16_t *)(iVar2 + iVar6) >> 8);
    uVar7 = (uint8_t)*(uint16_t *)(iVar2 + iVar6);
    switch(uVar4) {
    case 0:
      field_setter(iVar5,0x11,uVar1);
      iVar2 = 0x12;
      break;
    case 1:
      field_setter(iVar5,0x13,uVar1);
      iVar2 = 0x14;
      break;
    case 2:
      field_setter(iVar5,0x15,uVar1);
      iVar2 = 0x16;
      break;
    case 3:
      field_setter(iVar5,0x17,uVar1);
      iVar2 = 0x18;
      break;
    case 4:
      field_setter(iVar5,0x19,uVar1);
      iVar2 = 0x1a;
      break;
    case 5:
      field_setter(iVar5,0x1b,uVar1);
      iVar2 = 0x1c;
      break;
    case 6:
      field_setter(iVar5,0x1d,uVar1);
      iVar2 = 0x1e;
      break;
    case 7:
      field_setter(iVar5,0x1f,uVar1);
      iVar2 = 0x20;
      break;
    case 8:
      field_setter(iVar5,0x21,uVar1);
      iVar2 = 0x22;
      break;
    case 9:
      field_setter(iVar5,0x23,uVar1);
      iVar2 = 0x24;
      break;
    case 10:
      field_setter(iVar5,0x25,uVar1);
      iVar2 = 0x26;
      break;
    case 0xb:
      field_setter(iVar5,0x27,uVar1);
      iVar2 = 0x28;
      break;
    case 0xc:
      field_setter(iVar5,0x29,uVar1);
      iVar2 = 0x2a;
      break;
    case 0xd:
      field_setter(iVar5,0x2c,uVar1);
      iVar2 = 0x2d;
      break;
    case 0xe:
      field_setter(iVar5,0x2f,uVar1);
      iVar2 = 0x30;
      break;
    default:
      goto code_r0x105126ce;
    }
  }
  field_setter(param_1 + 0x2ac,iVar2,uVar7);
code_r0x105126ce:
  *(int *)(param_1 + 0x64c) = *(int *)(param_1 + 0x64c) + 1;
  return;
}

/* @k10d set_flag_and_count_from_byte @ 0x105126e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void set_flag_and_count_from_byte(int param_1)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = settings_getter(param_1 + 0x2ac,0x60);
  if (cVar1 != '\0') {
    *(uint8_t *)(param_1 + 0x2d) = 1;
    *(uint16_t *)(param_1 + 0x690) = 0;
    bVar2 = settings_getter(param_1 + 0x2ac,0x60);
    *(ushort *)(param_1 + 0x692) = bVar2 + 1;
  }
  return;
}

/* @k10d compute_sensor_region_offsets @ 0x1051272e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void compute_sensor_region_offsets(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  
  uVar1 = (uint)*(ushort *)(param_1 + 0x108) * (uint)*(ushort *)(param_1 + 0x10a);
  uVar9 = uVar1 >> 1;
  iVar2 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x50));
  iVar3 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x7c) + iVar2 + uVar1);
  iVar4 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x7c) + iVar3 + uVar9);
  iVar5 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x7c) + iVar4 + uVar9);
  uVar6 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x7c) + iVar2);
  *(uint32_t *)(param_1 + 0xac) = uVar6;
  uVar6 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x7c) + iVar3);
  *(uint32_t *)(param_1 + 0xb0) = uVar6;
  uVar6 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x7c) + iVar4);
  *(uint32_t *)(param_1 + 0xb4) = uVar6;
  if (*(char *)(param_1 + 0x2e) == '\0') {
    iVar7 = compare_two_short_pairs_10511af8(param_1);
    if (iVar7 == 0) {
      *(uint32_t *)(param_1 + 0xb8) = *(uint32_t *)(param_1 + 0xac);
      *(uint32_t *)(param_1 + 0xbc) = *(uint32_t *)(param_1 + 0xb0);
      *(uint32_t *)(param_1 + 0xc0) = *(uint32_t *)(param_1 + 0xb4);
    }
    else {
      *(int *)(param_1 + 0xb8) = iVar2;
      *(int *)(param_1 + 0xbc) = iVar3;
      *(int *)(param_1 + 0xc0) = iVar4;
    }
  }
  else {
    uVar1 = (uint)*(ushort *)(param_1 + 0x124) * (uint)*(ushort *)(param_1 + 0x126);
    iVar2 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x5c));
    *(int *)(param_1 + 0xb8) = iVar2;
    iVar2 = align_down_to_32_bytes(param_1,iVar2 + uVar1);
    *(int *)(param_1 + 0xbc) = iVar2;
    uVar6 = align_down_to_32_bytes(param_1,iVar2 + (uVar1 >> 1));
    *(uint32_t *)(param_1 + 0xc0) = uVar6;
  }
  uVar1 = (uint)*(ushort *)(param_1 + 0x848) * (uint)*(ushort *)(param_1 + 0x84a);
  uVar8 = uVar1 >> 1;
  uVar9 = (uint)*(ushort *)(param_1 + 0x84c) * (uint)*(ushort *)(param_1 + 0x84e);
  *(int *)(param_1 + 0xc4) = iVar5;
  iVar2 = align_down_to_32_bytes(param_1,uVar1 + iVar5);
  *(int *)(param_1 + 200) = iVar2;
  iVar2 = align_down_to_32_bytes(param_1,iVar2 + uVar8);
  *(int *)(param_1 + 0xcc) = iVar2;
  iVar2 = align_down_to_32_bytes(param_1,iVar2 + uVar8);
  *(int *)(param_1 + 0xd0) = iVar2;
  iVar2 = align_down_to_32_bytes(param_1,iVar2 + uVar9);
  *(int *)(param_1 + 0xd4) = iVar2;
  uVar6 = align_down_to_32_bytes(param_1,iVar2 + (uVar9 >> 1));
  *(uint32_t *)(param_1 + 0xd8) = uVar6;
  *(uint32_t *)(param_1 + 0x6cc) = 1;
  *(uint32_t *)(param_1 + 0x6d0) = *(uint32_t *)(param_1 + 0xac);
  *(uint32_t *)(param_1 + 0x6d4) = *(uint32_t *)(param_1 + 0xb0);
  *(uint32_t *)(param_1 + 0x6d8) = *(uint32_t *)(param_1 + 0xb4);
  *(uint16_t *)(param_1 + 0x6dc) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(param_1 + 0x6de) = *(uint16_t *)(param_1 + 0x10a);
  *(uint16_t *)(param_1 + 0x6e0) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(param_1 + 0x6e2) = 0;
  *(uint16_t *)(param_1 + 0x6e4) = 0;
  *(uint32_t *)(param_1 + 0x6e8) = 1;
  *(uint32_t *)(param_1 + 0x6ec) = *(uint32_t *)(param_1 + 0xb8);
  *(uint32_t *)(param_1 + 0x6f0) = *(uint32_t *)(param_1 + 0xbc);
  *(uint32_t *)(param_1 + 0x6f4) = *(uint32_t *)(param_1 + 0xc0);
  *(uint16_t *)(param_1 + 0x6f8) = *(uint16_t *)(param_1 + 0x124);
  *(uint16_t *)(param_1 + 0x6fa) = *(uint16_t *)(param_1 + 0x126);
  *(uint16_t *)(param_1 + 0x6fc) = *(uint16_t *)(param_1 + 0x124);
  *(uint16_t *)(param_1 + 0x6fe) = 0;
  *(uint16_t *)(param_1 + 0x700) = 0;
  *(uint32_t *)(param_1 + 0x704) = 1;
  *(uint32_t *)(param_1 + 0x708) = *(uint32_t *)(param_1 + 0xc4);
  *(uint32_t *)(param_1 + 0x70c) = *(uint32_t *)(param_1 + 200);
  *(uint32_t *)(param_1 + 0x710) = *(uint32_t *)(param_1 + 0xcc);
  *(uint16_t *)(param_1 + 0x714) = *(uint16_t *)(param_1 + 0x848);
  *(uint16_t *)(param_1 + 0x716) = *(uint16_t *)(param_1 + 0x84a);
  *(uint16_t *)(param_1 + 0x718) = *(uint16_t *)(param_1 + 0x848);
  *(uint16_t *)(param_1 + 0x71a) = 0;
  *(uint16_t *)(param_1 + 0x71c) = 0;
  *(uint32_t *)(param_1 + 0x720) = 1;
  *(uint32_t *)(param_1 + 0x724) = *(uint32_t *)(param_1 + 0xd0);
  *(uint32_t *)(param_1 + 0x728) = *(uint32_t *)(param_1 + 0xd4);
  *(uint32_t *)(param_1 + 0x72c) = *(uint32_t *)(param_1 + 0xd8);
  *(uint16_t *)(param_1 + 0x730) = *(uint16_t *)(param_1 + 0x84c);
  *(uint16_t *)(param_1 + 0x732) = *(uint16_t *)(param_1 + 0x84e);
  *(uint16_t *)(param_1 + 0x734) = *(uint16_t *)(param_1 + 0x84c);
  *(uint16_t *)(param_1 + 0x736) = 0;
  *(uint16_t *)(param_1 + 0x738) = 0;
  *(uint32_t *)(param_1 + 0x73c) = 1;
  *(uint32_t *)(param_1 + 0x740) = *(uint32_t *)(param_1 + 0xac);
  *(uint32_t *)(param_1 + 0x744) = *(uint32_t *)(param_1 + 0xb0);
  *(uint32_t *)(param_1 + 0x748) = *(uint32_t *)(param_1 + 0xb4);
  *(uint16_t *)(param_1 + 0x74c) = *(uint16_t *)(param_1 + 0x128);
  *(uint16_t *)(param_1 + 0x74e) = *(uint16_t *)(param_1 + 0x12a);
  *(uint16_t *)(param_1 + 0x750) = *(uint16_t *)(param_1 + 0x128);
  *(uint16_t *)(param_1 + 0x752) = 0;
  *(uint16_t *)(param_1 + 0x754) = 0;
  return;
}

/* @k10d compute_pointer_offsets_and_init_struct @ 0x105129e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Computes a series of pointer offsets from a base field and initializes a large struct
 *   region with derived values and constants.
 * summary:
 *   The function branches on two byte flags at offsets 0x2a and 0x2b to determine the
 *   number of offset calculations. It repeatedly calls align_down_to_32_bytes with the
 *   object pointer and an accumulated offset (starting from field 0x54 and adding values
 *   from fields 0x858, 0x860, 0x86c, or 0x130) to compute new pointers, storing them in
 *   fields 0xdc through 0xf0. It then populates a large block of memory starting at offset
 *   0x774 with these computed pointers, other fields from the object, and hardcoded
 *   constants (1, 4, 0). The callee align_down_to_32_bytes is not named, but its usage
 *   suggests it performs a pointer adjustment or lookup based on the provided offset.
 * @end */

void compute_pointer_offsets_and_init_struct(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((*(char *)(param_1 + 0x2a) == '\0') && (*(char *)(param_1 + 0x2b) == '\x01')) {
    iVar1 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x54));
    *(int *)(param_1 + 0xe4) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x860));
    *(int *)(param_1 + 0xe0) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x858));
    *(int *)(param_1 + 0xf0) = iVar1;
    uVar2 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x86c));
    *(uint32_t *)(param_1 + 0xe8) = uVar2;
    uVar2 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x54));
    iVar1 = 0xdc;
  }
  else if ((*(char *)(param_1 + 0x2a) == '\x01') && (*(char *)(param_1 + 0x2b) == '\x01')) {
    iVar1 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x54));
    *(int *)(param_1 + 0xe4) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x860));
    *(int *)(param_1 + 0xe0) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x858));
    *(int *)(param_1 + 0xf0) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x86c));
    *(int *)(param_1 + 0xdc) = iVar1;
    uVar2 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x130));
    iVar1 = 0xe8;
  }
  else {
    iVar1 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x54));
    *(int *)(param_1 + 0xe4) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x860));
    *(int *)(param_1 + 0xe0) = iVar1;
    iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x858));
    *(int *)(param_1 + 0xf0) = iVar1;
    uVar2 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x86c));
    *(uint32_t *)(param_1 + 0xdc) = uVar2;
    uVar2 = align_down_to_32_bytes(param_1,*(uint32_t *)(param_1 + 0x54));
    iVar1 = 0xe8;
  }
  *(uint32_t *)(iVar1 + param_1) = uVar2;
  *(uint32_t *)(param_1 + 0x774) = *(uint32_t *)(param_1 + 0xdc);
  *(uint32_t *)(param_1 + 0x778) = *(uint32_t *)(param_1 + 300);
  *(uint32_t *)(param_1 + 0x77c) = *(uint32_t *)(param_1 + 0x130);
  *(uint32_t *)(param_1 + 0x784) = 1;
  *(uint16_t *)(param_1 + 0x788) = 4;
  *(uint32_t *)(param_1 + 0x780) = 0;
  *(uint32_t *)(param_1 + 0x790) = *(uint32_t *)(param_1 + 0xe0);
  *(uint32_t *)(param_1 + 0x794) = *(uint32_t *)(param_1 + 0x854);
  *(uint32_t *)(param_1 + 0x798) = *(uint32_t *)(param_1 + 0x858);
  *(uint32_t *)(param_1 + 0x7a0) = 1;
  *(uint16_t *)(param_1 + 0x7a4) = 0;
  *(uint32_t *)(param_1 + 0x79c) = 0;
  *(uint32_t *)(param_1 + 0x7ac) = *(uint32_t *)(param_1 + 0xe4);
  *(uint32_t *)(param_1 + 0x7b0) = *(uint32_t *)(param_1 + 0x85c);
  *(uint32_t *)(param_1 + 0x7b4) = *(uint32_t *)(param_1 + 0x860);
  *(uint32_t *)(param_1 + 0x7bc) = 1;
  *(uint16_t *)(param_1 + 0x7c0) = 0;
  *(uint32_t *)(param_1 + 0x7b8) = 0;
  *(uint32_t *)(param_1 + 0x7c8) = *(uint32_t *)(param_1 + 0xe8);
  *(uint32_t *)(param_1 + 0x7cc) = *(uint32_t *)(param_1 + 0x864);
  *(uint32_t *)(param_1 + 2000) = *(uint32_t *)(param_1 + 0x868);
  *(uint32_t *)(param_1 + 0x7d8) = 1;
  *(uint16_t *)(param_1 + 0x7dc) = 4;
  *(uint32_t *)(param_1 + 0x7d4) = 0;
  return;
}

/* @k10d align_down_to_32_bytes @ 0x10512bba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

uint align_down_to_32_bytes(uint32_t param_1,int param_2)

{
  return param_2 + 0x1fU & 0xffffffe0;
}

/* @k10d init_100_byte_struct @ 0x10512bd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Allocates a 100-byte heap block if needed and zeroes it, setting a few fixed fields
 *   (index 4=2, several 16-bit fields=0x100).
 * summary:
 *   Takes a pointer; if NULL, calls heap_alloc(100). On success it clears the first 64
 *   bytes and sets param_1[4]=2, plus 16-bit values 0x100 at offsets 0x4c,0x4e,0x52,0x56
 *   and byte 0 at 0x41/0x61. Called from the constructor of cls_1059e4d0 to initialize a
 *   sub-object. No camera-specific MMIO or subsystem behavior is visible in the code
 *   itself.
 * @end */

void init_100_byte_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)100), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 2;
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
    *(uint8_t *)(param_1 + 0x10) = 0;
    *(uint8_t *)((int)param_1 + 0x41) = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    *(uint16_t *)(param_1 + 0x13) = 0x100;
    *(uint16_t *)((int)param_1 + 0x4e) = 0x100;
    *(uint16_t *)(param_1 + 0x14) = 0x100;
    *(uint16_t *)((int)param_1 + 0x52) = 0x100;
    *(uint16_t *)(param_1 + 0x15) = 0x100;
    *(uint16_t *)((int)param_1 + 0x56) = 0x100;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
    *(uint8_t *)(param_1 + 0x18) = 0;
    *(uint8_t *)((int)param_1 + 0x61) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10512c6e @ 0x10512c6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512c6e(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d zero_initialize_60_byte_object @ 0x10512c86
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Zero-initializes a 60-byte heap object, allocating it first if the input pointer is
 *   NULL.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc for 0x3c (60) bytes. It then writes zero to the
 *   first 13 words (52 bytes) and the bytes at offsets 0x34 and 0x35, leaving the final
 *   byte (offset 0x3b) untouched. The caller is a verified constructor for a 0x8d8-byte
 *   class, suggesting this function initializes a specific 60-byte sub-structure or member
 *   within that larger object.
 * @end */

void zero_initialize_60_byte_object(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x3c), param_1 != (uint32_t *)0x0)) {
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
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    *(uint8_t *)(param_1 + 0xd) = 0;
    *(uint8_t *)((int)param_1 + 0x35) = 0;
    param_1[0xe] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10512ce0 @ 0x10512ce0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512ce0(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d zero_init_36_byte_struct @ 0x10512cf8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Zero-initializes a 36-byte heap-allocated structure, allocating it first if the pointer
 *   is NULL.
 * summary:
 *   The function takes a pointer to a 36-byte (0x24) structure. If the pointer is NULL, it
 *   allocates 0x24 bytes using heap_alloc. If allocation succeeds (or if the input pointer
 *   was non-NULL), it writes zeros to the entire 36-byte block. It is called by the
 *   constructor of cls_1059e4d0 to initialize a newly allocated object.
 * @end */

void zero_init_36_byte_struct(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x24), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint32_t *)(param_1 + 2) = 0;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 6) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
    *(uint32_t *)(param_1 + 10) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
    *(uint32_t *)(param_1 + 0xe) = 0;
    *(uint32_t *)(param_1 + 0x10) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10512d3a @ 0x10512d3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512d3a(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_0x20_byte_object @ 0x10512d52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void init_0x20_byte_object(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x20), param_1 != (uint8_t *)0x0)) {
    *param_1 = 1;
    param_1[1] = 0;
    param_1[2] = 0;
    *(uint16_t *)(param_1 + 4) = 0x40;
    *(uint16_t *)(param_1 + 6) = 0x40;
    *(uint16_t *)(param_1 + 8) = 0;
    *(uint16_t *)(param_1 + 10) = 0;
    *(uint16_t *)(param_1 + 0xc) = 0;
    *(uint16_t *)(param_1 + 0xe) = 0;
    *(uint32_t *)(param_1 + 0x10) = 0;
    *(uint32_t *)(param_1 + 0x14) = 0;
    *(uint32_t *)(param_1 + 0x18) = 0;
    *(uint32_t *)(param_1 + 0x1c) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10512da6 @ 0x10512da6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512da6(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_16_byte_struct @ 0x10512dbe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Initializes a 16-byte structure with four 0x100 values and four zero values.
 * summary:
 *   The function accepts a pointer to a 16-byte structure. If the pointer is NULL, it
 *   allocates 16 bytes using heap_alloc. It then writes the constant 0x100 to the first
 *   four 16-bit fields and 0 to the last four 16-bit fields. It is called by the
 *   constructor of cls_1059e4d0 to initialize a member or sub-object.
 * @end */

void init_16_byte_struct(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x10), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0x100;
    param_1[1] = 0x100;
    param_1[2] = 0x100;
    param_1[3] = 0x100;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10512dfa @ 0x10512dfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512dfa(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_init_0x2050_buffer @ 0x10512e12
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x2050-byte heap buffer and initializes its header fields and two sub-
 *   blocks.
 * summary:
 *   If param_1 is NULL, allocates 0x2050 bytes via heap_alloc. Initializes the first 8
 *   words to 0x100, the next 9 words to 0x2000, and zeroes several trailing fields. Calls
 *   fill_byte_array twice to initialize sub-structures at offsets 0x16 and 0x816. Returns
 *   the pointer to the initialized buffer.
 * @end */

uint16_t * alloc_and_init_0x2050_buffer(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x2050), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0x100;
    param_1[1] = 0x100;
    param_1[2] = 0x100;
    param_1[3] = 0x100;
    param_1[4] = 0x100;
    param_1[5] = 0x100;
    param_1[6] = 0x100;
    param_1[7] = 0x100;
    param_1[8] = 0;
    param_1[9] = 0x2000;
    param_1[10] = 0x2000;
    param_1[0xb] = 0x2000;
    param_1[0xc] = 0x2000;
    param_1[0xd] = 0x2000;
    param_1[0xe] = 0x2000;
    param_1[0xf] = 0x2000;
    param_1[0x10] = 0x2000;
    param_1[0x11] = 0x2000;
    *(uint32_t *)(param_1 + 0x12) = 0;
    *(uint32_t *)(param_1 + 0x14) = 0;
    *(uint32_t *)(param_1 + 0x1016) = 0;
    *(uint32_t *)(param_1 + 0x1018) = 0;
    param_1[0x101a] = 0;
    *(uint32_t *)(param_1 + 0x1024) = 0;
    *(uint8_t *)(param_1 + 0x1026) = 0;
    fill_byte_array(param_1 + 0x16,0,0x400);
    fill_byte_array(param_1 + 0x816,0,0x400);
  }
  return param_1;
}

/* @k10d free_heap_if_flag_set_10512ed0 @ 0x10512ed0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512ed0(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_0x38_byte_struct @ 0x10512ee8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void init_0x38_byte_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x38), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0xffffffff;
    param_1[8] = 0xffffffff;
    *(uint16_t *)(param_1 + 9) = 0;
    param_1[10] = 0xffffffff;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    *(uint8_t *)(param_1 + 0xd) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10512f40 @ 0x10512f40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10512f40(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d zero_init_0x94_byte_struct @ 0x10512f58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void zero_init_0x94_byte_struct(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)0x94), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint32_t *)(param_1 + 2) = 0;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 6) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
    *(uint32_t *)(param_1 + 10) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
    *(uint32_t *)(param_1 + 0xe) = 0;
    *(uint32_t *)(param_1 + 0x10) = 0;
    param_1[0x12] = 0;
    *(uint32_t *)(param_1 + 0x14) = 0;
    *(uint32_t *)(param_1 + 0x16) = 0;
    *(uint32_t *)(param_1 + 0x18) = 0;
    *(uint32_t *)(param_1 + 0x1a) = 0;
    *(uint32_t *)(param_1 + 0x1c) = 0;
    *(uint32_t *)(param_1 + 0x1e) = 0;
    *(uint32_t *)(param_1 + 0x20) = 0;
    *(uint32_t *)(param_1 + 0x22) = 2;
    *(uint32_t *)(param_1 + 0x24) = 0;
    *(uint32_t *)(param_1 + 0x26) = 0;
    *(uint32_t *)(param_1 + 0x28) = 0;
    *(uint32_t *)(param_1 + 0x2a) = 0;
    param_1[0x2c] = 0;
    param_1[0x2d] = 0;
    param_1[0x2e] = 0;
    param_1[0x2f] = 0;
    param_1[0x30] = 0;
    param_1[0x31] = 0;
    param_1[0x32] = 0;
    param_1[0x33] = 0;
    param_1[0x34] = 0;
    param_1[0x35] = 0;
    param_1[0x36] = 0;
    param_1[0x37] = 0;
    *(uint8_t *)(param_1 + 0x38) = 0;
    *(uint8_t *)((int)param_1 + 0x71) = 0;
    *(uint8_t *)(param_1 + 0x39) = 0;
    *(uint8_t *)((int)param_1 + 0x73) = 0;
    *(uint32_t *)(param_1 + 0x3a) = 0;
    *(uint32_t *)(param_1 + 0x3c) = 0;
    *(uint32_t *)(param_1 + 0x3e) = 0;
    *(uint32_t *)(param_1 + 0x40) = 0;
    *(uint32_t *)(param_1 + 0x42) = 0;
    *(uint8_t *)(param_1 + 0x44) = 0;
    *(uint8_t *)((int)param_1 + 0x89) = 0;
    *(uint8_t *)(param_1 + 0x45) = 0;
    *(uint8_t *)((int)param_1 + 0x8b) = 0;
    *(uint8_t *)(param_1 + 0x46) = 0;
    *(uint8_t *)((int)param_1 + 0x8d) = 0;
    *(uint8_t *)(param_1 + 0x47) = 0;
    *(uint8_t *)((int)param_1 + 0x8f) = 0;
    *(uint8_t *)(param_1 + 0x48) = 0;
    *(uint8_t *)((int)param_1 + 0x91) = 1;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10513050 @ 0x10513050
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10513050(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105d5aac_delete @ 0x10513068
 * name: verified (structural evidence: stores vtable 0x105d5aac to *this; heap_free(this) under (param_2 & 1))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5aac (vtable 0x105d5aac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5aac to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5aac_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x105d5aac/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105d5c1c/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_105130aa @ 0x105130aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_105130aa(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x105d5c44/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_105130cc @ 0x105130cc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d5c54 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   the object. This matches the C++ operator delete idiom of storing a vtable before
 *   freeing a heap block.
 * @end */

void store_vtable_and_free_if_flagged_105130cc(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d5c54/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_105130ec @ 0x105130ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105130ec(void)

{
  return 0;
}

/* @k10d return_0_stub_105130f0 @ 0x105130f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105130f0(void)

{
  return 0;
}

/* @k10d return_0_stub_105130f4 @ 0x105130f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105130f4(void)

{
  return 0;
}

/* @k10d return_0_stub_105130f8 @ 0x105130f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105130f8(void)

{
  return 0;
}

/* @k10d return_0_stub_105130fc @ 0x105130fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105130fc(void)

{
  return 0;
}

/* @k10d return_1_stub_10513100 @ 0x10513100
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513100(void)

{
  return 1;
}

/* @k10d return_1_stub_10513104 @ 0x10513104
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513104(void)

{
  return 1;
}

/* @k10d return_1_stub_10513108 @ 0x10513108
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513108(void)

{
  return 1;
}

/* @k10d return_1_stub_1051310c @ 0x1051310c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1051310c(void)

{
  return 1;
}

/* @k10d return_2_stub_10513110 @ 0x10513110
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_2_stub_10513110(void)

{
  return 2;
}

/* @k10d return_0_stub_10513114 @ 0x10513114
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513114(void)

{
  return 0;
}

/* @k10d return_0_stub_10513118 @ 0x10513118
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513118(void)

{
  return 0;
}

/* @k10d return_0_stub_1051311c @ 0x1051311c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051311c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513120 @ 0x10513120
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513120(void)

{
  return 0;
}

/* @k10d return_0_stub_10513124 @ 0x10513124
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513124(void)

{
  return 0;
}

/* @k10d return_0_stub_10513128 @ 0x10513128
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513128(void)

{
  return 0;
}

/* @k10d return_0_stub_1051312c @ 0x1051312c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051312c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513130 @ 0x10513130
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513130(void)

{
  return 0;
}

/* @k10d return_0_stub_10513134 @ 0x10513134
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513134(void)

{
  return 0;
}

/* @k10d return_0_stub_10513138 @ 0x10513138
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513138(void)

{
  return 0;
}

/* @k10d return_1_stub_1051313c @ 0x1051313c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1051313c(void)

{
  return 1;
}

/* @k10d return_0_stub_10513140 @ 0x10513140
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513140(void)

{
  return 0;
}

/* @k10d return_0_stub_10513144 @ 0x10513144
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513144(void)

{
  return 0;
}

/* @k10d return_0_stub_10513148 @ 0x10513148
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513148(void)

{
  return 0;
}

/* @k10d return_0_stub_1051314c @ 0x1051314c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051314c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513150 @ 0x10513150
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513150(void)

{
  return 0;
}

/* @k10d return_0_stub_10513154 @ 0x10513154
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513154(void)

{
  return 0;
}

/* @k10d return_0_stub_10513158 @ 0x10513158
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513158(void)

{
  return 0;
}

/* @k10d return_0_stub_1051315c @ 0x1051315c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051315c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513160 @ 0x10513160
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513160(void)

{
  return 0;
}

/* @k10d return_0_stub_10513164 @ 0x10513164
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513164(void)

{
  return 0;
}

/* @k10d return_0_stub_10513168 @ 0x10513168
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513168(void)

{
  return 0;
}

/* @k10d return_0_stub_1051316c @ 0x1051316c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051316c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513170 @ 0x10513170
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513170(void)

{
  return 0;
}

/* @k10d return_0_stub_10513174 @ 0x10513174
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513174(void)

{
  return 0;
}

/* @k10d return_0_stub_10513178 @ 0x10513178
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513178(void)

{
  return 0;
}

/* @k10d return_0_stub_1051317c @ 0x1051317c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051317c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513180 @ 0x10513180
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513180(void)

{
  return 0;
}

/* @k10d return_1_stub_10513184 @ 0x10513184
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513184(void)

{
  return 1;
}

/* @k10d return_0_stub_10513188 @ 0x10513188
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513188(void)

{
  return 0;
}

/* @k10d return_1_stub_1051318c @ 0x1051318c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1051318c(void)

{
  return 1;
}

/* @k10d return_0_stub_10513190 @ 0x10513190
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513190(void)

{
  return 0;
}

/* @k10d return_0_stub_10513194 @ 0x10513194
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513194(void)

{
  return 0;
}

/* @k10d return_1_stub_10513198 @ 0x10513198
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513198(void)

{
  return 1;
}

/* @k10d return_0_stub_1051319c @ 0x1051319c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051319c(void)

{
  return 0;
}

/* @k10d return_0_stub_105131a0 @ 0x105131a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131a0(void)

{
  return 0;
}

/* @k10d return_0_stub_105131a4 @ 0x105131a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131a4(void)

{
  return 0;
}

/* @k10d return_0_stub_105131a8 @ 0x105131a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131a8(void)

{
  return 0;
}

/* @k10d return_0_stub_105131ac @ 0x105131ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131ac(void)

{
  return 0;
}

/* @k10d return_0_stub_105131b0 @ 0x105131b0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131b0(void)

{
  return 0;
}

/* @k10d return_0_stub_105131b4 @ 0x105131b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131b4(void)

{
  return 0;
}

/* @k10d return_0_stub_105131b8 @ 0x105131b8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131b8(void)

{
  return 0;
}

/* @k10d return_0_stub_105131bc @ 0x105131bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131bc(void)

{
  return 0;
}

/* @k10d return_0_stub_105131c0 @ 0x105131c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131c0(void)

{
  return 0;
}

/* @k10d return_0_stub_105131c4 @ 0x105131c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131c4(void)

{
  return 0;
}

/* @k10d return_0_stub_105131c8 @ 0x105131c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131c8(void)

{
  return 0;
}

/* @k10d return_0_stub_105131cc @ 0x105131cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131cc(void)

{
  return 0;
}

/* @k10d return_0_stub_105131d0 @ 0x105131d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131d0(void)

{
  return 0;
}

/* @k10d return_0_stub_105131d4 @ 0x105131d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131d4(void)

{
  return 0;
}

/* @k10d return_0_stub_105131d8 @ 0x105131d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131d8(void)

{
  return 0;
}

/* @k10d return_0_stub_105131dc @ 0x105131dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131dc(void)

{
  return 0;
}

/* @k10d return_0_stub_105131e0 @ 0x105131e0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131e0(void)

{
  return 0;
}

/* @k10d return_0_stub_105131e4 @ 0x105131e4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131e4(void)

{
  return 0;
}

/* @k10d return_0_stub_105131e8 @ 0x105131e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131e8(void)

{
  return 0;
}

/* @k10d return_0_stub_105131ec @ 0x105131ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131ec(void)

{
  return 0;
}

/* @k10d return_0_stub_105131f0 @ 0x105131f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131f0(void)

{
  return 0;
}

/* @k10d return_0_stub_105131f4 @ 0x105131f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131f4(void)

{
  return 0;
}

/* @k10d return_0_stub_105131f8 @ 0x105131f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131f8(void)

{
  return 0;
}

/* @k10d return_0_stub_105131fc @ 0x105131fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_105131fc(void)

{
  return 0;
}

/* @k10d return_0_stub_10513200 @ 0x10513200
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513200(void)

{
  return 0;
}

/* @k10d return_1_stub_10513204 @ 0x10513204
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513204(void)

{
  return 1;
}

/* @k10d return_0_stub_10513208 @ 0x10513208
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513208(void)

{
  return 0;
}

/* @k10d return_0_stub_1051320c @ 0x1051320c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051320c(void)

{
  return 0;
}

/* @k10d return_0_stub_10513210 @ 0x10513210
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513210(void)

{
  return 0;
}

/* @k10d return_0_stub_10513214 @ 0x10513214
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513214(void)

{
  return 0;
}

/* @k10d return_0_stub_10513218 @ 0x10513218
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513218(void)

{
  return 0;
}

/* @k10d return_0_stub_1051321c @ 0x1051321c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1051321c(void)

{
  return 0;
}

/* @k10d return_1_stub_10513220 @ 0x10513220
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10513220(void)

{
  return 1;
}

/* @k10d return_0_stub_10513224 @ 0x10513224
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513224(void)

{
  return 0;
}

/* @k10d return_0_stub_10513228 @ 0x10513228
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after store_vtable_and_free_if_flagged_105130cc 0x105130cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10513228(void)

{
  return 0;
}

/* @k10d allocate_and_init_seven_entry_array @ 0x1051322c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int allocate_and_init_seven_entry_array(void *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x161d4), param_1 != 0)) {
    get_lens_fw_update_status((void *)param_1, 0x28, 0x8d8, (vec_ctor_fn)cls_1059e4d0_new);
    *(uint32_t *)((int)param_1 + 0x161c0) = 0;
    *(uint32_t *)((int)param_1 + 0x161c4) = 0;
    *(uint32_t *)((int)param_1 + 0x161c8) = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)((int)param_1 + 0x161cc)));
    rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)((int)param_1 + 0x161cc)), 1, 0x1f);
    iVar2 = 0;
    iVar3 = 7;
    iVar1 = 0;
    do {
      *(int *)((int)param_1 + iVar1 + 4) = iVar2;
      *(int *)((int)param_1 + iVar1 + 0x8dc) = iVar2 + 1;
      *(int *)((int)param_1 + iVar1 + 0x11b4) = iVar2 + 2;
      *(int *)((int)param_1 + iVar1 + 0x1a8c) = iVar2 + 3;
      *(int *)((int)param_1 + iVar1 + 0x2364) = iVar2 + 4;
      iVar2 = iVar2 + 5;
      iVar1 = iVar1 + 0x2c38;
      iVar3 = iVar3 + -1;
    } while (-1 < iVar3);
  }
  return (int)param_1;
}

/* @k10d destroy_member_and_free_object @ 0x105132dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Destroys a nested object member at a fixed offset and frees the owning heap block when
 *   the flag bit is set.
 * summary:
 *   Called as virtual slot 4 of cls_105d6450 and from its deleting destructor. It invokes
 *   virtual slot 1 of cls_105a2be0 on the member at param_1+0x161cc, clears two stack
 *   words, calls lens_fw_update_teardown, and then calls heap_free(param_1) if param_2 bit
 *   0 is set. The behavior matches a C++ member-destruction step in a deleting destructor.
 * @end */

void destroy_member_and_free_object(int param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_14[2];
  
  puVar1 = (uint32_t *)auStack_14;
  if (param_1 != 0) {
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((char *)(param_1 + 0x161cc)), 2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)param_1,0x28,0x8d8,(void *)destroy_ui_screen_object,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d link_object_into_list_1051332e @ 0x1051332e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void link_object_into_list_1051332e(int param_1,int param_2)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  if (*(int *)(param_2 + 0x1c) == 1) {
    *(int *)(param_1 + 0x161c8) = param_2;
  }
  *(uint32_t *)(param_2 + 0x1c) = 2;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return;
}

/* @k10d collect_active_entries @ 0x1051336a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int collect_active_entries(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_18;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  uStack_18 = 0;
  iVar2 = 0;
  iVar3 = 0;
  do {
    iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
    if (*(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 2) {
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
      *(uint32_t *)(iVar1 * 0x8d8 + param_1 + 0x1c) = 3;
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
      *(int *)(param_2 + iVar3) = iVar1 * 0x8d8 + param_1;
      iVar3 = iVar3 + 4;
      uStack_18 = uStack_18 + 1;
      if ((param_3 + -1) * 4 <= iVar3) break;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x28);
  *(uint32_t *)(param_2 + uStack_18 * 4) = 0;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return uStack_18;
}

/* @k10d alloc_first_ring_entry @ 0x10513404
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Allocates the first entry in a ring buffer structure if the count is zero, updating the
 *   head pointer.
 * summary:
 *   The function locks a mutex at param_1+0x161cc. It calculates the base address of a ring
 *   buffer using a count at param_1+0x161c4 and a stride of 0x8d8. If the buffer's status
 *   field (offset 0x1c) is zero, it sets it to 1, stores param_2 in the first slot, and
 *   updates the count via clamp_index_to_range_10513b14. It then unlocks the mutex and
 *   returns a pointer to the allocated entry or NULL.
 * @end */

uint32_t * alloc_first_ring_entry(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar1 = *(int *)(param_1 + 0x161c4) * 0x8d8 + param_1;
  puVar3 = (uint32_t *)0x0;
  if (*(int *)(iVar1 + 0x1c) == 0) {
    *(uint32_t *)(iVar1 + 0x1c) = 1;
    puVar3 = (uint32_t *)(*(int *)(param_1 + 0x161c4) * 0x8d8 + param_1);
    *puVar3 = param_2;
    uVar2 = clamp_index_to_range_10513b14(param_1,*(uint32_t *)(param_1 + 0x161c4));
    *(uint32_t *)(param_1 + 0x161c4) = uVar2;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return puVar3;
}

/* @k10d allocate_entry_in_fixed_pool @ 0x10513468
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Finds the first free slot in a 40-entry array and initializes it with a given value.
 * summary:
 *   The function iterates through up to 0x28 (40) entries in a structure at param_1. It
 *   uses clamp_index_to_range_10513af8 to access entry fields, checking if the status field
 *   (offset 0x1c) is 0. If a free slot is found, it sets the status to 1, writes param_2 to
 *   the entry's base address, and updates a counter at param_1 + 0x161c4 if the index
 *   matches the current count. It wraps the operation with calls to
 *   call_kernel_with_short_id and check_kernel_call_success_10459d88, likely for locking or
 *   synchronization.
 * @end */

uint32_t * allocate_entry_in_fixed_pool(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t *puVar4;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  puVar4 = (uint32_t *)0x0;
  iVar3 = 0;
  do {
    iVar1 = clamp_index_to_range_10513af8(param_1,iVar3);
    if (*(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 0) {
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar3);
      *(uint32_t *)(iVar1 * 0x8d8 + param_1 + 0x1c) = 1;
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar3);
      puVar4 = (uint32_t *)(iVar1 * 0x8d8 + param_1);
      *puVar4 = param_2;
      iVar3 = clamp_index_to_range_10513af8(param_1,iVar3);
      if (iVar3 == *(int *)(param_1 + 0x161c4)) {
        uVar2 = clamp_index_to_range_10513b14(param_1, *(int *)(param_1 + 0x161c4));
        *(uint32_t *)(param_1 + 0x161c4) = uVar2;
      }
      break;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x28);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return puVar4;
}

/* @k10d remove_node_from_list @ 0x105134fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Removes a node from a doubly-linked list and coalesces adjacent free nodes.
 * summary:
 *   The function acquires a lock (call_kernel_with_short_id) on a structure at
 *   param_1+0x161cc. It unlinks param_2 from the list if it is the head, calls
 *   test_mode_state_init on the node, and clears a field at offset 0x1c (likely a 'free' or
 *   'valid' flag). It then walks the list using clamp_index_to_range_10513b14 (next) and
 *   clamp_index_to_range_10513b22 (prev) to find adjacent nodes with the same flag value
 *   (0) and merges them by updating the list pointers. Finally, it releases the lock
 *   (check_kernel_call_success_10459d88). The stride 0x8d8 suggests a large object size for
 *   the list elements.
 * @end */

void remove_node_from_list(int param_1,uint32_t *param_2)

{
  int iVar1;
  int iVar2;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  if (param_2 == *(uint32_t **)(param_1 + 0x161c8)) {
    *(uint32_t *)(param_1 + 0x161c8) = 0;
  }
  test_mode_state_init(param_2);
  param_2[7] = 0;
  iVar1 = *(int *)(param_1 + 0x161c0);
  iVar2 = *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c);
  while (iVar2 == 0) {
    iVar1 = clamp_index_to_range_10513b14(param_1,iVar1);
    *(int *)(param_1 + 0x161c0) = iVar1;
    if (iVar1 == *(int *)(param_1 + 0x161c4)) break;
    iVar2 = *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c);
  }
  iVar1 = clamp_index_to_range_10513b22(param_1,*(int *)(param_1 + 0x161c4));
  iVar2 = *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c);
  while (iVar2 == 0) {
    *(int *)(param_1 + 0x161c4) = iVar1;
    iVar1 = clamp_index_to_range_10513b22(param_1,iVar1);
    if (*(int *)(param_1 + 0x161c0) == *(int *)(param_1 + 0x161c4)) break;
    iVar2 = *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return;
}

/* @k10d set_param2_offset_1c_to_four @ 0x105135dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Calls two helpers on a param_1 sub-object and writes the constant 4 to param_2+0x1c.
 * summary:
 *   The function invokes call_kernel_with_short_id and check_kernel_call_success_10459d88
 *   with a pointer to param_1+0x161cc, then stores the value 4 at offset 0x1c of the
 *   param_2 structure. The specific roles of the two callees and the meaning of the stored
 *   value are not determinable from the provided pseudocode and unknown callee names.
 * @end */

void set_param2_offset_1c_to_four(int param_1,void *param_2)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  *(uint32_t *)((int)param_2 + 0x1c) = 4;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return;
}

/* @k10d FUN_10513608 @ 0x10513608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 80 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after set_param2_offset_1c_to_four 0x105135dc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10513608(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 7;
  iVar2 = 0;
  iVar1 = 0;
  do {
    *(int *)(iVar2 + param_2) = param_1 + iVar1;
    *(int *)(iVar2 + 4 + param_2) = param_1 + iVar1 + 0x8d8;
    *(int *)(iVar2 + 8 + param_2) = param_1 + iVar1 + 0x11b0;
    *(int *)(iVar2 + 0xc + param_2) = param_1 + iVar1 + 0x1a88;
    *(int *)(param_2 + iVar2 + 0x10) = param_1 + iVar1 + 0x2360;
    iVar1 = iVar1 + 0x2c38;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 0x14;
  } while (-1 < iVar3);
  return;
}

/* @k10d count_seven_entries_with_value_two @ 0x10513658
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int count_seven_entries_with_value_two(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar2 = 7;
  iVar1 = 0;
  do {
    if (*(int *)(param_1 + iVar1 + 0x1c) == 2) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x8f4) == 2) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x11cc) == 2) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x1aa4) == 2) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x237c) == 2) {
      iVar3 = iVar3 + 1;
    }
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x2c38;
  } while (-1 < iVar2);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return iVar3;
}

/* @k10d count_active_entries_in_seven_slots_105136e0 @ 0x105136e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int count_active_entries_in_seven_slots_105136e0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar3 = 7;
  iVar1 = 0;
  do {
    iVar2 = *(int *)(param_1 + iVar1 + 0x1c);
    if ((iVar2 == 2) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x8f4);
    if ((iVar2 == 2) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x11cc);
    if ((iVar2 == 2) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x1aa4);
    if ((iVar2 == 2) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x237c);
    if ((iVar2 == 2) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 0x2c38;
  } while (-1 < iVar3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return iVar4;
}

/* @k10d collect_matching_entries_1051377c @ 0x1051377c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Iterates 40 items, filtering those with status 2 or 3, and writes their pointers to an
 *   output array.
 * summary:
 *   The function calls call_kernel_with_short_id on a sub-object at offset 0x161cc, likely
 *   to lock or prepare the data structure. It loops 40 times (0x28), using
 *   clamp_index_to_range_10513af8 to retrieve an index for each iteration. It checks if the
 *   integer at offset 0x1c of the item (calculated as index * 0x8d8 + base) is 2 or 3. If
 *   so, it stores the item's base address in the output buffer (param_2) and increments a
 *   count. The loop terminates early if the count reaches param_3. Finally, it null-
 *   terminates the output array and calls check_kernel_call_success_10459d88, likely to
 *   unlock or finalize the structure.
 * @end */

void collect_matching_entries_1051377c(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_18;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  uStack_18 = 0;
  iVar2 = 0;
  iVar3 = 0;
  do {
    iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
    if ((*(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 2) ||
       (iVar1 = clamp_index_to_range_10513af8(param_1,iVar2), *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 3)) {
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
      *(int *)(param_2 + iVar3) = iVar1 * 0x8d8 + param_1;
      iVar3 = iVar3 + 4;
      uStack_18 = uStack_18 + 1;
      if ((param_3 + -1) * 4 <= iVar3) break;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x28);
  *(uint32_t *)(param_2 + uStack_18 * 4) = 0;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return;
}

/* @k10d count_entries_with_value_four @ 0x10513816
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Counts how many of 35 fields at fixed offsets within 7 records equal the value 4.
 * summary:
 *   The function iterates over 7 records, each 0x2c38 bytes apart, starting at param_1. For
 *   each record it checks five specific offsets (0x1c, 0x8f4, 0x11cc, 0x1aa4, 0x237c) and
 *   increments a counter if the 32-bit value at that offset is 4. It calls
 *   call_kernel_with_short_id and check_kernel_call_success_10459d88 on a pointer at
 *   param_1 + 0x161cc before and after the loop, respectively. The total count is returned
 *   in r4.
 * @end */

int count_entries_with_value_four(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar2 = 7;
  iVar1 = 0;
  do {
    if (*(int *)(param_1 + iVar1 + 0x1c) == 4) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x8f4) == 4) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x11cc) == 4) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x1aa4) == 4) {
      iVar3 = iVar3 + 1;
    }
    if (*(int *)(param_1 + iVar1 + 0x237c) == 4) {
      iVar3 = iVar3 + 1;
    }
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x2c38;
  } while (-1 < iVar2);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return iVar3;
}

/* @k10d collect_matching_entries_1051389e @ 0x1051389e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Iterates 40 entries, copying pointers to those with a status value of 4 into an output
 *   array until the limit is reached.
 * summary:
 *   The function calls call_kernel_with_short_id on a sub-object at offset 0x161cc, likely
 *   to lock or prepare the data. It loops 0x28 (40) times, using
 *   clamp_index_to_range_10513af8 to retrieve an index for each iteration. If the entry at
 *   that index has a value of 4 at offset 0x1c, the function calculates the base address of
 *   the entry (index * 0x8d8 + param_1) and stores it in param_2. It stops early if param_3
 *   entries have been collected. Finally, it null-terminates the output array and calls
 *   check_kernel_call_success_10459d88, likely to unlock or finalize the sub-object.
 * @end */

void collect_matching_entries_1051389e(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_18;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  uStack_18 = 0;
  iVar2 = 0;
  iVar3 = 0;
  do {
    iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
    if (*(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 4) {
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
      *(int *)(param_2 + iVar3) = iVar1 * 0x8d8 + param_1;
      iVar3 = iVar3 + 4;
      uStack_18 = uStack_18 + 1;
      if ((param_3 + -1) * 4 <= iVar3) break;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x28);
  *(uint32_t *)(param_2 + uStack_18 * 4) = 0;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return;
}

/* @k10d count_active_entries_in_seven_slots_10513924 @ 0x10513924
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int count_active_entries_in_seven_slots_10513924(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar3 = 7;
  iVar1 = 0;
  do {
    iVar2 = *(int *)(param_1 + iVar1 + 0x1c);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x8f4);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x11cc);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x1aa4);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar2 = *(int *)(param_1 + iVar1 + 0x237c);
    if (((iVar2 == 4) || (iVar2 == 2)) || (iVar2 == 3)) {
      iVar4 = iVar4 + 1;
    }
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 0x2c38;
  } while (-1 < iVar3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return iVar4;
}

/* @k10d collect_matching_entries_105139d4 @ 0x105139d4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Iterates 40 items, filtering by a status field value of 2, 3, or 4, and stores pointers
 *   to matching items in an output array.
 * summary:
 *   The function calls call_kernel_with_short_id on a sub-object at offset 0x161cc of
 *   param_1, likely to lock or prepare the data structure. It then loops 40 times (0x28),
 *   using clamp_index_to_range_10513af8 to retrieve an index for each iteration. It checks
 *   an integer field at offset 0x1c of the item (calculated as index * 0x8d8 + base) to see
 *   if it equals 2, 3, or 4. If it matches, the pointer to the item is written to the
 *   output array (param_2), and the count is incremented. The loop stops early if the
 *   maximum count (param_3) is reached. Finally, it writes a null terminator to the output
 *   array and calls check_kernel_call_success_10459d88, likely to unlock or finalize the
 *   structure.
 * @end */

void collect_matching_entries_105139d4(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_18;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  uStack_18 = 0;
  iVar2 = 0;
  iVar3 = 0;
  do {
    iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
    if (((*(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 4) ||
        (iVar1 = clamp_index_to_range_10513af8(param_1,iVar2), *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 2)) ||
       (iVar1 = clamp_index_to_range_10513af8(param_1,iVar2), *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) == 3)) {
      iVar1 = clamp_index_to_range_10513af8(param_1,iVar2);
      *(int *)(param_2 + iVar3) = iVar1 * 0x8d8 + param_1;
      iVar3 = iVar3 + 4;
      uStack_18 = uStack_18 + 1;
      if ((param_3 + -1) * 4 <= iVar3) break;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x28);
  *(uint32_t *)(param_2 + uStack_18 * 4) = 0;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  return;
}

/* @k10d find_entry_with_status_two_or_three @ 0x10513a82
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Scans up to 40 array entries for one whose status field equals 2 or 3, returning the
 *   index or 0.
 * summary:
 *   Calls call_kernel_with_short_id on a pointer derived from param_1, then loops iVar2
 *   from 0 to 39. For each index it calls clamp_index_to_range_10513af8(param_1, iVar2) to
 *   get an entry index, then reads the int at (entry_index * 0x8d8 + param_1 + 0x1c) and
 *   checks if it is 2 or 3. If found, it calls check_kernel_call_success_10459d88 on the
 *   same derived pointer and returns the loop counter iVar2. If no match is found after 40
 *   iterations, it also calls check_kernel_call_success_10459d88 and returns 0. The 0x8d8
 *   stride suggests a large struct array.
 * @end */

int find_entry_with_status_two_or_three(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
  iVar2 = 0;
  while ((iVar1 = clamp_index_to_range_10513af8(param_1,iVar2), *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) != 2 &&
         (iVar1 = clamp_index_to_range_10513af8(param_1,iVar2), *(int *)(iVar1 * 0x8d8 + param_1 + 0x1c) != 3))) {
    iVar2 = iVar2 + 1;
    if (0x27 < iVar2) {
LAB_10513ae4:
      rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x161cc)));
      return iVar3;
    }
  }
  iVar2 = clamp_index_to_range_10513af8(param_1,iVar2);
  iVar3 = iVar2 * 0x8d8 + param_1;
  goto LAB_10513ae4;
}

/* @k10d clamp_index_to_range_10513af8 @ 0x10513af8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int clamp_index_to_range_10513af8(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = -1;
  if ((param_2 < 0x28) && (iVar1 = *(int *)(param_1 + 0x161c0) + param_2, 0x27 < iVar1)) {
    iVar1 = iVar1 + -0x28;
  }
  return iVar1;
}

/* @k10d clamp_index_to_range_10513b14 @ 0x10513b14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int clamp_index_to_range_10513b14(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 + 1;
  if (0x27 < iVar1) {
    iVar1 = param_2 + -0x27;
  }
  return iVar1;
}

/* @k10d clamp_index_to_range_10513b22 @ 0x10513b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

int clamp_index_to_range_10513b22(uint32_t param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 + -1;
  if (iVar1 < 0) {
    iVar1 = 0x27;
  }
  return iVar1;
}

/* @k10d init_0x142_byte_buffer @ 0x10513b58
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 0x142-byte buffer if param_1 is NULL, then zeroes 16 two-byte fields
 *   at offsets 0x00-0x0e and 0xa0-0xae and sets the word at 0x140 to 1.
 * summary:
 *   Takes a pointer; if it is NULL it calls heap_alloc(0x142) and uses the returned pointer
 *   (otherwise uses the passed pointer). It writes 1 to the 16-bit field at offset 0x140,
 *   then loops 15 times (iVar2=0xf) clearing 15 pairs of 16-bit words at offsets 0x00..0x0e
 *   and 0xa0..0xae (10-byte stride). No other callees; no MMIO or camera-subsystem behavior
 *   is visible, so the role is a generic object/buffer initializer.
 * @end */

void init_0x142_byte_buffer(void *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x142), param_1 != 0)) {
    *(uint16_t *)((int)param_1 + 0x140) = 1;
    iVar2 = 0xf;
    iVar1 = 0;
    do {
      *(uint16_t *)(iVar1 + (int)param_1) = 0;
      *(uint16_t *)((int)param_1 + iVar1 + 0xa0) = 0;
      *(uint16_t *)(iVar1 + 2 + (int)param_1) = 0;
      *(uint16_t *)((int)param_1 + iVar1 + 0xa2) = 0;
      *(uint16_t *)(iVar1 + 4 + (int)param_1) = 0;
      *(uint16_t *)((int)param_1 + iVar1 + 0xa4) = 0;
      *(uint16_t *)(iVar1 + 6 + (int)param_1) = 0;
      *(uint16_t *)((int)param_1 + iVar1 + 0xa6) = 0;
      *(uint16_t *)(iVar1 + 8 + (int)param_1) = 0;
      *(uint16_t *)((int)param_1 + iVar1 + 0xa8) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 10;
    } while (-1 < iVar2);
  }
  return;
}

/* @k10d free_heap_if_flag_set_10513bb2 @ 0x10513bb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10513bb2(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d write_two_words_to_struct_10513bca @ 0x10513bca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void write_two_words_to_struct_10513bca(uint16_t *base,int idx,uint16_t lo_half,uint16_t hi_half)

{
  base[idx] = lo_half;
  base[idx + 0x50] = hi_half;
  return;
}

/* @k10d init_28_byte_struct @ 0x10513bd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void init_28_byte_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x1c), param_1 != (uint32_t *)0x0)) {
    *param_1 = 1;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    *(uint16_t *)(param_1 + 4) = 0;
    *(uint16_t *)((int)param_1 + 0x12) = 0;
    *(uint16_t *)(param_1 + 5) = 0;
    *(uint16_t *)((int)param_1 + 0x16) = 0;
    *(uint16_t *)(param_1 + 6) = 0;
  }
  return;
}

/* @k10d free_heap_if_flagged_10513c18 @ 0x10513c18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_10513c18(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d624c_new @ 0x10513c30
 * name: verified (structural evidence: heap_alloc(0x358) when NULL; stores vtable 0x105d624c; returns param_1)
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d624c (vtable 0x105d624c, 0x358 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x358) when NULL; stores vtable 0x105d624c; returns param_1
 * @end */

uint32_t * cls_105d624c_new(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x358), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(param_1 + 2)));
    irq_source_slot_new((IrqSourceSlot *)(param_1 + 3));
    rtos_task_new((RtosTask *)(param_1 + 5));
    rtos_cyclic_new((RtosCyclic *)(param_1 + 10));
    *param_1 = 0x105d624c/*ROM*/;
    param_1[1] = 0x105d62a4/*ROM*/;
    param_1[2] = 0x105d62bc/*ROM*/;
    param_1[3] = 0x105d62dc/*ROM*/;
    param_1[9] = 0x105d6304/*ROM*/;
    param_1[0xc] = 0x105d631c/*ROM*/;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
    param_1[0x18] = 0;
    param_1[0x19] = 0;
    param_1[0x1a] = 0;
    param_1[0x1b] = 0;
    *(uint8_t *)(param_1 + 0x1c) = 1;
    param_1[0x1d] = 0;
    get_lens_fw_update_status((char *)param_1 + 0x78, 0xa, 0xc, (vec_ctor_fn)alloc_and_zero_small_struct_10516a66);
    param_1[0x3c] = 0;
    param_1[0x3d] = 0;
    get_lens_fw_update_status((char *)param_1 + 0xf8, 0xa, 0xc, (vec_ctor_fn)alloc_and_zero_small_struct_10516a66);
    param_1[0x5c] = 0;
    param_1[0x5d] = 0;
    get_lens_fw_update_status((char *)param_1 + 0x178, 0xa, 0xc, (vec_ctor_fn)alloc_and_zero_small_struct_10516a66);
    param_1[0x7c] = 0;
    param_1[0x7d] = 0;
    param_1[0xa6] = 0;
    *(uint8_t *)(param_1 + 0xa7) = 0;
    *(uint8_t *)((int)param_1 + 0x29d) = 0;
    *(uint8_t *)((int)param_1 + 0x29e) = 0;
    *(uint8_t *)((int)param_1 + 0x29f) = 1;
    param_1[0xa8] = 0;
    param_1[0xa9] = 0;
    param_1[0xaa] = 0;
    param_1[0xab] = 0;
    param_1[0xac] = 0;
    param_1[0xad] = 0;
    *(uint8_t *)(param_1 + 0xae) = 0;
    param_1[0xaf] = 0;
    *(uint8_t *)(param_1 + 0xb0) = 0;
    *(uint8_t *)((int)param_1 + 0x2c1) = 0;
    param_1[0xb1] = 0;
    initialize_lens_update_object(param_1 + 0xb2,0x20);
    init_28_byte_struct(param_1 + 0xba);
    init_28_byte_struct(param_1 + 0xc1);
    zero_initialize_struct_fields(param_1 + 0xae);
    param_1[200] = 250000;
    param_1[0xc9] = 0;
    param_1[0xce] = (uintptr_t)(&DAT_1059e4d0/*ROM*/);
    param_1[0xca] = 0;
    param_1[0xcb] = 0;
    param_1[0xcc] = 0;
    param_1[0xcd] = 0;
    param_1[0xcf] = 0;
    param_1[0xd0] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(param_1 + 0xd1)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0xd3)));
    *(uint8_t *)(param_1 + 0xd5) = 0;
    *(uint8_t *)((int)param_1 + 0x355) = 0;
    iVar2 = 7;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)param_1 + iVar1 + 0x1f8) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x1fc) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x200) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x204) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x208) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x14;
    } while (-1 < iVar2);
  }
  return param_1;
}

/* @k10d cls_105d624c_delete @ 0x10513e8c
 * name: verified (structural evidence: stores vtable 0x105d624c to *this; heap_free(this) under (param_2 & 1))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d624c (vtable 0x105d624c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d624c to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Instruction at (ram,0x10513ea0) overlaps instruction at (ram,0x10513e9e)
    */
/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

void cls_105d624c_delete(cls_105d624c *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_1c[2];
  
  puVar1 = (uint32_t *)auStack_1c;
  if (param_1 != (cls_105d624c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d624c/*ROM*/);
    param_1->field_0x4 = 0x105d62a4/*ROM*/;
    param_1->field_0x8 = 0x105d62bc/*ROM*/;
    ((uint32_t *)&(param_1->field_0xc))[0] = (uint32_t)((void *)0x105d62dc/*ROM*/);
    param_1->field_0x24 = 0x105d6304/*ROM*/;
    param_1->field_0x30 = 0x105d631c/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x34c), 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x344, 2);
    virtual_destructor_free_10428222(&param_1->field_0x328,2);
    free_heap_if_flagged_10513c18(&param_1->field_0x304,2);
    free_heap_if_flagged_10513c18(&param_1->field_0x2e8,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x178),0xa,0xc,(void *)free_heap_if_flag_set_10516a8c,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0xf8),0xa,0xc,(void *)free_heap_if_flag_set_10516a8c,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x78),0xa,0xc,(void *)free_heap_if_flag_set_10516a8c,0);
    rtos_cyclic_delete((RtosCyclic *)(&param_1->field_0x28),0);
    rtos_task_delete((RtosTask *)(&((uint32_t *)&(param_1->field_0xc))[2]),0);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0xc,0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
