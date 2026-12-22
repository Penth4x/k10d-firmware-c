#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "media_root_mgr.h"
#include "script_file_loader.h"

/* @k10d get_or_init_sram_buffer_104b55a6 @ 0x104b55a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Returns a fixed SDRAM pointer, initializing it once via two unknown callees on first
 *   call.
 * summary:
 *   Checks the global iRam80049350; if zero, sets it to 1 and calls
 *   allocate_and_init_struct_104b5828(0x800492ac) and
 *   prepend_to_singly_linked_list(0x8001073c). Always returns the constant SDRAM address
 *   0x800492ac. The two callees are unnamed, so the specific subsystem role of the buffer
 *   cannot be determined.
 * @end */
ScriptFileLoader *script_file_loader_get_instance(void)
{
  if (iRam80049350 == 0) {
    iRam80049350 = 1;
    script_file_loader_new((ScriptFileLoader *)0x800492ac/*SDRAM*/, __frv_reg_unset(5), __frv_reg_unset(6), (void *)__frv_reg_unset(7));
    prepend_to_singly_linked_list((void *)0x8001073c/*SDRAM*/);
  }
  return (ScriptFileLoader *)0x800492ac/*SDRAM*/;
}

/* @k10d call_helper_with_two_args_104b55d8 @ 0x104b55d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the argument and its successor, returning the helper's boolean
 *   result.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   invoke_virtual_method_with_result, passing the pointer and the next element (param_1 +
 *   1) as the second argument. It returns the boolean value produced by that callee. No
 *   other operations, side effects, or state modifications are visible in this function
 *   itself.
 * @end */
bool script_file_loader_has_script(ScriptFileLoader *self)
{
  bool bVar1;

  bVar1 = script_file_loader_file_exists(self, self->script_path);
  return bVar1;
}

/* @k10d invoke_virtual_method_with_result @ 0x104b55e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object, passing a parameter and a local result pointer,
 *   then conditionally calls a second virtual method with the result.
 * summary:
 *   The function performs a virtual call to slot 5 (offset 0x2c) of the object pointed to
 *   by param_1, passing param_2 and a local stack variable as an output parameter. If the
 *   first call returns non-zero, it performs a second virtual call to slot 6 (offset 0x34)
 *   with the value stored in the local variable. The function returns the boolean result of
 *   the first call. No specific camera subsystem behavior is evident from the pseudocode
 *   alone.
 * @end */
bool script_file_loader_file_exists(ScriptFileLoader *self, void *path)
{
  int iVar1;
  int iVar2;
  uint32_t uStack_c;

  uStack_c = 0;
  iVar1 = *(int *)self->sdfs;
  iVar1 = (((vtbl_entry *)(iVar1))[5].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar1))[5].adj, path, 1, &uStack_c);
  if (iVar1 != 0) {
    iVar2 = *(int *)self->sdfs;
    (((vtbl_entry *)(iVar2))[6].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[6].adj, uStack_c);
  }
  return iVar1 != 0;
}

/* @k10d open_cf_autorun_file @ 0x104b5632
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Opens an AUTORUN file on the CF card via a virtual file interface and registers it.
 * summary:
 *   The function uses a virtual call idiom on the object in param_1 to invoke a method at
 *   vtable offset 0x2c, passing a filename buffer at param_1+0x15 and a mode of 2 (likely
 *   open-for-read). If the first call fails (returns 0), it retries with mode 0. On
 *   success, it calls count_string_bytes(param_2) to process the filename string, then
 *   invokes another virtual method at offset 0x44 to register or associate the file handle
 *   (uStack_c) with the string. Finally, it calls a method at offset 0x34, likely to
 *   finalize or commit the operation. The prior note 'script_open_autorun' aligns with the
 *   'AUTORUN' filename pattern typical of CF card autorun scripts.
 * @end */
void script_file_loader_append_log(ScriptFileLoader *self, char *text)
{
  short sVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint32_t uStack_c;

  uStack_c = 0;
  iVar4 = *(int *)self->sdfs;
  iVar4 = (((vtbl_entry *)(iVar4))[5].fn)
                    ((int)self->sdfs + (int)((vtbl_entry *)(iVar4))[5].adj, self->log_path, 2, &uStack_c);
  piVar2 = (int *)self->sdfs;
  if (iVar4 == 0) {
    (((vtbl_entry *)(*piVar2))[5].fn)
              ((int)piVar2 + (int)((vtbl_entry *)(*piVar2))[5].adj, self->log_path, 0, &uStack_c);
    piVar2 = (int *)self->sdfs;
  }
  else {
    (((vtbl_entry *)(*piVar2))[9].fn)((int)piVar2 + (int)((vtbl_entry *)(*piVar2))[9].adj, uStack_c, 0, 2);
    piVar2 = (int *)self->sdfs;
  }
  iVar3 = *piVar2;
  sVar1 = *(short *)(iVar3 + 0x40);
  iVar4 = count_string_bytes(text);
  (((vtbl_entry *)(iVar3))[8].fn)((int)piVar2 + (int)sVar1, uStack_c, text, iVar4);
  iVar4 = *(int *)self->sdfs;
  (((vtbl_entry *)(iVar4))[6].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar4))[6].adj, uStack_c);
  return;
}

/* @k10d query_object_via_virtual_call_104b56da @ 0x104b56da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
uint32_t script_file_loader_get_script_size(ScriptFileLoader *self, uint32_t *out_size)
{
  uint32_t uVar1;
  int iVar2;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes) */
    cls_105ab468 cStack_2c;  /* +0x00 */
    uint32_t uStack_c;  /* +0x20 */
  } _cfg_2c;

  _cfg_2c.uStack_c = 0;
  sd_file_info_new((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c));
  *out_size = 0;
  iVar2 = *(int *)self->sdfs;
  iVar2 = (((vtbl_entry *)(iVar2))[5].fn)
                    ((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[5].adj, self->script_path, 1, &_cfg_2c.uStack_c);
  if (iVar2 == 0) {
    sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
    uVar1 = 0;
  }
  else {
    iVar2 = sdfs_locked_stat(self->sdfs, self->script_path, &_cfg_2c.cStack_2c);
    if (iVar2 == 0) {
      iVar2 = *(int *)self->sdfs;
      (((vtbl_entry *)(iVar2))[6].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[6].adj, _cfg_2c.uStack_c);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
      uVar1 = 0;
    }
    else {
      *out_size = _cfg_2c.cStack_2c.field_0x10;
      iVar2 = *(int *)self->sdfs;
      (((vtbl_entry *)(iVar2))[6].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[6].adj, _cfg_2c.uStack_c);
      sd_file_info_delete((SdFileInfo *)(uintptr_t)(&_cfg_2c.cStack_2c), 2);
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d invoke_virtual_write_and_cleanup @ 0x104b5794
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
uint32_t script_file_loader_read_script(ScriptFileLoader *self, int buf, int len)
{
  uint32_t uVar1;
  int iVar2;
  uint32_t uStack_c;

  uStack_c = 0;
  iVar2 = *(int *)self->sdfs;
  iVar2 = (((vtbl_entry *)(iVar2))[5].fn)
                    ((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[5].adj, self->script_path, 1, &uStack_c);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else {
    iVar2 = *(int *)self->sdfs;
    iVar2 = (((vtbl_entry *)(iVar2))[7].fn)
                      ((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[7].adj, uStack_c, buf, len);
    if (iVar2 == 0) {
      iVar2 = *(int *)self->sdfs;
      (((vtbl_entry *)(iVar2))[6].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[6].adj, uStack_c);
      uVar1 = 0;
    }
    else {
      *(uint8_t *)(buf + len) = 0;
      iVar2 = *(int *)self->sdfs;
      (((vtbl_entry *)(iVar2))[6].fn)((int)self->sdfs + (int)((vtbl_entry *)(iVar2))[6].adj, uStack_c);
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d allocate_and_init_struct_104b5828 @ 0x104b5828
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xa4-byte structure, zero-initializes its fields, and populates it with
 *   data from two string sources.
 * summary:
 *   The function allocates a 0xa4-byte block from the heap if param_1 is NULL. It
 *   initializes the first field from a global pointer (via media_root_mgr_get_instance) and
 *   zero-fills two 15-byte arrays at offsets 0x04 and 0x54. It then calls
 *   format_string_to_buffer_10545140 twice to copy data from static strings at 0x105b87dc
 *   and 0x105b87ec into the structure, using a context object managed by
 *   heap_alloc_one_byte_1045926e/9a/82. The role of the specific data being copied is not
 *   determinable from the provided callees.
 * @end */
ScriptFileLoader *script_file_loader_new(ScriptFileLoader *self, uint32_t param_2, uint32_t param_3, void *param_4)
{
  int iVar1;
  int iVar2;
  void *pvVar3;
  uint8_t uStack_9;

  if ((self != (ScriptFileLoader *)0x0) ||
     (self = (ScriptFileLoader *)heap_alloc((void *)0xa4), self != (ScriptFileLoader *)0x0)) {
    camera_model_info_new((int)&uStack_9);
    iVar2 = media_root_mgr_get_instance();
    iVar1 = 0;
    self->sdfs = *(SdFsLocked **)(iVar2 + 0xc);
    iVar2 = 0xf;
    do {
      self->script_path[iVar1] = 0;
      self->log_path[iVar1] = 0;
      self->script_path[iVar1 + 1] = 0;
      self->log_path[iVar1 + 1] = 0;
      self->script_path[iVar1 + 2] = 0;
      self->log_path[iVar1 + 2] = 0;
      self->script_path[iVar1 + 3] = 0;
      self->log_path[iVar1 + 3] = 0;
      self->script_path[iVar1 + 4] = 0;
      self->log_path[iVar1 + 4] = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 5;
    } while (-1 < iVar2);
    pvVar3 = (void *)camera_model_info_get_model_id((uint32_t)(&uStack_9));
    format_string_to_buffer_10545140((uint8_t *)self->script_path, (char *)0x105b87dc/*ROM*/, pvVar3, param_4);
    pvVar3 = (void *)camera_model_info_get_model_id((uint32_t)(&uStack_9));
    format_string_to_buffer_10545140((uint8_t *)self->log_path, (char *)0x105b87ec/*ROM*/, pvVar3, param_4);
    camera_model_info_delete(&uStack_9, 2);
  }
  return self;
}

/* @k10d free_heap_if_flag_set_104b58f2 @ 0x104b58f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
void script_file_loader_delete(ScriptFileLoader *self, uint param_2)
{
  if ((self != (ScriptFileLoader *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
