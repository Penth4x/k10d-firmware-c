#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"
#include "scsi_mode_page_table.h"

/* @k10d get_or_init_sram_block_104ad952 @ 0x104ad952
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM block, initializing it once on first call.
 * summary:
 *   Checks the global flag iRam800491c8; if zero, sets it to 1 and calls two unnamed
 *   initializers (alloc_one_byte_if_null_104ada3c with the block address and
 *   prepend_to_singly_linked_list with a different SDRAM address). Always returns the
 *   constant address 0x800491c4, which lies in the SDRAM region. The pattern is a lazy one-
 *   time initialization of a data structure located at 0x800491c4.
 * @end */
ScsiModePageTable * scsi_mode_page_table_get_instance(void)

{
  if (iRam800491c8 == 0) {
    iRam800491c8 = 1;
    scsi_mode_page_table_new((ScsiModePageTable *)0x800491c4/*SDRAM*/);
    prepend_to_singly_linked_list((void*)0x80010674/*SDRAM*/);
  }
  return (ScsiModePageTable *)0x800491c4/*SDRAM*/;
}

/* @k10d dispatch_on_param_two_value @ 0x104ad984
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the result of one of two callees depending on whether param_2 equals 0x3f.
 * summary:
 *   Checks if the second argument is 0x3f. If so, it calls loop_copy_four_chunks with the
 *   first, third, and fourth arguments. Otherwise, it calls copy_table_entry_by_id with no
 *   arguments. The return value of the selected callee is returned to the caller. This
 *   function acts as a simple dispatcher or selector based on a specific constant value.
 * @end */
uint scsi_mode_page_table_build(ScsiModePageTable *self,int param_2,void *param_3,uint param_4)

{
  uint uVar1;
  
  if (param_2 == 0x3f) {
    uVar1 = scsi_mode_page_table_copy_all(self,param_3,param_4);
  }
  else {
    uVar1 = scsi_mode_page_table_copy_page(self,param_2,(uint32_t *)param_3,param_4);
  }
  return uVar1;
}

/* @k10d copy_table_entry_by_id @ 0x104ad99c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a fixed-size data block from a 4-entry table in SDRAM to a destination buffer if
 *   the entry ID matches.
 * summary:
 *   Iterates through a 4-entry table located at 0x80010660, where each entry consists of a
 *   1-byte ID and a 1-byte length. If the ID matches param_2, it copies (length + 3) / 4
 *   words from the entry's data pointer (param_1) to param_3, provided param_4 is not less
 *   than the stored length. The function returns void and performs no other side effects.
 * @end */
uint scsi_mode_page_table_copy_page(ScsiModePageTable *self,uint param_2,uint32_t *param_3,uint param_4)

{
  int *piVar1;
  uint uVar2;
  byte bVar4;
  uint uVar3;
  uint32_t *puVar5;
  uint uVar6;
  uint32_t uVar7;
  bool bVar8;
  
  (void)self;
  puVar5 = (uint32_t *)0x0;
  piVar1 = (int *)0x80010660/*SDRAM*/;
  bVar4 = 0;
  uVar6 = 0;
  do {
    if (param_2 == *(byte *)*piVar1) {
      puVar5 = (uint32_t *)*piVar1;
      uVar6 = (uint)*(byte *)piVar1[1];
      bVar8 = param_4 < uVar6;
      goto LAB_104ad9c8;
    }
    bVar4 = bVar4 + 1;
    piVar1 = piVar1 + 1;
  } while (bVar4 < 4);
  bVar8 = false;
LAB_104ad9c8:
  if ((!bVar8) && (puVar5 != (uint32_t *)0x0)) {
    uVar2 = uVar6 + 3 >> 2;
    uVar3 = 0;
    if (uVar2 != 0) {
      do {
        uVar7 = *puVar5;
        puVar5 = puVar5 + 1;
        *param_3 = uVar7;
        uVar3 = uVar3 + 1 & 0xff;
        param_3 = param_3 + 1;
      } while (uVar3 < uVar2);
    }
  }
  return uVar6;
}

/* @k10d loop_copy_four_chunks @ 0x104ad9ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint scsi_mode_page_table_copy_all(ScsiModePageTable *self,void *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  (void)self;
  uVar2 = 0;
  uVar3 = 0;
  do {
    iVar1 = usb_buf_copy_bytes((char *)param_2 + uVar2,
                         (char *)(*(uint32_t *)(uVar3 * 4 + -0x7ffef9a0)),
                         param_3 - uVar2,*(uint8_t *)(uVar3 + 0x105b75e8/*ROM*/));
    uVar2 = iVar1 + uVar2;
    if (param_3 <= uVar2) {
      return uVar2;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  return uVar2;
}

/* @k10d alloc_one_byte_if_null_104ada3c @ 0x104ada3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_mode_page_table_new(ScsiModePageTable *self)

{
  if (self == (ScsiModePageTable *)0x0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_104ada50 @ 0x104ada50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_mode_page_table_delete(ScsiModePageTable *self,uint param_2)

{
  if ((self != (ScsiModePageTable *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
