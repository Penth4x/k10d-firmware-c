#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_handle_mgr.h"
#include "nv_settings_block_base.h"
#include "gui_histogram_base.h"
#include "gui_size.h"

/* @k10d check_magic_word_pair @ 0x1052087e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

uint32_t check_magic_word_pair(int *magic_block)

{
  uint32_t result;
  
  // magic sentinel 0xa55a5aa5 must be present at offset 0 and at offset 0x104
  result = 0;
  if ((*magic_block == -0x5aa5a55b) && (magic_block[0x41] == -0x5aa5a55b)) {
    result = 1;
  }
  return result;
}

/* @k10d write_fill_pattern_word_105208c6 @ 0x105208c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

void write_fill_pattern_word_105208c6(uint32_t *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *param_1 = uVar1;
  return;
}

/* @k10d write_magic_to_offset_0x104 @ 0x105208da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

void write_magic_to_offset_0x104(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0xa55a5aa5;
  }
  *(uint32_t *)(param_1 + 0x104) = uVar1;
  return;
}

/* @k10d FUN_105208fa @ 0x105208fa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 279_settings_handle_manager (address-natural: after write_magic_to_offset_0x104 0x105208da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_105208fa(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  if (0 < param_3) {
    param_3 = param_3 + -3;
    if (2 < param_3) {
      iVar1 = param_1 + 4;
      do {
        *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_2);
        iVar3 = iVar2 + 2;
        *(uint8_t *)(iVar2 + 1 + iVar1) = *(uint8_t *)(iVar2 + 1 + param_2);
        iVar2 = iVar2 + 3;
        param_3 = param_3 + -3;
        *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(iVar3 + param_2);
      } while (-1 < param_3);
    }
    param_3 = param_3 + 2;
    if (-1 < param_3) {
      do {
        param_3 = param_3 + -1;
        *(uint8_t *)(iVar2 + param_1 + 4) = *(uint8_t *)(iVar2 + param_2);
        iVar2 = iVar2 + 1;
      } while (-1 < param_3);
    }
  }
  return;
}

/* @k10d FUN_1052098e @ 0x1052098e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 279_settings_handle_manager (address-natural: after write_magic_to_offset_0x104 0x105208da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1052098e(int param_1)

{
  return param_1 + 4;
}

/* @k10d copy_64_bytes_from_words @ 0x10520992
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

void copy_64_bytes_from_words(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0x3f;
  iVar1 = 0;
  param_1 = param_1 + 4;
  do {
    *(char *)(param_1 + iVar2) = (char)*(uint32_t *)(param_2 + iVar1);
    *(char *)(param_1 + iVar2 + 1) = (char)*(uint32_t *)(param_2 + iVar1 + 4);
    *(char *)(param_1 + iVar2 + 2) = (char)*(uint32_t *)(param_2 + iVar1 + 8);
    *(char *)(param_1 + iVar2 + 3) = (char)*(uint32_t *)(param_2 + iVar1 + 0xc);
    iVar2 = iVar2 + 4;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 0x10;
  } while (-1 < iVar3);
  return;
}

/* @k10d expand_bytes_to_words @ 0x105209d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

uint32_t expand_bytes_to_words(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0x3f;
  iVar1 = 0;
  param_1 = param_1 + 4;
  do {
    *(uint *)(param_2 + iVar1) = (uint)*(byte *)(param_1 + iVar2);
    *(uint *)(param_2 + iVar1 + 4) = (uint)*(byte *)(param_1 + iVar2 + 1);
    *(uint *)(param_2 + iVar1 + 8) = (uint)*(byte *)(param_1 + iVar2 + 2);
    *(uint *)(param_2 + iVar1 + 0xc) = (uint)*(byte *)(param_1 + iVar2 + 3);
    iVar2 = iVar2 + 4;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 0x10;
  } while (-1 < iVar3);
  return 0x100;
}

/* @k10d cls_105d7168_new @ 0x10520a16
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d7168; returns param_1)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d7168 (vtable 0x105d7168, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d7168; returns param_1
 * @end */

cls_105ab830 * cls_105d7168_new(cls_105d7168 *this)

{
  if ((this != NULL) ||
     (this = (cls_105d7168 *)heap_alloc((void *)4), this != NULL)) {
    nv_settings_block_base_new((NvSettingsBlockBase *)this);
    ((cls_105ab830 *)this)->field_0x0 = (uint32_t)&DAT_105d7168;
  }
  return (cls_105ab830 *)this;
}

/* @k10d cls_105d7168_delete @ 0x10520a4a
 * name: verified (structural evidence: stores vtable 0x105d7168 to *this; heap_free(this) under (param_2 & 1))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7168 (vtable 0x105d7168): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7168 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d7168_delete(cls_105d7168 *param_1,uint param_2)

{
  if (param_1 != (cls_105d7168 *)0x0) {
    param_1->field_0x0 = (uint)(uintptr_t)&DAT_105d7168/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_0x10005000 @ 0x10520a80
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x10005000.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_105d7168. It performs a single
 *   call to check_magic_word_pair, passing the constant value 0x10005000 as the argument.
 *   No other operations or side effects are visible in the pseudocode.
 * @end */

void call_helper_with_0x10005000(void)

{
  check_magic_word_pair((void *)0x10005000/*ROM*/);
  return;
}

/* @k10d FUN_10520a94 @ 0x10520a94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 279_settings_handle_manager (address-natural: after call_helper_with_0x10005000 0x10520a80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10520a94(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x108;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffa5d48) = *(uint32_t *)(iVar2 + 0x1000c30c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d copy_64_words_from_rom @ 0x10520aae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

void copy_64_words_from_rom(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x108;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffa5d48) = *(uint32_t *)(iVar2 + 0x10004ffc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d FUN_10520ac8 @ 0x10520ac8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 279_settings_handle_manager (address-natural: after copy_64_words_from_rom 0x10520aae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10520ac8(void)

{
  return 0x8005a2bc/*SDRAM*/;
}

/* @k10d FUN_10520ad0 @ 0x10520ad0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 279_settings_handle_manager (address-natural: after copy_64_words_from_rom 0x10520aae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10520ad0(void)

{
  return 0x10005000/*ROM*/;
}

/* @k10d return_0x84_stub_10520ad8 @ 0x10520ad8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 279_settings_handle_manager (address-natural: after copy_64_words_from_rom 0x10520aae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x84_stub_10520ad8(void)

{
  return 0x84;
}

/* @k10d FUN_10520adc @ 0x10520adc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 279_settings_handle_manager (address-natural: after copy_64_words_from_rom 0x10520aae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10520adc(void)

{
  return 0x8005a2bc/*SDRAM*/;
}

/* @k10d call_two_helpers_with_fixed_args @ 0x10520af4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

void call_two_helpers_with_fixed_args(void)

{
  uint32_t uVar1;
  
  uVar1 = FUN_1052098e((int)(0x1000c310/*ROM*/));
  FUN_105208fa((int)(0x8005a2bc/*SDRAM*/), (int)(uVar1), (int)(0x100));
  return;
}

/* @k10d call_single_sdr_address_10520b22 @ 0x10520b22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with a fixed SDRAM address argument.
 * summary:
 *   The function makes one call to copy_64_bytes_from_words, passing the constant
 *   0x8005a2bc, which lies within the SDRAM region (0x80000000..0x8fffffff). No other
 *   operations, loops, or side effects are visible in this function itself. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_sdr_address_10520b22(uint32_t param_x0, uint32_t param_x1)
{
  copy_64_bytes_from_words(0x8005a2bc/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d call_single_sdram_address_10520b36 @ 0x10520b36
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with a fixed SDRAM address as its argument.
 * summary:
 *   The function makes one call to expand_bytes_to_words, passing the constant 0x8005a2bc,
 *   which lies within the SDRAM region (0x80000000..0x8fffffff). No other operations,
 *   loops, or side effects are visible in this function itself. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_single_sdram_address_10520b36(uint32_t param_x0, uint32_t param_x1)
{
  expand_bytes_to_words(0x8005a2bc/*SDRAM*/, (uint32_t)param_x1);
  return;
}

/* @k10d cls_105d71e4_new @ 0x10520b4a
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d71e4; returns param_1)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d71e4 (vtable 0x105d71e4, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d71e4; returns param_1
 * @end */

cls_105b3d34 * cls_105d71e4_new(cls_105d71e4 *param_1)

{
  if ((param_1 != (cls_105d71e4 *)0x0) ||
     (param_1 = (cls_105d71e4 *)heap_alloc((void *)0x34), (cls_105b3d34 *)param_1 != (cls_105b3d34 *)0x0)) {
    gui_histogram_base_new((GuiHistogramBase *)(uintptr_t)((cls_105b3d34 *)param_1));
    ((cls_105b3d34 *)param_1)->field_0x20 = (uint32_t)&DAT_105d71e4/*ROM*/;
    ((cls_105b3d34 *)param_1)->field_0x28 = 0x120;
    ((cls_105b3d34 *)param_1)->field_0x2a = 0x78;
  }
  return (cls_105b3d34 *)param_1;
}

/* @k10d cls_105d71e4_delete @ 0x10520b8e
 * name: verified (structural evidence: stores vtable 0x105d71e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d71e4 (vtable 0x105d71e4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d71e4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d71e4_delete(cls_105d71e4 *param_1,uint param_2)

{
  if (param_1 != (cls_105d71e4 *)0x0) {
    *(uint32_t *)&param_1->field_0x20 = (uint32_t)&DAT_105d71e4/*ROM*/;
    gui_histogram_base_delete((GuiHistogramBase *)(uintptr_t)((cls_105b3d34 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d issue_sequential_config_commands @ 0x10520bc6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Issues a sequence of configuration commands via gui_histogram_base_draw_bar based
 *   on object state and a dynamic list.
 * summary:
 *   The function checks a flag at offset 4 of the object. If set, it calls
 *   gui_histogram_base_draw_bar multiple times with fixed offsets and parameters. It
 *   then iterates over a list pointed to by offset 0x12, adjusting parameters based on bit
 *   flags in the list items, and issues further commands for each item. The specific
 *   subsystem (display, sensor, etc.) is not identifiable from the code or callees.
 * @end */

void issue_sequential_config_commands(cls_105d71e4 *param_1)

{
  short sVar1;
  uint16_t uVar2;
  byte bVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  byte *pbVar7;
  int iVar8;
  uint16_t *puVar9_h;
  uint32_t auStackY_24[2];   /* grown: written through an alias up to +8 */
  
  
  puVar9_h = (uint16_t *)auStackY_24;
  if (param_1->field_0x4 != 0) {
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)param_1->field_0x0,(uint)(ushort)param_1->field_0x2,
                 0x120,0x78,0);
    sVar1 = param_1->field_0x0;
    uVar6 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 0xe;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x48),(uint)uVar6,0x48,
                 puVar9_h[1],puVar9_h[3]);
    sVar1 = param_1->field_0x0;
    uVar6 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 0xe;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0xd8),(uint)uVar6,0x48,
                 puVar9_h[1],puVar9_h[3]);
    uVar6 = param_1->field_0x0;
    uVar5 = param_1->field_0x2;
    puVar9_h[1] = 2;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)uVar5,0x120,puVar9_h[1],
                 puVar9_h[3]);
    sVar1 = param_1->field_0x2;
    uVar6 = param_1->field_0x0;
    puVar9_h[1] = 2;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)(ushort)(sVar1 + 0x76),0x120,
                 puVar9_h[1],puVar9_h[3]);
    uVar6 = param_1->field_0x0;
    uVar5 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)uVar5,2,puVar9_h[1],
                 puVar9_h[3]);
    sVar1 = param_1->field_0x0;
    uVar6 = param_1->field_0x2;
    puVar9_h[1] = 0x78;
    puVar9_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x11e),(uint)uVar6,2,
                 puVar9_h[1],puVar9_h[3]);
    uVar4 = (uint)*(ushort *)((int)*(uint32_t **)&param_1->field_0x24 + 6);
    pbVar7 = (byte *)**(uint32_t **)&param_1->field_0x24;
    iVar8 = 0;
    uVar6 = param_1->field_0x0 + 4;
    if (uVar4 != 0) {
      do {
        bVar3 = *pbVar7;
        uVar5 = (ushort)bVar3;
        pbVar7 = pbVar7 + 1;
        if ((bVar3 & 1) != 0) {
          uVar5 = uVar5 + 1;
        }
        sVar1 = param_1->field_0x2;
        uVar2 = param_1->field_0x2c;
        puVar9_h[1] = uVar5;
        puVar9_h[3] = uVar2;
        gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar6,(uint)(ushort)((sVar1 - uVar5) + 0x74),2,
                     puVar9_h[1],puVar9_h[3]);
        uVar6 = uVar6 + 1;
        iVar8 = iVar8 + 1;
      } while (iVar8 < (int)uVar4);
    }
  }
  return;
}

/* @k10d copy_stack_bytes_via_helper @ 0x10520d1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 279_settings_handle_manager (address-natural: after issue_sequential_config_commands 0x10520bc6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void copy_stack_bytes_via_helper(int param_1)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_1c;
    uint32_t auStack_18[3];
    uint8_t tail_[4];
  } frame_;
  /* stk_frame (stack0xffffffe0, entry SP - 0x20) is a position in the same stock frame as frame_ (entry SP - 0x1c), not a separate buffer */
  uint8_t *const stk_frame = (uint8_t *)&frame_ - 0x4;
  gui_size_new((GuiSize *)(void *)&frame_.uStack_1c, 0x118, 0x72);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((int)frame_.auStack_18 + iVar2) = *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  gui_size_delete((GuiSize *)(void *)&frame_.uStack_1c, 2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)frame_.auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d cls_105d722c_new @ 0x10520d6e
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d722c; returns param_1)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d722c (vtable 0x105d722c, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d722c; returns param_1
 * @end */

cls_105b3d34 * cls_105d722c_new(cls_105d722c *param_1)

{
  if ((param_1 != (cls_105d722c *)0x0) ||
     (param_1 = (cls_105d722c *)heap_alloc((void *)0x34), (cls_105b3d34 *)param_1 != (cls_105b3d34 *)0x0)) {
    gui_histogram_base_new((GuiHistogramBase *)(uintptr_t)((cls_105b3d34 *)param_1));
    ((cls_105b3d34 *)param_1)->field_0x20 = (uint32_t)&DAT_105d722c/*ROM*/;
    ((cls_105b3d34 *)param_1)->field_0x28 = 0x1e0;
    ((cls_105b3d34 *)param_1)->field_0x2a = 0xa8;
  }
  return (cls_105b3d34 *)param_1;
}

/* @k10d cls_105d722c_delete @ 0x10520db2
 * name: verified (structural evidence: stores vtable 0x105d722c to *this; heap_free(this) under (param_2 & 1))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d722c (vtable 0x105d722c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d722c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d722c_delete(cls_105d722c *param_1,uint param_2)

{
  if (param_1 != (cls_105d722c *)0x0) {
    *(uint32_t *)&param_1->field_0x20 = (uint32_t)&DAT_105d722c/*ROM*/;
    gui_histogram_base_delete((GuiHistogramBase *)(uintptr_t)((cls_105b3d34 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d fill_and_configure_object_regions @ 0x10520dea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Fills a computed memory region with 0x66 and calls gui_histogram_base_draw_bar
 *   multiple times with varying offsets and sizes.
 * summary:
 *   The function checks a flag at param_1+2 and, if set, calls
 *   gui_histogram_base_draw_bar once. If another flag is set, it calculates a pointer
 *   and fills a region with the byte 0x66 in a loop. It then calls
 *   gui_histogram_base_draw_bar seven more times with hardcoded offsets and sizes, and
 *   finally loops over a count stored in the object to call
 *   gui_histogram_base_draw_bar for each entry, adjusting parameters based on byte
 *   values from a pointer array.
 * @end */

void fill_and_configure_object_regions(cls_105d722c *param_1)

{
  short sVar1;
  short sVar2;
  uint16_t uVar3;
  byte bVar4;
  uint8_t *puVar5;
  uint uVar6;
  int iVar7;
  uint8_t *puVar8;
  ushort uVar9;
  int iVar10;
  ushort uVar11;
  byte *pbVar12;
  uint16_t *puVar13_h;
  uint32_t auStackY_28[2];   /* grown: written through an alias up to +8 */
  
  
  puVar13_h = (uint16_t *)auStackY_28;
  if (param_1->field_0x4 != 0) {
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)param_1->field_0x0,(uint)(ushort)param_1->field_0x2,
                 0x1e0,0xa8,0);
    if (param_1->field_0x18 != '\0') {
      iVar7 = (int)(uint)(ushort)param_1->field_0x14 >> 1;
      iVar10 = 0;
      puVar8 = (uint8_t *)
               (((int)(uint)(ushort)param_1->field_0x0 >> 1) +
                (uint)(ushort)param_1->field_0x14 * (uint)(ushort)param_1->field_0x16 +
                iVar7 * ((int)(uint)(ushort)param_1->field_0x16 >> 1) * 2 +
               (uint)(ushort)param_1->field_0x2 * iVar7 + param_1->field_0x4);
      do {
        iVar7 = 0x2f;
        puVar5 = puVar8;
        do {
          *puVar5 = 0x66;
          puVar5[1] = 0x66;
          puVar5[2] = 0x66;
          puVar5[3] = 0x66;
          puVar5[4] = 0x66;
          iVar7 = iVar7 + -1;
          puVar5 = puVar5 + 5;
        } while (-1 < iVar7);
        iVar10 = iVar10 + 1;
        puVar8 = puVar8 + ((int)(uint)(ushort)param_1->field_0x14 >> 1);
      } while (iVar10 < 0xa8);
    }
    uVar11 = param_1->field_0x0;
    uVar9 = param_1->field_0x2;
    puVar13_h[1] = 4;
    puVar13_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar11,(uint)uVar9,0x1e0,puVar13_h[1],
                 puVar13_h[3]);
    sVar1 = param_1->field_0x2;
    uVar11 = param_1->field_0x0;
    puVar13_h[1] = 4;
    puVar13_h[3] = 8;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar11,(uint)(ushort)(sVar1 + 0xa4),0x1e0,
                 puVar13_h[1],puVar13_h[3]);
    uVar11 = param_1->field_0x0;
    uVar9 = param_1->field_0x2;
    puVar13_h[1] = 0xa8;
    puVar13_h[3] = 6;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar11,(uint)uVar9,8,puVar13_h[1],
                 puVar13_h[3]);
    sVar1 = param_1->field_0x0;
    uVar11 = param_1->field_0x2;
    puVar13_h[1] = 0xa8;
    puVar13_h[3] = 4;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x1d8),(uint)uVar11,8,
                 puVar13_h[1],puVar13_h[3]);
    sVar1 = param_1->field_0x0;
    sVar2 = param_1->field_0x2;
    puVar13_h[1] = 0xa0;
    puVar13_h[3] = 0;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x78),(uint)(ushort)(sVar2 + 4),2,
                 puVar13_h[1],puVar13_h[3]);
    sVar1 = param_1->field_0x0;
    sVar2 = param_1->field_0x2;
    puVar13_h[1] = 0xa0;
    puVar13_h[3] = 0;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0xf0),(uint)(ushort)(sVar2 + 4),2,
                 puVar13_h[1],puVar13_h[3]);
    sVar1 = param_1->field_0x0;
    sVar2 = param_1->field_0x2;
    puVar13_h[1] = 0xa0;
    puVar13_h[3] = 0;
    gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)(ushort)(sVar1 + 0x168),(uint)(ushort)(sVar2 + 4),2,
                 puVar13_h[1],puVar13_h[3]);
    uVar6 = (uint)*(ushort *)((int)*(uint32_t **)&param_1->field_0x24 + 6);
    pbVar12 = (byte *)**(uint32_t **)&param_1->field_0x24;
    iVar7 = 0;
    uVar11 = param_1->field_0x0 + 0xc;
    if (uVar6 != 0) {
      do {
        bVar4 = *pbVar12;
        uVar9 = (ushort)bVar4;
        pbVar12 = pbVar12 + 1;
        if ((bVar4 & 1) != 0) {
          uVar9 = uVar9 + 1;
        }
        sVar1 = param_1->field_0x2;
        uVar3 = param_1->field_0x2c;
        puVar13_h[1] = uVar9;
        puVar13_h[3] = uVar3;
        gui_histogram_base_draw_bar((GuiHistogramBase *)(uintptr_t)((int)param_1),(uint)uVar11,(uint)(ushort)((sVar1 - uVar9) + 0xa0),2,
                     puVar13_h[1],puVar13_h[3]);
        uVar11 = uVar11 + 1;
        iVar7 = iVar7 + 1;
      } while (iVar7 < (int)uVar6);
    }
  }
  return;
}

/* @k10d copy_stack_buffer_via_helper @ 0x10520fdc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 279_settings_handle_manager (address-natural: after fill_and_configure_object_regions 0x10520dea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void copy_stack_buffer_via_helper(int param_1)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_1c;
    uint32_t auStack_18[3];
    uint8_t tail_[4];
  } frame_;
  /* stk_frame (stack0xffffffe0, entry SP - 0x20) is a position in the same stock frame as frame_ (entry SP - 0x1c), not a separate buffer */
  uint8_t *const stk_frame = (uint8_t *)&frame_ - 0x4;
  gui_size_new((GuiSize *)(void *)&frame_.uStack_1c, 0x1c8, 0x9c);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((int)frame_.auStack_18 + iVar2) = *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  gui_size_delete((GuiSize *)(void *)&frame_.uStack_1c, 2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)frame_.auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d alloc_dynamic_array_header @ 0x10521030
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte header struct and, if param_2 is nonzero, a backing array of
 *   param_2 ints.
 * summary:
 *   If param_1 is NULL it heap_allocs 0x10 bytes; on success it stores param_2 in the first
 *   word and zeroes the next three words. When param_2 is nonzero it heap_alloc_2s
 *   (param_2<<2) bytes and stores the pointer in the fourth word. Returns the header
 *   pointer (or NULL on allocation failure). The callers are unnamed, so no camera
 *   subsystem role can be inferred.
 * @end */

int * alloc_dynamic_array_header(int *param_1,int param_2)

{
  int iVar1;
  
  if ((param_1 != (int *)0x0) || (param_1 = (int *)heap_alloc((void *)0x10), param_1 != (int *)0x0)) {
    *param_1 = param_2;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    if (param_2 != 0) {
      iVar1 = heap_alloc_2(*param_1 << 2);
      param_1[3] = iVar1;
    }
  }
  return param_1;
}

/* @k10d free_object_if_flag_set_1052107a @ 0x1052107a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1052107a(void *param_1,uint param_2)

{
  if ((param_1 != 0) && (heap_free_2((cls_105c0074 *)*(int *)((int)param_1 + 0xc)), (param_2 & 1) != 0))
  {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d init_0x2f4_byte_object @ 0x105210a8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Allocates or reuses a 0x2f4-byte object, zero-initializes its tail fields, and calls a
 *   secondary initializer.
 * summary:
 *   The function accepts an optional pointer; if NULL, it heap-allocates 0x2f4 bytes. It
 *   then writes specific default values to offsets 0x224 through 0x2f0 (mostly zeros, with
 *   0xffff at 0x2aa-0x2b6 and 0x3002 at 0x2bc). Finally, it calls
 *   init_struct_with_two_buffers with the object pointer and returns the pointer. The
 *   callers are various class constructors, suggesting this is a base-class or shared
 *   initialization routine.
 * @end */

int init_0x2f4_byte_object(void *param_1)

{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x2f4), param_1 != 0)) {
    *(uint32_t *)((int)param_1 + 0x224) = 0;
    *(uint16_t *)((int)param_1 + 0x2aa) = 0xffff;
    *(uint16_t *)((int)param_1 + 0x2ac) = 0xffff;
    *(uint16_t *)((int)param_1 + 0x2ae) = 0xffff;
    *(uint16_t *)((int)param_1 + 0x2b0) = 0xffff;
    *(uint16_t *)((int)param_1 + 0x2b2) = 0xffff;
    *(uint16_t *)((int)param_1 + 0x2b4) = 0xffff;
    *(uint16_t *)((int)param_1 + 0x2b6) = 0xffff;
    *(uint32_t *)((int)param_1 + 0x2b8) = 0;
    *(uint16_t *)((int)param_1 + 700) = 0x3002;
    *(uint16_t *)((int)param_1 + 0x2be) = 0;
    *(uint32_t *)((int)param_1 + 0x2c0) = 0;
    *(uint16_t *)((int)param_1 + 0x2c4) = 0;
    *(uint32_t *)((int)param_1 + 0x2c8) = 0;
    *(uint32_t *)((int)param_1 + 0x2cc) = 0;
    *(uint32_t *)((int)param_1 + 0x2d0) = 0;
    *(uint32_t *)((int)param_1 + 0x2d4) = 0;
    *(uint32_t *)((int)param_1 + 0x2d8) = 0;
    *(uint32_t *)((int)param_1 + 0x2dc) = 0;
    *(uint32_t *)((int)param_1 + 0x2e0) = 0;
    *(uint16_t *)((int)param_1 + 0x2e4) = 0;
    *(uint32_t *)((int)param_1 + 0x2e8) = 0;
    *(uint32_t *)((int)param_1 + 0x2ec) = 0;
    *(uint32_t *)((int)param_1 + 0x2f0) = 0;
    init_struct_with_two_buffers(param_1);
  }
  return (int)param_1;
}

/* @k10d init_struct_with_two_buffers @ 0x10521140
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a struct by zeroing fields, setting defaults, and clearing two embedded
 *   buffers.
 * summary:
 *   The function writes specific default values (0, 0xffff, 0x3002) to various offsets
 *   within the object pointed to by param_1. It sets a pointer at offset 0x224 to point to
 *   offset 0x228. It then calls fill_byte_array twice to clear memory regions at offsets
 *   0x200 (size 0x200) and 0x228 (size 0x80). Finally, it manually zeros the first 0x22
 *   bytes of the region at 0x200 and sets a byte at 0x2a8 to 0.
 * @end */

void init_struct_with_two_buffers(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0x224) = 0;
  *(uint16_t *)((int)param_1 + 0x2aa) = 0xffff;
  *(uint16_t *)((int)param_1 + 0x2ac) = 0xffff;
  *(uint16_t *)((int)param_1 + 0x2ae) = 0xffff;
  *(uint16_t *)((int)param_1 + 0x2b0) = 0xffff;
  *(uint16_t *)((int)param_1 + 0x2b2) = 0xffff;
  *(uint16_t *)((int)param_1 + 0x2b4) = 0xffff;
  *(uint16_t *)((int)param_1 + 0x2b6) = 0xffff;
  *(uint32_t *)((int)param_1 + 0x2b8) = 0;
  *(uint16_t *)((int)param_1 + 700) = 0x3002;
  *(uint16_t *)((int)param_1 + 0x2be) = 0;
  *(uint32_t *)((int)param_1 + 0x2c0) = 0;
  *(uint16_t *)((int)param_1 + 0x2c4) = 0;
  *(uint32_t *)((int)param_1 + 0x2c8) = 0;
  *(uint32_t *)((int)param_1 + 0x2cc) = 0;
  *(uint32_t *)((int)param_1 + 0x2d0) = 0;
  *(uint32_t *)((int)param_1 + 0x2d4) = 0;
  *(uint32_t *)((int)param_1 + 0x2d8) = 0;
  *(uint32_t *)((int)param_1 + 0x2dc) = 0;
  *(uint32_t *)((int)param_1 + 0x2e0) = 0;
  *(uint16_t *)((int)param_1 + 0x2e4) = 0;
  *(uint32_t *)((int)param_1 + 0x2e8) = 0;
  *(uint32_t *)((int)param_1 + 0x2ec) = 0;
  *(uint32_t *)((int)param_1 + 0x2f0) = 0;
  *(void **)((int)param_1 + 0x224) = (void *)((int)param_1 + 0x228);
  fill_byte_array(param_1,0,0x200);
  *(uint8_t *)((int)param_1 + 0x200) = 0;
  *(uint8_t *)((int)param_1 + 0x201) = 0;
  *(uint8_t *)((int)param_1 + 0x202) = 0;
  *(uint8_t *)((int)param_1 + 0x203) = 0;
  *(uint8_t *)((int)param_1 + 0x204) = 0;
  *(uint8_t *)((int)param_1 + 0x205) = 0;
  *(uint8_t *)((int)param_1 + 0x206) = 0;
  *(uint8_t *)((int)param_1 + 0x207) = 0;
  *(uint8_t *)((int)param_1 + 0x208) = 0;
  *(uint8_t *)((int)param_1 + 0x209) = 0;
  *(uint8_t *)((int)param_1 + 0x20a) = 0;
  *(uint8_t *)((int)param_1 + 0x20b) = 0;
  *(uint8_t *)((int)param_1 + 0x20c) = 0;
  *(uint8_t *)((int)param_1 + 0x20d) = 0;
  *(uint8_t *)((int)param_1 + 0x20e) = 0;
  *(uint8_t *)((int)param_1 + 0x20f) = 0;
  *(uint8_t *)((int)param_1 + 0x210) = 0;
  *(uint8_t *)((int)param_1 + 0x211) = 0;
  *(uint8_t *)((int)param_1 + 0x212) = 0;
  *(uint8_t *)((int)param_1 + 0x213) = 0;
  *(uint8_t *)((int)param_1 + 0x214) = 0;
  *(uint8_t *)((int)param_1 + 0x215) = 0;
  *(uint8_t *)((int)param_1 + 0x216) = 0;
  *(uint8_t *)((int)param_1 + 0x217) = 0;
  *(uint8_t *)((int)param_1 + 0x218) = 0;
  *(uint8_t *)((int)param_1 + 0x219) = 0;
  *(uint8_t *)((int)param_1 + 0x21a) = 0;
  *(uint8_t *)((int)param_1 + 0x21b) = 0;
  *(uint8_t *)((int)param_1 + 0x21c) = 0;
  *(uint8_t *)((int)param_1 + 0x21d) = 0;
  *(uint8_t *)((int)param_1 + 0x21e) = 0;
  *(uint8_t *)((int)param_1 + 0x21f) = 0;
  *(uint8_t *)((int)param_1 + 0x220) = 0;
  *(uint8_t *)((int)param_1 + 0x221) = 0;
  fill_byte_array((char *)((int)param_1 + 0x228),0,0x80);
  *(uint8_t *)((int)param_1 + 0x2a8) = 0;
  return;
}

/* @k10d FUN_10521296 @ 0x10521296
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 386 bytes)
 * unit: 279_settings_handle_manager (address-natural: after init_struct_with_two_buffers 0x10521140)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10521296(int param_1,int param_2)

{
  int iVar1;
  
  if (param_1 != param_2) {
    iVar1 = 0x200;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1) = *(uint8_t *)(iVar1 + param_2);
    } while (iVar1 != 0);
    iVar1 = 8;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x200) = *(uint8_t *)(iVar1 + param_2 + 0x200);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x208) = *(uint8_t *)(iVar1 + param_2 + 0x208);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x20c) = *(uint8_t *)(iVar1 + param_2 + 0x20c);
    } while (iVar1 != 0);
    iVar1 = 2;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x210) = *(uint8_t *)(iVar1 + param_2 + 0x210);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x212) = *(uint8_t *)(iVar1 + param_2 + 0x212);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x216) = *(uint8_t *)(iVar1 + param_2 + 0x216);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x21a) = *(uint8_t *)(iVar1 + param_2 + 0x21a);
    } while (iVar1 != 0);
    iVar1 = 2;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x21e) = *(uint8_t *)(iVar1 + param_2 + 0x21e);
    } while (iVar1 != 0);
    iVar1 = 2;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x220) = *(uint8_t *)(iVar1 + param_2 + 0x220);
    } while (iVar1 != 0);
    *(int *)(param_1 + 0x224) = param_1 + 0x228;
    iVar1 = 0x80;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x228) = *(uint8_t *)(iVar1 + param_2 + 0x228);
    } while (iVar1 != 0);
    *(uint8_t *)(param_1 + 0x2a8) = *(uint8_t *)(param_2 + 0x2a8);
    *(uint16_t *)(param_1 + 0x2aa) = *(uint16_t *)(param_2 + 0x2aa);
    *(uint16_t *)(param_1 + 0x2ac) = *(uint16_t *)(param_2 + 0x2ac);
    *(uint16_t *)(param_1 + 0x2ae) = *(uint16_t *)(param_2 + 0x2ae);
    *(uint16_t *)(param_1 + 0x2b0) = *(uint16_t *)(param_2 + 0x2b0);
    *(uint16_t *)(param_1 + 0x2b2) = *(uint16_t *)(param_2 + 0x2b2);
    *(uint16_t *)(param_1 + 0x2b4) = *(uint16_t *)(param_2 + 0x2b4);
    *(uint16_t *)(param_1 + 0x2b6) = *(uint16_t *)(param_2 + 0x2b6);
    *(uint32_t *)(param_1 + 0x2b8) = *(uint32_t *)(param_2 + 0x2b8);
    *(uint16_t *)(param_1 + 700) = *(uint16_t *)(param_2 + 700);
    *(uint16_t *)(param_1 + 0x2be) = *(uint16_t *)(param_2 + 0x2be);
    *(uint32_t *)(param_1 + 0x2c0) = *(uint32_t *)(param_2 + 0x2c0);
    *(uint16_t *)(param_1 + 0x2c4) = *(uint16_t *)(param_2 + 0x2c4);
    *(uint32_t *)(param_1 + 0x2c8) = *(uint32_t *)(param_2 + 0x2c8);
    *(uint32_t *)(param_1 + 0x2cc) = *(uint32_t *)(param_2 + 0x2cc);
    *(uint32_t *)(param_1 + 0x2d0) = *(uint32_t *)(param_2 + 0x2d0);
    *(uint32_t *)(param_1 + 0x2d4) = *(uint32_t *)(param_2 + 0x2d4);
    *(uint32_t *)(param_1 + 0x2d8) = *(uint32_t *)(param_2 + 0x2d8);
    *(uint32_t *)(param_1 + 0x2dc) = *(uint32_t *)(param_2 + 0x2dc);
    *(uint32_t *)(param_1 + 0x2e0) = *(uint32_t *)(param_2 + 0x2e0);
    *(uint16_t *)(param_1 + 0x2e4) = *(uint16_t *)(param_2 + 0x2e4);
    *(uint32_t *)(param_1 + 0x2e8) = *(uint32_t *)(param_2 + 0x2e8);
    *(uint32_t *)(param_1 + 0x2ec) = *(uint32_t *)(param_2 + 0x2ec);
    *(uint32_t *)(param_1 + 0x2f0) = *(uint32_t *)(param_2 + 0x2f0);
  }
  return;
}
