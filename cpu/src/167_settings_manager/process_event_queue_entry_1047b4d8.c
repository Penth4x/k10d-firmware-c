/* @k10d process_event_queue_entry_1047b4d8 @ 0x1047b4d8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag on an object, then either updates a timer with a value from a linked list
 *   node or calls a handler with node data.
 * summary:
 *   The function first calls fat_drive_desc_is_ready on a field at offset 0x48 to check a
 *   condition. If true, it dereferences a pointer chain to get a node (iVar3) and calls
 *   decrement_counter_on_nonzero_result on a field at offset 0x50. If that second check
 *   passes, it inspects a byte at offset 0x18 of the node. If the byte is zero, it reads a
 *   short at offset 0x0a (clamping 9999 to 0), calls dcf_settings_proxy_get_instance, and
 *   passes the result and the short to dcf_settings_proxy_set_file_num. If the
 *   byte is non-zero, it clears the byte and calls send_struct_via_handler with the object,
 *   a pointer to node+8, and a value from node+4. Finally, it clears a field at offset 0x34
 *   of the object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "dcf_settings_proxy.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_d.h"

void process_event_queue_entry_1047b4d8(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar3 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    iVar1 = decrement_counter_on_nonzero_result(*(int *)(param_1 + 0x50),(uint32_t)iVar3);
    if (iVar1 != 0) {
      if (*(char *)(iVar3 + 0x18) == '\0') {
        uVar4 = *(ushort *)(iVar3 + 10);
        if (uVar4 == 9999) {
          uVar4 = 0;
        }
        uVar2 = dcf_settings_proxy_get_instance();
        dcf_settings_proxy_set_file_num((DcfSettingsProxy *)(uintptr_t)uVar2,uVar4);
      }
      else {
        *(uint8_t *)(iVar3 + 0x18) = 0;
        send_struct_via_handler((int)(param_1),(uint16_t *)(iVar3 + 8),(uint32_t)(*(uint32_t *)(iVar3 + 4)));
      }
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}
