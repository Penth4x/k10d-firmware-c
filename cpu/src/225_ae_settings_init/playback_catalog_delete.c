/* @k10d playback_catalog_delete @ 0x104bf37c
 * name: verified (structural evidence: stores vtable 0x105b93b8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 225_ae_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b93b8 (vtable 0x105b93b8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b93b8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "aligned_pool_buf.h"
#include "exif_photo_info.h"
#include "dcf_file_info.h"
#include "cluster_map2.h"
#include "fat_dev_ctx.h"
#include "fat_dirent_pos.h"
#include "fat_drive_desc.h"
#include "fat_geom_req.h"
#include "sd_file_info.h"

/* WARNING: Instruction at (ram,0x104bf390) overlaps instruction at (ram,0x104bf38e)
    */

void playback_catalog_delete(cls_105b93b8 *param_1, uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_1c[2];
  
  puVar1 = &auStack_1c[0];
  if (param_1 != (cls_105b93b8 *)0x0) {
    param_1->field_0x0 = 0x105b93b8/*ROM*/;
    auStack_1c[0] = 0;
    auStack_1c[1] = 0;
    lens_fw_update_teardown(0xebac + (uint32_t)param_1,0x6,0x2fc,(void *)delete_object_with_two_members,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xe04c + (uint32_t)param_1,0x1,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0xdf8c + (uint32_t)param_1,0x10,0xc,(void *)free_heap_if_flag_set_1051ef6c,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x2c4c + (uint32_t)param_1,0x10,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x2118 + (uint32_t)param_1,0x1,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x15e4 + (uint32_t)param_1,0x1,0xb34,(void *)free_heap_if_flagged_1051ec9e,0);
    cls_105b9400_delete((cls_105b9400 *)((char *)param_1 + 0x1408), 2);
    free_heap_if_flagged_1051ec9e(((char *)param_1 + 0x8d4),2);
    aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)((char *)param_1 + 0x8ac)), 2);
    cluster_map2_delete((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)((char *)param_1 + 0x890)), 2);
    cluster_map2_delete((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)((char *)param_1 + 0x874)), 2);
    free_heap_if_flag_set_1045c56c(((char *)param_1 + 0x86c),2);
    cls_105b9a6c_delete((cls_105b9a6c *)((char *)param_1 + 0x4f0), 2);
    destroy_and_maybe_free_object(((char *)param_1 + 0x4dc),2);
    cls_105d67cc_delete((cls_105d67cc *)((char *)param_1 + 0x4ac), 2);
    fat_dirent_pos_delete((FatDirentPos *)(uintptr_t)(((char *)param_1 + 0x4a8)), 2);
    fat_geom_req_delete((FatGeomReq *)(uintptr_t)(((char *)param_1 + 0x48c)), 2);
    dcf_file_info_delete((DcfFileInfo *)((char *)param_1 + 0x350), 2);
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)((char *)param_1 + 0x230)), 2);
    exif_image_rec_delete((ExifImageRecord *)(uintptr_t)((cls_105b572c *)((char *)param_1 + 0x74)), 2);
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(((char *)param_1 + 0x6c)), 2);
    sd_file_info_delete((SdFileInfo *)(uintptr_t)((cls_105ab468 *)((char *)param_1 + 0x4c)), 2);
    cls_105a2af8_delete(((char *)param_1 + 0x20),2);
    cls_1059e288_delete((cls_1059e288 *)(void *)((char *)param_1 + 0x4),2);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
