/* @k10d process_object_event_1047b918 @ 0x1047b918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_e.h"

/* Stock 0x1047b918: a 0x68-byte object at fp-0x68 (alloc_and_init_0x68_struct initialises all of it),
 * the request's two halfwords at +0x58/+0x5a, the callback's answer read back from +0, +3, +2. */
void process_object_event_1047b918(int param_1)
{
  uint32_t obj_[0x68 / 4];
  uint8_t *obj = (uint8_t *)obj_;
  uint16_t *src;
  uint8_t *dst;

  if (fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48))) == 0) {
    return;
  }
  src = (uint16_t *)**(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
  alloc_and_init_0x68_struct((uint16_t *)obj);
  *(uint16_t *)(obj + 0x58) = src[0];
  *(uint16_t *)(obj + 0x5a) = src[1];
  if (invoke_callback_at_offset_4(*(uint32_t *)(param_1 + 0x54),(int)obj) != 0) {
    dst = *(uint8_t **)(*(int *)(*(int *)(param_1 + 0x70) + 0xc) + 4);
    *(uint16_t *)dst = *(uint16_t *)obj;
    dst[2] = obj[3];
    dst[3] = obj[2];
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  free_object_if_flag_set_1047a4c0((uint16_t *)obj,2);
}
