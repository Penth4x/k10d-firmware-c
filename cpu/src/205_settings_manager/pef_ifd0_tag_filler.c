/* ---------------------------------------------------------------------------
 * pef_ifd0_tag_filler.c — PefIfd0TagFiller (cls_105b5c6c, 0x64 bytes: PEF IFD0/IFD1/IFD2 tag value filler incl. 0x0103 Compression), 8 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "pef_ifd0_tag_filler.h"

/* @k10d pef_ifd0_tag_filler_new @ 0x104a1174
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105b5c6c; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5c6c (vtable 0x105b5c6c, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105b5c6c; returns param_1
 * @end */
cls_105b5c6c * pef_ifd0_tag_filler_new(cls_105b5c6c *param_1)

{
  if ((param_1 != (cls_105b5c6c *)0x0) ||
     (param_1 = (cls_105b5c6c *)heap_alloc((void *)100), param_1 != (cls_105b5c6c *)0x0)) {
    cls_105d6c2c_new((cls_105d6c2c *)param_1);
    param_1->field_0x4 = 0x105b5c6c/*ROM*/;
    param_1->field_0x58 = 0;
    param_1->field_0x5c = 0;
    param_1->field_0x60 = 0;
  }
  return param_1;
}

/* @k10d pef_ifd0_tag_filler_delete @ 0x104a11b8
 * name: verified (structural evidence: stores vtable 0x105b5c6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5c6c (vtable 0x105b5c6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5c6c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void pef_ifd0_tag_filler_delete(cls_105b5c6c *param_1,uint param_2)

{
  if (param_1 != (cls_105b5c6c *)0x0) {
    param_1->field_0x4 = 0x105b5c6c/*ROM*/;
    cls_105d6c2c_delete((cls_105d6c2c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d pef_ifd0_tag_filler_fill_tag @ 0x104a11f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_ifd0_tag_filler_fill_tag(cls_105b5c6c *param_1,uint32_t param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    if (param_4 == 0) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[9].adj,
                         param_2,param_1->field_0x58,0);
      return uVar1;
    }
    if (param_4 == 1) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[9].adj,
                         param_2,param_1->field_0x5c,1);
      return uVar1;
    }
    if (param_4 == 2) {
      uVar1 = (((vtbl_entry*)(param_1->field_0x4))[9].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[9].adj,
                         param_2,param_1->field_0x60,0);
      return uVar1;
    }
  }
  return 0;
}

/* @k10d pef_ifd0_tag_filler_prepare @ 0x104a1268
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_ifd0_tag_filler_prepare(cls_105b5c6c *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  (((vtbl_entry*)(param_1->field_0x4))[7].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[7].adj);
  iVar1 = call_helper_and_branch_on_result((cls_105d6c2c *)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x4))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[8].adj);
  }
  return uVar2;
}

/* @k10d pef_ifd0_tag_filler_reset @ 0x104a12ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after pef_ifd0_tag_filler_prepare 0x104a1268)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void pef_ifd0_tag_filler_reset(int param_1)

{
  *(uint32_t *)(param_1 + 0x58) = 0;
  return;
}

/* @k10d pef_ifd0_tag_filler_bind_images @ 0x104a12b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with three different indices and stores the results in consecutive
 *   struct fields.
 * summary:
 *   The function takes a pointer to a struct (param_1), dereferences its first word as an
 *   object pointer, and calls read_struct_field_by_index_104a2a78 three times with that
 *   object and indices 3, 0, and 2. The return values are stored at offsets 0x58, 0x5c, and
 *   0x60 (indices 0x16, 0x17, 0x18) of the struct. It returns 1 unconditionally. The
 *   specific role of the helper and the struct fields is not determinable from the provided
 *   information.
 * @end */
uint32_t pef_ifd0_tag_filler_bind_images(cls_105b5c6c *param_1)

{
  uint32_t uVar1;
  
  uVar1 = read_struct_field_by_index_104a2a78((char*)(param_1) ->field_0x0,3);
  param_1->field_0x58 = uVar1;
  uVar1 = read_struct_field_by_index_104a2a78((char*)(param_1) ->field_0x0,0);
  param_1->field_0x5c = uVar1;
  uVar1 = read_struct_field_by_index_104a2a78((char*)(param_1) ->field_0x0,2);
  param_1->field_0x60 = uVar1;
  return 1;
}

/* @k10d pef_ifd0_tag_filler_on_tag @ 0x104a12f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a 16-bit type field and branches to a handler or a generic dispatcher.
 * summary:
 *   Reads the first ushort of param_2. If it equals 0x103, it calls
 *   pef_ifd0_tag_filler_set_compression and returns 1. Otherwise, it forwards all four arguments to
 *   dispatch_command_by_id_1051c540 and returns its result. The specific subsystem is not
 *   identifiable from the provided callees or constants.
 * @end */
uint32_t pef_ifd0_tag_filler_on_tag(cls_105b5c6c *param_1,ushort *param_2,uint *param_3,uint32_t param_4)

{
  uint32_t uVar1;
  
  if (*param_2 == 0x103) {
    pef_ifd0_tag_filler_set_compression((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
    uVar1 = 1;
  }
  else {
    uVar1 = dispatch_command_by_id_1051c540((cls_105d6c2c *)param_1,param_2,param_3,param_4);
  }
  return uVar1;
}

/* @k10d pef_ifd0_tag_filler_set_compression @ 0x104a131a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a mode index from a struct to a specific parameter value and passes it to a setter
 *   function.
 * summary:
 *   Reads an integer at offset 0x1c of the structure pointed to by param_3. Based on the
 *   value (0, 1, 2, or 3), it selects a corresponding constant (1, 6, 0x8005, or 0xffff).
 *   It then calls write_word_to_dynamic_array with param_2, 0, and the selected constant.
 *   The specific subsystem (e.g., exposure mode, flash mode) is not identifiable from the
 *   code alone.
 * @end */
void pef_ifd0_tag_filler_set_compression(uint32_t param_1,int param_2,int param_3)

{
  int iVar1;
  uint16_t uVar2;
  
  iVar1 = *(int *)(param_3 + 0x1c);
  uVar2 = 1;
  if (iVar1 == 1) {
    uVar2 = 6;
  }
  else if (iVar1 == 3) {
    uVar2 = 0xffff;
  }
  else if (iVar1 == 2) {
    uVar2 = 0x8005;
  }
  else if (iVar1 == 0) {
    uVar2 = 1;
  }
  write_word_to_dynamic_array(param_2,0,uVar2);
  return;
}
