/* ---------------------------------------------------------------------------
 * fat_formatter.c — FatFormatter (vtable 0x105aaf18 @+0x30, 0x34 bytes: MBR/BPB/FSInfo/FAT volume formatter), 21 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"
#include "fat_bpb.h"
#include "fat_codec.h"
#include "mbr_part.h"
#include "mbr_sector.h"
#include "fat16_bpb.h"
#include "fat32_bpb.h"
#include "fat_formatter.h"

/* @k10d fat_formatter_new @ 0x1047e68c
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105aaf18; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaf18 (vtable 0x105aaf18, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105aaf18; returns param_1
 * @end */
FatFormatter * fat_formatter_new(FatFormatter *self)

{
  uint32_t uVar1;
  
  if ((self != NULL) ||
     (self = (FatFormatter *)heap_alloc((void *)sizeof(FatFormatter)), self != NULL)) {
    self->vtable = 0x105aaf18/*ROM*/;
    self->request = NULL;
    self->device = NULL;
    self->codec = 0;
    self->reserved_0c = 0;
    self->sec_per_trk = 0;
    self->num_heads = 0;
    self->hidden_sec = 0;
    self->total_sec = 0;
    self->sec_per_clus = 0;
    self->part_type = 0;
    self->rsvd_sec_cnt = 0;
    self->num_fats = 0;
    self->root_ent_cnt = 0;
    self->fatsz = 0;
    self->fat_bits = 0;
    self->total_steps = 0;
    uVar1 = fat_codec_get_instance();
    self->codec = uVar1;
  }
  return self;
}

/* @k10d fat_formatter_delete @ 0x1047e708
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to 0x105aaf18 and frees the heap block if the second
 *   argument's low bit is set.
 * summary:
 *   This function is virtual slot 1 of class cls_105aaf18. It writes the vtable address
 *   0x105aaf18 into the object header at offset 0x30, then calls heap_free on the object if
 *   param_2 & 1 is non-zero. It is invoked by the deleting destructors of three derived
 *   classes (cls_105ab540, cls_105ab6a0, cls_105ab6c0) as part of their teardown sequence.
 * @end */
void fat_formatter_delete(FatFormatter *self,uint param_2)

{
  if ((self != NULL) && (self->vtable = 0x105aaf18/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d fat_formatter_format @ 0x1047e72a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object, calls a virtual method, then iterates a global table of function
 *   pointers.
 * summary:
 *   The function first copies param_2 into param_1 and allocates a block from memory pool
 *   2. It calls fat_formatter_reset_geometry and then performs a virtual call on the object
 *   at param_1[0xc] (slot 2). If the virtual call succeeds and a global flag is set, it
 *   loops through a table of 8-byte entries starting at 0x105aaee4, calling each function
 *   pointer with the object and the allocated block as arguments. Finally, it releases the
 *   memory block and returns the result of the last table function call.
 * @end */
int fat_formatter_format(FatFormatter *self,uint32_t *param_2)

{
  code *pcVar1;
  void *pvVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  vtbl_entry *psVar6;
  
  self->request = (void *)param_2;
  self->device = (void *)(uintptr_t)*param_2;
  iVar5 = 0;
  pvVar2 = (void *)get_system_heap();
  pvVar2 = (void *)mempool_get_block(pvVar2,(void *)0x200,2);
  fat_formatter_reset_geometry(self);
  iVar3 = (((vtbl_entry*)(self->vtable))[2].fn)
                    ((int)((vtbl_entry*)(self->vtable))[2].adj + (int)(uintptr_t)self,param_2);
  if ((iVar3 != 0) && (fat_formatter_compute_total_steps(self), sRam105aaee6 != 0)) {
    iVar3 = 0;
    do {
      iVar5 = (int)*(short *)(iVar3 + 0x105aaee4/*ROM*/) + (int)(uintptr_t)self;
      pcVar1 = *(code **)(iVar3 + 0x105aaee8/*ROM*/);
      if (-1 < *(short *)(iVar3 + 0x105aaee6/*ROM*/)) {
        psVar6 = (vtbl_entry *)(*(int *)((short)(intptr_t)pcVar1 + iVar5) + *(short *)(iVar3 + 0x105aaee6/*ROM*/) * 8);
        iVar5 = psVar6->adj + iVar5;
        pcVar1 = (code *)psVar6->fn;
      }
      iVar5 = (*pcVar1)(iVar5,pvVar2);
    } while ((iVar5 != 0) &&
            (psVar6 = (vtbl_entry *)(iVar3 + 0x105aaeee/*ROM*/), iVar3 = iVar3 + 8, psVar6->adj != 0));
  }
  pvVar4 = (void *)get_system_heap();
  mempool_release_block(pvVar4,pvVar2);
  return iVar5;
}

/* @k10d fat_formatter_zero_sectors @ 0x1047e7f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
bool fat_formatter_zero_sectors(FatFormatter *self,int param_2,uint param_3)

{
  void *pvVar1;
  int iVar2;
  void *pvVar3;
  uint uVar4;
  
  pvVar1 = (void *)get_system_heap();
  pvVar1 = (void *)mempool_get_block(pvVar1,(void *)0x8000,2);
  fill_byte_array(pvVar1,0,0x8000);
  for (; param_3 != 0; param_3 = param_3 - uVar4) {
    uVar4 = 0x40;
    if (param_3 < 0x41) {
      uVar4 = param_3;
    }
    iVar2 = fat_formatter_write_sectors(self,param_2,uVar4,(uint32_t)pvVar1);
    if (iVar2 == 0) break;
    param_2 = param_2 + uVar4;
  }
  pvVar3 = (void *)get_system_heap();
  mempool_release_block(pvVar3,pvVar1);
  return param_3 == 0;
}

/* @k10d fat_formatter_write_sectors @ 0x1047e86c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 6 of an object stored in param_1[1], then calls
 *   fat_formatter_progress_step with param_1 and param_3.
 * summary:
 *   The function dereferences param_1[1] to get an object pointer, loads its vtable, and
 *   calls the function at offset 0x34 (slot 6) with a this-adjusted pointer. It then calls
 *   fat_formatter_progress_step passing param_1 and param_3. The return value of the
 *   virtual call is returned to the caller. The specific subsystem is not identifiable from
 *   the pseudocode alone.
 * @end */
uint32_t fat_formatter_write_sectors(FatFormatter *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)((int)(uintptr_t)self->device + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[6].fn)((int)(uintptr_t)self->device + (int)((vtbl_entry*)(iVar2))[6].adj,param_2,param_3,param_4);
  fat_formatter_progress_step(self,param_3);
  return uVar1;
}

/* @k10d fat_formatter_reset_geometry @ 0x1047e898
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_formatter_reset_geometry(FatFormatter *self)

{
  self->reserved_0c = 0;
  self->sec_per_trk = 0;
  self->num_heads = 0;
  self->hidden_sec = 0;
  self->total_sec = 0;
  self->sec_per_clus = 0;
  self->part_type = 0;
  self->rsvd_sec_cnt = 0;
  self->num_fats = 0;
  self->root_ent_cnt = 0;
  self->fatsz = 0;
  self->fat_bits = 0;
  self->total_steps = 0;
  return;
}

/* @k10d fat_formatter_write_mbr @ 0x1047e8d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a local event structure from param_1 fields and dispatches it through a
 *   series of handler calls.
 * summary:
 *   The function initializes two local stack structures (auStack_18 and uStack_1c) using
 *   helper functions. It copies specific fields from the input pointer param_1 (offsets
 *   0x12, 0x1d, and indices 4-6) into the local structure and passes them to
 *   mbr_part_init. It then invokes a function pointer at 0x1047f3fa four
 *   times with incrementing indices (0-3), followed by a call to 0x1047f46a. Finally, it
 *   calls fat_formatter_write_sectors and returns its result, while cleaning up the
 *   local structures.
 * @end */
uint32_t fat_formatter_write_mbr(FatFormatter *self,uint32_t param_2)

{
  ushort uVar1;
  uint8_t uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  uint16_t *puVar6_h;
  uint32_t *puVar6_w;
  uint32_t auStack_34[3];
  struct {   /* stock frame layout: SP-0x1c .. SP-0x8 (0x14 bytes) */
    uint32_t uStack_1c;  /* +0x00 */
    uint8_t auStack_18[16];  /* +0x04 */
  } _cfg_1c;
  
  
  puVar6_h = (uint16_t *)auStack_34;
  
  puVar6_w = (uint32_t *)auStack_34;
  mbr_sector_new((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), (void *)0x0);
  _cfg_1c.uStack_1c = param_2;
  mbr_sector_set_boot_code((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), 0);
  mbr_part_new((MbrPart *)(uintptr_t)(_cfg_1c.auStack_18));
  uVar2 = self->part_type;
  uVar1 = self->num_heads;
  iVar4 = self->hidden_sec;
  iVar3 = self->total_sec;
  puVar6_h[1] = self->sec_per_trk;
  ((int *)puVar6_w)[1] = iVar4;
  ((int *)puVar6_w)[2] = iVar3;
  mbr_part_init((MbrPart *)(uintptr_t)(_cfg_1c.auStack_18), 1, uVar2, (uint)uVar1, puVar6_h[1], ((int *)puVar6_w)[1], ((int *)puVar6_w)[2]);
  mbr_sector_set_partition((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), (uint)(0), (int)(_cfg_1c.auStack_18));
  mbr_sector_set_partition((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), (uint)(1), (int)(0));
  mbr_sector_set_partition((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), (uint)(2), (int)(0));
  mbr_sector_set_partition((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), (uint)(3), (int)(0));
  mbr_sector_set_signature((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c));
  uVar5 = fat_formatter_write_sectors(self,0,1,_cfg_1c.uStack_1c);
  mbr_part_delete((MbrPart *)(uintptr_t)(_cfg_1c.auStack_18), 2);
  mbr_sector_delete((MbrSector *)(uintptr_t)(&_cfg_1c.uStack_1c), 2);
  return uVar5;
}

/* @k10d fat_formatter_write_boot_sector @ 0x1047e9a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_formatter_write_boot_sector(FatFormatter *self, uint32_t param_2)
{
  if (self->fat_bits == 0x20) {
    fat_formatter_write_fat32_boot(self,(uint32_t)param_2);
  }
  else {
    fat_formatter_write_fat16_boot(self,(uint32_t)param_2);
  }
  return;
}

/* @k10d fat_formatter_write_fat16_boot @ 0x1047e9c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105aaf78 object, populates it with fields from param_1, and returns a
 *   computed value.
 * summary:
 *   The function allocates a cls_105aaf78 object on the stack and initializes it via
 *   fat16_bpb_new. It then calls a series of virtual methods (slots 2 through 12) to set
 *   various properties using data extracted from the param_1 structure at specific offsets.
 *   Finally, it calls fat_formatter_write_sectors with param_1 and a field from
 *   param_1[5], deletes the temporary object, and returns the result of
 *   fat_formatter_write_sectors.
 * @end */
uint32_t fat_formatter_write_fat16_boot(FatFormatter *self,uint32_t param_2)

{
  uint32_t uVar1;
  cls_105aaf78 cStack_10;
  
  fat16_bpb_new((Fat16Bpb *)(uintptr_t)(&cStack_10), (uint8_t *)(uintptr_t)(param_2));
  fat16_bpb_init_defaults((Fat16Bpb *)(uintptr_t)(&cStack_10));
  fat_bpb_set_bytes_per_sec((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(0x200));
  fat_bpb_set_sec_per_clus((FatBpb *)(uintptr_t)(&cStack_10), (uint8_t)(self->sec_per_clus));
  fat_bpb_set_rsvd_sec_cnt((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->rsvd_sec_cnt));
  fat_bpb_set_num_fats((FatBpb *)(uintptr_t)(&cStack_10), (uint8_t)(self->num_fats));
  fat_bpb_set_root_ent_cnt((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->root_ent_cnt));
  fat_bpb_set_tot_sec((FatBpb *)(uintptr_t)(&cStack_10), (uint)(self->total_sec));
  fat_bpb_set_fatsz16((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->fatsz & 0xffff));
  fat_bpb_set_sec_per_trk((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->sec_per_trk));
  fat_bpb_set_num_heads((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->num_heads));
  fat_bpb_set_hidden_sec((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->hidden_sec));
  fat16_bpb_set_fs_type((Fat16Bpb *)(uintptr_t)(&cStack_10), self->fat_bits);
  uVar1 = fat_formatter_write_sectors(self,self->hidden_sec,1,param_2);
  fat16_bpb_delete((Fat16Bpb *)(uintptr_t)(&cStack_10), 2);
  return uVar1;
}

/* @k10d fat_formatter_write_fat32_boot @ 0x1047eaa6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object from a source struct, populates it with fields, and
 *   validates two entries.
 * summary:
 *   Allocates a stack-based object of class cls_105aaf90 and initializes it with param_2.
 *   It then calls a series of virtual methods to copy specific byte and short fields from
 *   the source struct (param_1) into the new object. Finally, it calls
 *   fat_formatter_write_sectors twice to check specific entries (indices 5 and 11) in
 *   the source struct, returning 1 if both checks pass, and cleans up the temporary object.
 * @end */
uint32_t fat_formatter_write_fat32_boot(FatFormatter *self,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  cls_105aaf90 cStack_10;
  
  fat32_bpb_new((Fat32Bpb *)(uintptr_t)(&cStack_10), (uint8_t *)(uintptr_t)(param_2));
  fat32_bpb_init_defaults((Fat32Bpb *)(uintptr_t)(&cStack_10));
  fat_bpb_set_bytes_per_sec((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(0x200));
  fat_bpb_set_sec_per_clus((FatBpb *)(uintptr_t)(&cStack_10), (uint8_t)(self->sec_per_clus));
  fat_bpb_set_rsvd_sec_cnt((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->rsvd_sec_cnt));
  fat_bpb_set_num_fats((FatBpb *)(uintptr_t)(&cStack_10), (uint8_t)(self->num_fats));
  fat_bpb_set_root_ent_cnt((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->root_ent_cnt));
  fat_bpb_set_sec_per_trk((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->sec_per_trk));
  fat_bpb_set_num_heads((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->num_heads));
  fat_bpb_set_hidden_sec((FatBpb *)(uintptr_t)(&cStack_10), (uint32_t)(self->hidden_sec));
  fat_bpb_set_tot_sec((FatBpb *)(uintptr_t)(&cStack_10), (uint)(self->total_sec));
  fat32_bpb_set_fatsz32((Fat32Bpb *)(uintptr_t)((int *)(&cStack_10)), (uint32_t)(self->fatsz));
  iVar1 = fat_formatter_write_sectors(self,self->hidden_sec,1,param_2);
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar1 = fat_formatter_write_sectors(self,self->hidden_sec + 6,1,param_2), iVar1 != 0)) {
    uVar2 = 1;
  }
  fat32_bpb_delete((Fat32Bpb *)(uintptr_t)(&cStack_10), 2);
  return uVar2;
}

/* @k10d fat_formatter_write_fsinfo @ 0x1047eb94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Populates a 0x200-byte buffer with a 'RarrA' header and computed length when
 *   param_1[10] is 0x20.
 * summary:
 *   Checks if the short at offset 0x14 of param_1 equals 0x20. If so, calls fill_byte_array
 *   to initialize the buffer, writes the ASCII string 'RarrA' at the start and end,
 *   calculates a 32-bit value from fields in param_1, and writes it along with fixed bytes.
 *   Finally, calls fat_formatter_write_sectors twice with offsets derived from
 *   param_1[5] and returns 1 if both succeed or if the initial check failed.
 * @end */
/* WARNING: Instruction at (ram,0x1047ebac) overlaps instruction at (ram,0x1047ebaa)
    */

uint32_t fat_formatter_write_fsinfo(FatFormatter *self,uint8_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  if (self->fat_bits == 0x20) {
    fill_byte_array(param_2,0,0x200);
    *param_2 = 0x52;
    param_2[1] = 0x52;
    param_2[2] = 0x61;
    param_2[3] = 0x41;
    param_2[0x1e4] = 0x72;
    param_2[0x1e5] = 0x72;
    param_2[0x1e6] = 0x41;
    param_2[0x1e7] = 0x61;
    iVar1 = ((self->total_sec - self->rsvd_sec_cnt) -
            (uint)self->num_fats * self->fatsz) / (uint)self->sec_per_clus - 1;
    param_2[0x1e8] = (char)iVar1;
    param_2[0x1e9] = (char)((uint)iVar1 >> 8);
    param_2[0x1ea] = (char)((uint)iVar1 >> 0x10);
    param_2[0x1eb] = (char)((uint)iVar1 >> 0x18);
    param_2[0x1ec] = 2;
    param_2[0x1ed] = 0;
    param_2[0x1ee] = 0;
    param_2[0x1ef] = 0;
    param_2[0x1fc] = 0;
    param_2[0x1fd] = 0;
    param_2[0x1fe] = 0x55;
    param_2[0x1ff] = 0xaa;
    uVar2 = 0;
    iVar1 = fat_formatter_write_sectors(self,self->hidden_sec + 1,1,(uint32_t)param_2);
    if ((iVar1 != 0) && (iVar1 = fat_formatter_write_sectors(self,self->hidden_sec + 7,1,(uint32_t)param_2), iVar1 != 0)
       ) {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d fat_formatter_clear_root_dir @ 0x1047ecce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads fields from an object and invokes a virtual method with a computed integer
 *   argument.
 * summary:
 *   The function extracts several fields from the object pointed to by param_1, including a
 *   16-bit value at offset 0x1e, an integer at 0x14, a byte at 0x20, and an integer at
 *   0x24. It calls fat_formatter_root_dir_sectors to obtain an additional argument. It then
 *   performs a virtual call through a vtable pointer at offset 0x30, specifically invoking
 *   the method at vtable offset 0x1c (slot 3) with the object pointer adjusted by the short
 *   at vtable offset 0x18, the computed sum of the extracted fields, and the result from
 *   fat_formatter_root_dir_sectors.
 * @end */
void fat_formatter_clear_root_dir(FatFormatter *self)

{
  ushort uVar1;
  byte bVar2;
  uint8_t uVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = self->rsvd_sec_cnt;
  iVar4 = self->hidden_sec;
  bVar2 = self->num_fats;
  iVar5 = self->fatsz;
  uVar3 = fat_formatter_root_dir_sectors(self);
  (((vtbl_entry*)(self->vtable))[3].fn)
            ((int)(uintptr_t)self + (int)((vtbl_entry*)(self->vtable))[3].adj,
             iVar4 + (uint)uVar1 + iVar5 * (uint)bVar2,uVar3);
  return;
}

/* @k10d fat_formatter_write_fats @ 0x1047ed0c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer with a type-dependent header and verifies two data segments via
 *   helper calls.
 * summary:
 *   The function first calls fill_byte_array to initialize the destination buffer (param_2)
 *   with a size of 0x200. It then writes a specific header pattern (starting with 0xf8)
 *   based on the value of a short field at offset 0x14 in the source object (param_1),
 *   supporting three distinct modes (0xc, 0x10, 0x20). Finally, it performs a two-stage
 *   verification sequence using fat_formatter_write_sectors and a virtual method call on
 *   an object pointer at offset 0x30, returning 1 only if both verification steps succeed.
 * @end */
uint32_t fat_formatter_write_fats(FatFormatter *self,uint8_t *param_2)

{
  short sVar1;
  uint8_t uVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  
  fill_byte_array(param_2,0,0x200);
  iVar4 = self->hidden_sec + self->rsvd_sec_cnt;
  iVar3 = self->fatsz + iVar4;
  sVar1 = self->fat_bits;
  if (sVar1 == 0xc) {
    *param_2 = 0xf8;
    param_2[1] = 0xff;
    param_2[2] = 0xff;
    uVar2 = 0;
    iVar6 = 3;
  }
  else if (sVar1 == 0x10) {
    *param_2 = 0xf8;
    uVar2 = 0xff;
    param_2[1] = 0xff;
    param_2[2] = 0xff;
    iVar6 = 3;
  }
  else {
    if (sVar1 != 0x20) goto LAB_1047eda4;
    *param_2 = 0xf8;
    uVar2 = 0xff;
    param_2[1] = 0xff;
    param_2[2] = 0xff;
    param_2[3] = 0xff;
    param_2[4] = 0xff;
    param_2[5] = 0xff;
    param_2[6] = 0xff;
    param_2[7] = 0xff;
    param_2[8] = 0xff;
    param_2[9] = 0xff;
    param_2[10] = 0xff;
    iVar6 = 0xb;
  }
  param_2[iVar6] = uVar2;
LAB_1047eda4:
  iVar6 = fat_formatter_write_sectors(self,iVar4,1,(uint32_t)param_2);
  uVar5 = 0;
  if (iVar6 != 0) {
    iVar4 = (((vtbl_entry*)(self->vtable))[3].fn)
                      ((int)(uintptr_t)self + (int)((vtbl_entry*)(self->vtable))[3].adj,
                       iVar4 + 1,self->fatsz + -1);
    if (((iVar4 != 0) && (iVar4 = fat_formatter_write_sectors(self,iVar3,1,(uint32_t)param_2), iVar4 != 0)) &&
       (iVar3 = (((vtbl_entry*)(self->vtable))[3].fn)
                          ((int)(uintptr_t)self + (int)((vtbl_entry*)(self->vtable))[3].adj,
                           iVar3 + 1,self->fatsz + -1), iVar3 != 0)) {
      uVar5 = 1;
    }
  }
  return uVar5;
}

/* @k10d fat_formatter_compute_total_steps @ 0x1047ee14
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls five helpers, sums their results, stores the total at param_1+0x2c, then calls a
 *   sixth helper.
 * summary:
 *   The function takes a pointer param_1 and invokes five small helper functions
 *   (fat_formatter_steps_mbr, fat_formatter_steps_boot,
 *   fat_formatter_steps_fsinfo, fat_formatter_root_dir_sectors, fat_formatter_steps_fats),
 *   most of which receive param_1 as an argument. It adds the integer results together
 *   (zero-extending the byte result from fat_formatter_root_dir_sectors) and writes the 32-bit
 *   sum to the field at offset 0x2c of the object pointed to by param_1. Finally it calls
 *   fat_formatter_progress_begin with param_1, likely to finalize or notify. No camera-
 *   specific subsystem is identifiable from the pseudocode or callee names.
 * @end */
void fat_formatter_compute_total_steps(FatFormatter *self)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte bVar5;
  int iVar4;
  
  iVar1 = fat_formatter_steps_mbr();
  iVar2 = fat_formatter_steps_boot(self);
  iVar3 = fat_formatter_steps_fsinfo(self);
  bVar5 = fat_formatter_root_dir_sectors(self);
  iVar4 = fat_formatter_steps_fats(self);
  self->total_steps = iVar1 + iVar2 + iVar3 + (uint)bVar5 + iVar4;
  fat_formatter_progress_begin(self);
  return;
}

/* @k10d fat_formatter_steps_mbr @ 0x1047ee44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_formatter_steps_mbr(void)

{
  return 1;
}

/* @k10d fat_formatter_steps_boot @ 0x1047ee48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_formatter_steps_boot(FatFormatter *self)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  if (self->fat_bits != 0x20) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d fat_formatter_steps_fsinfo @ 0x1047ee58
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns 2 if the short at offset 0x28 of the given structure equals 0x20, otherwise 0.
 * summary:
 *   The function reads a 16-bit value from param_1 + 0x28 and compares it to the constant
 *   0x20. It returns 2 on a match and 0 on a mismatch. No other memory is accessed and no
 *   callees are invoked.
 * @end */
uint32_t fat_formatter_steps_fsinfo(FatFormatter *self)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  if (self->fat_bits != 0x20) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d fat_formatter_root_dir_sectors @ 0x1047ee68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint8_t fat_formatter_root_dir_sectors(FatFormatter *self)

{
  uint8_t uVar1;
  
  if (self->fat_bits == 0x20) {
    uVar1 = self->sec_per_clus;
  }
  else {
    uVar1 = 0x20;
  }
  return uVar1;
}

/* @k10d fat_formatter_steps_fats @ 0x1047ee7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit field at offset 0x24 of the given structure shifted left by one bit.
 * summary:
 *   Reads the int at param_1 + 0x24 and returns it left-shifted by 1. No callees, no side
 *   effects, no MMIO. The caller is fat_formatter_compute_total_steps, whose role is not
 *   established, so the camera subsystem cannot be inferred.
 * @end */
int fat_formatter_steps_fats(FatFormatter *self)

{
  return self->fatsz << 1;
}

/* @k10d fat_formatter_progress_begin @ 0x1047ee84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_formatter_progress_begin(FatFormatter *self)

{
  int *piVar1;
  
  piVar1 = *(int **)((int)(uintptr_t)self->request + 4);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[2].fn)
              ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x51000,self->total_steps);
  }
  return;
}

/* @k10d fat_formatter_progress_step @ 0x1047eeb0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on an object pointer stored at offset 4 of the first argument.
 * summary:
 *   Dereferences param_1 to get an object pointer, then reads the pointer at offset 4. If
 *   non-null, it performs a virtual call to slot 2 (offset 0x14) with a this-adjustment
 *   from offset 0x10, passing 0x51001 and param_2 as arguments. No specific camera
 *   subsystem is identifiable from the code alone.
 * @end */
void fat_formatter_progress_step(FatFormatter *self,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)((int)(uintptr_t)self->request + 4);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x51001,param_2);
  }
  return;
}
