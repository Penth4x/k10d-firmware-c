/* @k10d copy_and_dispatch_stack_block @ 0x103944b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 16-byte stack block to a local buffer, calls a helper with it, then dispatches
 *   two values from a second object to a fixed SDRAM address.
 * summary:
 *   The function initializes a local object via alloc_and_zero_two_words_1045c3bc,
 *   retrieves a pointer from get_or_init_sram_block_1052b6fc, and passes it to
 *   init_object_with_two_ids_1052b824. It then copies 16 bytes from a stack location
 *   (offset 0xffffffdc) into a local array and calls free_heap_if_flagged_1045c402 with
 *   that array and the constant 2. Finally, it extracts two values from the first object
 *   using return_first_word_1045c514 and read_struct_field_at_offset_4, and passes them
 *   along with the fixed address 0x8001a4a8 to write_two_words_to_memory. The specific
 *   subsystem is not identifiable from the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "gui_size.h"

void copy_and_dispatch_stack_block(void)

{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
    uint8_t _pad_1c[8];
  } _frm;
  uint32_t *puVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  int iVar6;
  
  puVar4 = _frm.auStack_1c + 1;
  gui_size_new_default((GuiSize *)(void *)puVar4);
  puVar1 = (uint32_t *)get_or_init_sram_block_1052b6fc();
  init_object_with_two_ids_1052b824(_frm.auStack_20,puVar1);
  iVar6 = 8;
  do {
    iVar5 = iVar6 + -4;
    *(uint32_t *)((int)_frm.auStack_1c + iVar6) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar6);
    iVar6 = iVar5;
  } while (iVar5 != 0);
  gui_size_delete((GuiSize *)(void *)_frm.auStack_20, 2);
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar4);
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar4);
  gui_size_set((GuiSize *)(void *)(0x8001a4a8/*SDRAM*/), (uint32_t)(uVar2), (uint32_t)(uVar3));
  gui_size_delete((GuiSize *)(void *)puVar4, 2);
  return;
}
