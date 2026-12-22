#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_dispatch_139.h"
#include "cpucom_channel_base.h"

/* @k10d invoke_virtual_two_byte_write @ 0x10463cfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */

void invoke_virtual_two_byte_write(int *param_1,uint param_2)

{
  (((vtbl_entry*)(*param_1))[9].fn)
            ((int)((vtbl_entry*)(*param_1))[9].adj + (int)param_1,0,(int)param_2 >> 8 & 0xff,0xff);
  (((vtbl_entry*)(*param_1))[9].fn)
            ((int)((vtbl_entry*)(*param_1))[9].adj + (int)param_1,1,param_2 & 0xff,0xff);
  return;
}

/* @k10d override_parent_slot2 @ 0x10463c06
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls the parent class virtual method slot 2 on the object and returns 1.
 * summary:
 *   This is virtual slot 2 of cls_105a776c, which derives from cls_105a7bf0. It forwards
 *   the call to the parent's slot 2 (cpucom_ch_base_init) and returns a constant 1. No
 *   other side effects or camera-specific behavior are visible in the pseudocode.
 * @end */

uint32_t override_parent_slot2(void *param_1)

{
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(param_1));
  return 1;
}

/* @k10d read_field_from_object @ 0x10463c88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */

uint read_field_from_object(int *param_1,int param_2)

{
  ushort uVar3;
  short sVar4;
  int iVar1;
  uint uVar2;
  
  if (param_2 == 0xf) {
    uVar3 = (((vtbl_entry*)(*param_1))[11].fn)((int)((vtbl_entry*)(*param_1))[11].adj + (int)param_1,1,0xff);
    sVar4 = (((vtbl_entry*)(*param_1))[11].fn)((int)((vtbl_entry*)(*param_1))[11].adj + (int)param_1,0,0xff);
    uVar3 = cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(param_1), uVar3, sVar4);
    uVar2 = (uint)uVar3;
  }
  else {
    param_2 = param_2 * 8;
    iVar1 = (((vtbl_entry*)(*param_1))[11].fn)
                      ((int)((vtbl_entry*)(*param_1))[11].adj + (int)param_1,
                       *(uint *)(DAT_105a76ec/*ROM*/ + param_2) & 0xff,DAT_105a76f0[param_2]);
    uVar2 = iVar1 >> (DAT_105a76f1[param_2] & 0x1f);
  }
  return uVar2;
}

/* @k10d read_two_virtual_values_and_combine @ 0x10463d3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */

uint read_two_virtual_values_and_combine(int *param_1)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = (((vtbl_entry*)(*param_1))[11].fn)((int)((vtbl_entry*)(*param_1))[11].adj + (int)param_1,1,0xff);
  sVar2 = (((vtbl_entry*)(*param_1))[11].fn)((int)((vtbl_entry*)(*param_1))[11].adj + (int)param_1,0,0xff);
  uVar1 = cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(param_1), uVar1, sVar2);
  return (uint)uVar1;
}

/* @k10d write_byte_to_virtual_object @ 0x10463c16
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Writes a byte to a virtual object via a vtable call, using a lookup table for
 *   channel/shift/mask or a special 0xf case.
 * summary:
 *   The function performs a virtual call on the object pointed to by param_1 using the
 *   vtable entry at offset 0x4c. If param_2 is 0xf, it makes two calls with high and low
 *   bytes of param_3. Otherwise, it uses param_2 as an index into lookup tables at
 *   0x105a76ec, 0x105a76f0, and 0x105a76f1 to determine the channel, shift amount, and mask
 *   for the byte being written. No specific camera subsystem is identifiable from the code
 *   alone.
 * @end */

void write_byte_to_virtual_object(int *param_1,int param_2,uint param_3)

{
  if (param_2 == 0xf) {
    (((vtbl_entry*)(*param_1))[9].fn)
              ((int)((vtbl_entry*)(*param_1))[9].adj + (int)param_1,0,(int)param_3 >> 8 & 0xff,0xff);
    (((vtbl_entry*)(*param_1))[9].fn)
              ((int)((vtbl_entry*)(*param_1))[9].adj + (int)param_1,1,param_3 & 0xff,0xff);
  }
  else {
    param_2 = param_2 * 8;
    (((vtbl_entry*)(*param_1))[9].fn)
              ((int)((vtbl_entry*)(*param_1))[9].adj + (int)param_1,
               *(uint *)(DAT_105a76ec/*ROM*/ + param_2) & 0xff,
               param_3 << (DAT_105a76f1[param_2] & 0x1f) & 0xff,DAT_105a76f0[param_2]);
  }
  return;
}
