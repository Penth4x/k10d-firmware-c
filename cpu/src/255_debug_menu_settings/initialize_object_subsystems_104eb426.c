/* @k10d initialize_object_subsystems_104eb426 @ 0x104eb426
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes multiple heap objects and registers them with a parent
 *   structure.
 * summary:
 *   The function allocates several blocks of memory (0x18, 0x400, 0x24 bytes) and stores
 *   their pointers in fields of the object pointed to by param_1. It calls constructors
 *   (cls_105bfd6c_new, cls_10621600_new, cls_105d8ab4_new) for some of these blocks and
 *   invokes virtual methods on them. It also calls 0x104e32b0 to register these new objects
 *   with param_2 using specific IDs (0x4002, 0x4003, 0x4009). The specific roles of these
 *   objects are not clear from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sys_param_mgr.h"
#include "shooting_param_mgr.h"
#include "sys_buf_state_ops_a.h"
#include "state_buf_ops_a.h"
#include "sys_buf_state_ops_b.h"

void initialize_object_subsystems_104eb426(int param_1,uint32_t param_2,uint32_t param_3)

{
  void *pv_alloc_;
  int iVar1;
  uint32_t uVar2;
  cls_105bfd6c *pcVar3;
  cls_10621600 *pcVar4;
  cls_105d8ab4 *pcVar5;
  uint32_t uVar6;
  pv_alloc_ = heap_alloc((void *)0x18);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    alloc_and_zero_small_struct_104e125e((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x1c) = iVar1;
  uVar2 = heap_alloc_2(0x400);
  *(uint32_t *)(param_1 + 0x28) = uVar2;
  uVar2 = heap_alloc_2(0x400);
  *(uint32_t *)(param_1 + 0x2c) = uVar2;
  iVar1 = *(int *)(param_1 + 0x1c);
  if (iVar1 != 0) {
    uVar6 = *(uint32_t *)(param_1 + 0x28);
    FUN_104e1294((uint32_t *)(iVar1), (uint)(uVar6), (uint)(uVar2), (uint32_t)(0x100), (uint8_t)(1));   /* stack args: stock stores them at @(r15+3) */
  }
  pcVar3 = (cls_105bfd6c *)heap_alloc((void *)0x24);
  if (pcVar3 == (cls_105bfd6c *)0x0) {
    pcVar3 = (cls_105bfd6c *)0x0;
  }
  else {
    cls_105bfd6c_new(pcVar3);
  }
  *(cls_105bfd6c **)(param_1 + 0x84) = pcVar3;
  if (pcVar3 != (cls_105bfd6c *)0x0) {
    (((vtbl_entry*)(pcVar3->field_0x8))[5].fn)
              ((int)&pcVar3->field_0x0 + (int)((vtbl_entry*)(pcVar3->field_0x8))[5].adj,
               *(uint32_t *)(param_1 + 0x1c),param_3);
  }
  FUN_104e32b0((int)(param_2), (uint)(0x4002), (int)(*(uint32_t *)(param_1 + 0x84)));
  pcVar4 = (cls_10621600 *)heap_alloc((void *)0x24);
  if (pcVar4 == (cls_10621600 *)0x0) {
    pcVar4 = (cls_10621600 *)0x0;
  }
  else {
    cls_10621600_new(pcVar4);
  }
  *(cls_10621600 **)(param_1 + 0x88) = pcVar4;
  if (pcVar4 != (cls_10621600 *)0x0) {
    (((vtbl_entry*)(pcVar4->field_0x8))[5].fn)
              ((int)&pcVar4->field_0x0 + (int)((vtbl_entry*)(pcVar4->field_0x8))[5].adj,
               *(uint32_t *)(param_1 + 0x1c),param_3);
  }
  FUN_104e32b0((int)(param_2), (uint)(0x4003), (int)(*(uint32_t *)(param_1 + 0x88)));
  pcVar5 = (cls_105d8ab4 *)heap_alloc((void *)0x24);
  if (pcVar5 == (cls_105d8ab4 *)0x0) {
    pcVar5 = (cls_105d8ab4 *)0x0;
  }
  else {
    cls_105d8ab4_new(pcVar5);
  }
  *(cls_105d8ab4 **)(param_1 + 0x8c) = pcVar5;
  /* dropped-null-guard FIX (d329): the decompiler dropped the `if (pcVar5 != 0)` guard that both
   * pcVar3 and pcVar4 have before their IDENTICAL vtable[5] calls. When heap_alloc returns 0 for
   * these debug-menu subsystems (pool empty/reserved — expected, and the two prior objects are
   * null-guarded), the unguarded call dereferenced a null object -> call to a null fn pointer
   * -> MENU LAYER-6 crash. Restore the guard to match pcVar3/pcVar4. */
  if (pcVar5 != (cls_105d8ab4 *)0x0) {
    (((vtbl_entry*)(pcVar5->field_0x8))[5].fn)
              ((int)&pcVar5->field_0x0 + (int)((vtbl_entry*)(pcVar5->field_0x8))[5].adj,
               *(uint32_t *)(param_1 + 0x1c),param_3);
  }
  FUN_104e32b0((int)(param_2), (uint)(0x4009), (int)(*(uint32_t *)(param_1 + 0x8c)));
  return;
}
