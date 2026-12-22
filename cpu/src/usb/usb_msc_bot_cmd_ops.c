/* UsbMscBotCmdOps (6 flat C USB MSC BOT command dispatcher helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_bot_cmd_ops.h"

/* @k10d usbot_invoke_virtual_update_callback @ 0x1053621c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored in the struct, passing data prepared by a
 *   helper function.
 * summary:
 *   The function retrieves an object pointer from param_1+0xc and calls its virtual method
 *   at offset usbot_0xc(slot 1). Before the call, it invokes copy_sysparam_record with a pointer
 *   from param_1+0x10 to populate stack variables, which are then passed as arguments to
 *   the virtual call. The module context suggests this is part of the lens firmware update
 *   process, likely triggering a specific update step or status notification.
 * @end */
#include "sys_param_mgr.h"

void usbot_invoke_virtual_update_callback(int param_1)

{
  int iVar1;
  uint32_t auStack_18[2];
  
  copy_sysparam_record(&auStack_18[0],*(uint32_t **)(param_1 + 0x10));
  iVar1 = **(int **)(param_1 + 0xc);
  (((vtbl_entry*)(iVar1))[1].fn)
            ((int)*(int **)(param_1 + 0xc) + (int)*(short *)(iVar1 + 8),auStack_18[0],auStack_18[1],0);
  return;
}

/* @k10d usbot_select_lens_fw_update_entry @ 0x10536256
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Selects a firmware update entry from a table based on index bounds and calls a handler
 *   with the selected data.
 * summary:
 *   The function calls parse_usb_sysparam_record to retrieve data into a stack buffer, then
 *   uses usbot_find_byte_in_buffer_105363a6 to get an index. It checks if this index and a second
 *   usbot_value(uStack_34) are within bounds defined by param_1[5] and param_1[0xb]. If valid,
 *   it fetches entries from tables pointed to by param_1[7] and param_1[10]; otherwise, it
 *   uses fallback values from param_1[8] or param_1[9]. Finally, it calls
 *   init_object_with_buffer_and_callback_104af018 with the selected entry and other
 *   parameters from the object.
 * @end */
#include "sys_param_mgr.h"
#include "scsi_cdb_base.h"

int usbot_select_lens_fw_update_entry(uint32_t *param_1,int param_2)

{
  byte bVar2;
  int iVar1;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t *puVar5;
  uint8_t local_54 [8];
  /* stock frame offsets 0x38..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_38[4];
    uint uStack_34;
    int iStack_30;
    uint8_t pad_0_[4];
    byte* pbStack_28;
    int iStack_24;
    uint8_t tail_[24];
  } frame_;
  puVar5 = (uint32_t *)local_54;
  parse_usb_sysparam_record(frame_.auStack_38,(int *)param_1[4],param_2);
  bVar2 = usbot_find_byte_in_buffer_105363a6(param_1,(uint)*frame_.pbStack_28);
  uVar4 = 0;
  if (((uint)bVar2 < (uint)*(byte *)(param_1 + 5)) && (frame_.uStack_34 < *(byte *)(param_1 + 0xb))) {
    param_1[2] = *(uint32_t *)(param_1[7] + (uint)bVar2 * 4);
    uVar4 = *(uint32_t *)(param_1[10] + frame_.uStack_34 * 4);
  }
  else {
    param_1[2] = param_1[8];
    if (frame_.iStack_30 == 1) {
      param_1[2] = param_1[9];
    }
  }
  iVar1 = param_1[2];
  uVar3 = *param_1;
  *puVar5 = param_1[1];
  puVar5[1] = uVar4;
  return scsi_cdb_base_dispatch((ScsiCdbBase *)(uintptr_t)(iVar1),frame_.pbStack_28,frame_.iStack_24,uVar3,*puVar5,puVar5[1]);
}

/* @k10d usbot_call_helper_with_field8 @ 0x105362e4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Passes the integer at offset 8 of the object pointed to by param_1 to
 *   increment_field_and_invoke_virtual and returns its result.
 * summary:
 *   A thin wrapper that dereferences param_1+8 and forwards that value as the first
 *   argument to increment_field_and_invoke_virtual, returning the callee's return value in
 *   r4. The caller is check_and_handle_status in the lens_firmware_update module, but the
 *   callee's role is unknown, so the specific lens-update operation cannot be determined.
 * @end */
#include "scsi_cdb_base.h"

uint32_t usbot_call_helper_with_field8(int param_1,int r5_in)

{
  return scsi_cdb_base_on_data_done((ScsiCdbBase *)(uintptr_t)(*(int *)(param_1 + 8)),r5_in);
}

/* @k10d usbot_send_lens_fw_update_packet @ 0x105362f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Formats a lens firmware update message and dispatches it via a virtual send method.
 * summary:
 *   The function calls store_sysparam_entry to build a packet using data from the object at
 *   param_1 and a sub-object at param_1+8. It then nulls the sub-object pointer and invokes
 *   virtual slot 2 of the object at param_1+0xc, passing the constructed packet data. This
 *   fits the lens_firmware_update module context.
 * @end */
#include "sys_param_mgr.h"

void usbot_send_lens_fw_update_packet(int param_1)

{
  int iVar1;
  uint32_t auStack_18[2];
  
  store_sysparam_entry(&auStack_18[0],*(int *)(param_1 + 0x10),(uint)*(byte *)(*(int *)(param_1 + 8) + 0x14),
               *(uint *)(*(int *)(param_1 + 8) + 0x10));
  *(uint32_t *)(param_1 + 8) = 0;
  iVar1 = **(int **)(param_1 + 0xc);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar1))[2].adj,auStack_18[0],auStack_18[1],0);
  return;
}

/* @k10d usbot_destroy_lens_update_objects @ 0x10536344
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Destroys a single object and an array of objects by invoking their virtual slot 2
 *   (destructor) methods.
 * summary:
 *   The function first checks the pointer at offset 8 of the input structure; if non-null,
 *   it calls virtual slot 2 of that object and clears the pointer. It then iterates over an
 *   array of object pointers stored at offset 0x1c, using the count at offset 0x14, calling
 *   virtual slot 2 for each. This pattern is consistent with a cleanup or destructor
 *   routine for a collection of lens firmware update objects.
 * @end */

void usbot_destroy_lens_update_objects(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[4].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0x18)))[4].adj + iVar1);
    *(uint32_t *)(param_1 + 8) = 0;
  }
  uVar2 = 0;
  if (*(char *)(param_1 + 0x14) != '\0') {
    do {
      iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + uVar2 * 4);
      iVar3 = *(int *)(iVar1 + 0x18);
      (((vtbl_entry*)(iVar3))[4].fn)(iVar1 + ((vtbl_entry*)(iVar3))[4].adj);
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < *(byte *)(param_1 + 0x14));
  }
  return;
}

/* @k10d usbot_find_byte_in_buffer_105363a6 @ 0x105363a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

__attribute__((noinline)) byte usbot_find_byte_in_buffer_105363a6(void *param_1,uint param_2)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = *(byte **)((int)param_1 + 0x18);
  bVar1 = 0;
  if (*(char *)((int)param_1 + 0x14) != '\0') {
    do {
      if (*pbVar2 == param_2) {
        return bVar1;
      }
      bVar1 = bVar1 + 1;
      pbVar2 = pbVar2 + 1;
    } while (bVar1 < *(byte *)((int)param_1 + 0x14));
  }
  return bVar1;
}
