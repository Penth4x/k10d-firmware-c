/* Target #146 Phase A: SysParamMgr (293_system_parameter_manager) verbatim consolidation (45 -> 1).
 * 0x10534bc6..0x10536214 consolidated from cpu/src/293_system_parameter_manager/.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sys_param_mgr.h"
#include "shooting_param_mgr.h"
#include "usb_tx_ep_base.h"
#include "usb_buf_util.h"
#include "usb_reg_bitfield.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_xfer_buf.h"
#include "img_proc_subsys_mgr.h"
#include "media_root_mgr.h"
#include "sdfs_locked.h"
#include "sd_file_info.h"
#include "usb_msc_block_dev.h"
#include "shooting_ctrl_ops_b.h"
#include "sys_buf_state_ops_a.h"
#include "sys_buf_state_ops_b.h"
#include "state_buf_ops_b.h"

/* @k10d alloc_sysparam_store_if_null @ 0x10534bc6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * @end */

void alloc_sysparam_store_if_null(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_sysparam_store_if_owned @ 0x10534bda
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Frees a heap-allocated system parameter store object when the ownership flag is set.
 * summary:
 *   Checks that param_1 is non-NULL and that bit 0 of param_2 is set, then calls heap_free
 *   on param_1. This is the non-deleting free path for a system parameter store object,
 *   mirroring the cls_106210ec_delete pattern where flags&1 indicates the object owns its
 *   heap block. No vtable reset or member destruction is performed here.
 * @end */

void free_sysparam_store_if_owned(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_106210ec_new @ 0x10534bf2
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x106210ec; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_106210ec (vtable 0x106210ec, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x106210ec; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x10534c14) overlaps instruction at (ram,0x10534c12)
    */

cls_106210ec *
cls_106210ec_new(cls_106210ec *param_1,int param_2,int param_3,uint32_t param_4,uint32_t param_5
                ,int param_6,int param_7)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  
  if ((param_1 != (cls_106210ec *)0x0) ||
     (param_1 = (cls_106210ec *)heap_alloc((void *)0x40), param_1 != (cls_106210ec *)0x0)) {
    usb_tx_ep_base_new((UsbTxEpBase *)(uintptr_t)((cls_105b7458 *)param_1),param_6,param_7);
    param_1->field_0x0 = 0x106210ec;
    iVar3 = param_2 * 4;
    param_1->field_0x10 = *(uint32_t *)(DAT_8005b158/*SDRAM*/ + iVar3);
    param_1->field_0x14 = param_3;
    param_1->field_0x18 = param_4;
    param_1->field_0x1c = param_5;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
    param_1->field_0x30 = *(uint32_t *)(iVar3 + 0x106210e4);
    uVar1 = *(uint *)(iVar3 + 0x106210dc);
    param_1->field_0x34 = uVar1;
    uVar4 = *(uint *)(iVar3 + 0x106210e4);
    param_1->field_0x38 = uVar4;
    param_1->field_0x3c = 0;
    param_1->field_0x24 = uVar4;
    if (uVar4 < uVar1) {
      param_1->field_0x24 = param_1->field_0x34;
    }
    iVar3 = usb_buf_div_pow2(param_1->field_0x24,4,1);
    uVar2 = heap_alloc_2(iVar3 << 2);
    param_1->field_0x20 = uVar2;
    usb_buf_zero((uint32_t *)(uVar2),(uint)(param_1->field_0x24),(uint32_t)(0));
  }
  return param_1;
}

/* @k10d cls_106210ec_delete @ 0x10534cc6
 * name: verified (structural evidence: stores vtable 0x106210ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_106210ec (vtable 0x106210ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x106210ec to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_106210ec_delete(cls_106210ec *param_1,uint param_2)

{
  if (param_1 != (cls_106210ec *)0x0) {
    param_1->field_0x0 = 0x106210ec;
    usb_tx_ep_base_delete((UsbTxEpBase *)(uintptr_t)((cls_105b7458 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d reset_sysparam_store_state @ 0x10534cfc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Resets internal counters and pointers in the system parameter store object and
 *   reinitializes linked list heads.
 * summary:
 *   The function clears fields at offsets 0x28, 0x2c, and 0x3c of the object passed in
 *   param_1. It calls call_helper_with_param_and_field5 on the pointer at offset 0x18, then
 *   updates the pointers at offsets 0x18 and 0x1c to point to their respective next
 *   elements (effectively advancing or resetting linked list heads). It also calls
 *   merge_masked_word_fields with arguments derived from the object at offset 0x18. Given
 *   the module context (system_parameter_store) and neighboring functions like
 *   initialize_sysparam_flag_if_empty, this appears to be a reset or re-initialization
 *   routine for the parameter store structure.
 * @end */

uint32_t reset_sysparam_store_state(cls_106210ec *param_1)

{
  param_1->field_0x2c = 0;
  param_1->field_0x28 = 0;
  usb_ep_ctrl_reg_apply_default((UsbEpCtrlReg *)(uintptr_t)((uint32_t *)(param_1->field_0x18)));
  **(uint32_t **)param_1->field_0x18 = ((uint32_t *)param_1->field_0x18)[1];
  **(uint32_t **)param_1->field_0x1c = ((uint32_t *)param_1->field_0x1c)[1];
  usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)param_1->field_0x18),0,((uint32_t *)param_1->field_0x18)[0xe]);
  param_1->field_0x3c = 0;
  return 1;
}

/* @k10d set_sysparam_store_mode @ 0x10534d50
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on the object and updates a mode field based on a parameter.
 * summary:
 *   This function is virtual method slot 2 of class cls_106210ec. It first calls virtual
 *   slot 3 (offset 0x2c) on the object. It then copies the value from offset 0x1c
 *   (param_1[0xe]) to offset 0x18 (param_1[0xc]). If param_2 is 1, it instead copies the
 *   value from offset 0x1a (param_1[0xd]) to offset 0x18. Given the module context
 *   (system_parameter_store), this likely sets a configuration mode or state flag within
 *   the system parameter structure.
 * @end */

void set_sysparam_store_mode(cls_106210ec *param_1,int param_2)

{
  (((vtbl_entry*)(param_1->field_0x0))[5].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2);
  param_1->field_0x30 = param_1->field_0x38;
  if (param_2 == 1) {
    param_1->field_0x30 = param_1->field_0x34;
  }
  return;
}

/* @k10d check_sysparam_store_condition @ 0x10534d84
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Evaluates a condition on a nested object and updates the parent's state flags and
 *   pointer.
 * summary:
 *   This function is virtual slot 3 of cls_106210ec. It reads a pointer from offset 0x1c of
 *   the object and checks two bitmasks. If the condition is met, it calls
 *   merge_masked_word_fields, then reads another pointer from offset 0x14 and extracts a
 *   shifted value. Depending on the value and the state at offset 0x2c, it either calls
 *   copy_aligned_word_block or append_bytes_to_dynamic_buffer, and potentially clears the
 *   pointer at 0x2c and sets the flag at 0x3c to 2. It returns 1 if the state was updated,
 *   0 otherwise.
 * @end */

/* WARNING: Instruction at (ram,0x10534e1e) overlaps instruction at (ram,0x10534e1c)
    */

uint32_t check_sysparam_store_condition(cls_106210ec *param_1, uint32_t param_2, uint32_t param_3)
{
  uint uVar1;
  int iVar2;
  uint32_t *puVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  
  puVar3 = (uint32_t *)param_1->field_0x1c;
  uVar5 = 0;
  if ((*(uint *)*puVar3 & puVar3[8]) != 0 && (*(uint *)*puVar3 & puVar3[6]) != 0) {
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)(puVar3),0,puVar3[8]);
    puVar3 = (uint32_t *)param_1->field_0x14;
    uVar1 = (*(uint *)*puVar3 & puVar3[5]) >> (puVar3[6] & 0x1f);
    if (uVar1 == 0) {
      if ((param_1->field_0x2c != 0) && (*(int *)(param_1->field_0x2c + 0xc) != 0)) {
        param_1->field_0x2c = 0;
        uVar5 = 1;
        param_1->field_0x3c = 2;
      }
    }
    else {
      iVar4 = param_1->field_0x2c;
      if (iVar4 == 0) {
        param_1->field_0x28 = uVar1;
        usb_buf_read_fifo32((uint32_t *)(param_1->field_0x20),(uint32_t *)(param_1->field_0x10), (uint)((uint32_t)param_3));
        return 0;
      }
      iVar6 = *(int *)(iVar4 + 4);
      iVar2 = *(int *)(iVar4 + 0xc);
      iVar4 = usb_xfer_buf_write_from_fifo((UsbXferBuf *)(uintptr_t)((int *)(iVar4)),(uint32_t *)(param_1->field_0x10),(uint)(uVar1));
      if ((iVar6 - iVar2 == iVar4) || (uVar1 < (uint)param_1->field_0x30)) {
        param_1->field_0x2c = 0;
        uVar5 = 1;
        param_1->field_0x3c = 2;
      }
    }
    uVar1 = ((uint32_t *)param_1->field_0x1c)[6];
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)param_1->field_0x1c),uVar1,uVar1);
  }
  return uVar5;
}

/* @k10d apply_sysparam_override @ 0x10534e7e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Applies a system parameter override from a data buffer to the config struct, clearing
 *   the pending flag on success.
 * summary:
 *   If param_2 is zero, it calls merge_masked_word_fields on a member at offset 0x18.
 *   Otherwise, it sets a flag at 0x3c, stores param_3 at 0x2c, and if a pending value
 *   exists at 0x28, calls advance_buffer_pointer to process the override. If the result
 *   indicates completion (param_3[1] == param_3[3]), it clears the pending state and flag.
 *   It also checks a bit in a status word at 0x1c and calls merge_masked_word_fields if
 *   set. Returns a status code (1, 2, or 4).
 * @end */

uint32_t apply_sysparam_override(cls_106210ec *param_1,int param_2,int *param_3)

{
  uint32_t *puVar1;
  uint uVar2;
  uint32_t uVar3;
  
  if (param_2 == 0) {
    uVar3 = 4;
    uVar2 = ((uint32_t *)param_1->field_0x18)[7];
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)param_1->field_0x18),uVar2,uVar2);
  }
  else {
    param_1->field_0x3c = 1;
    param_1->field_0x2c = (uintptr_t)(param_3);
    uVar3 = 1;
    if ((param_1->field_0x28 != 0) && (param_3 != (int *)0x0)) {
      usb_xfer_buf_write_words((UsbXferBuf *)(uintptr_t)(param_3),(uint32_t *)param_1->field_0x20,param_1->field_0x28);
      param_1->field_0x28 = 0;
      if (param_3[1] == param_3[3]) {
        param_1->field_0x2c = 0;
        uVar3 = 2;
        param_1->field_0x3c = 0;
      }
      puVar1 = (uint32_t *)param_1->field_0x1c;
      uVar2 = puVar1[6];
      if ((*(uint *)*puVar1 & uVar2) != 0) {
        usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)(puVar1),uVar2,uVar2);
      }
    }
  }
  return uVar3;
}

/* @k10d FUN_10534f08 @ 0x10534f08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 293_system_parameter_manager (address-natural: after apply_sysparam_override 0x10534e7e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10534f08(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = *(uint32_t *)(param_1 + 0x3c);
  *(uint32_t *)(param_1 + 0x3c) = 0;
  return uVar1;
}

/* @k10d copy_sysparam_defaults @ 0x10534f14
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Copies two 32-bit default values from ROM into the system parameter store structure.
 * summary:
 *   The function writes the 32-bit values at ROM addresses 0x105b8d14 and 0x105b8d18 into
 *   the SDRAM locations 0x8005b158 and 0x8005b15c. It has no callees and performs no
 *   conditional logic. Given the module context (system_parameter_store) and the
 *   neighboring function initialize_sysparam_flag_if_empty, this likely initializes
 *   specific fields of the system parameter configuration structure with factory defaults.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t copy_sysparam_defaults(uint32_t param_1)

{
  _DAT_8005b158/*SDRAM*/ = _DAT_105b8d14/*ROM*/;
  _DAT_8005b15c/*SDRAM*/ = _DAT_105b8d18/*ROM*/;
  return param_1;
}

/* @k10d get_sysparam_store_instance @ 0x10534f32
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Lazily initializes and returns a pointer to the system parameter store object.
 * summary:
 *   Checks the initialization flag at 0x8005b1d0; if unset, sets it to 1, constructs the
 *   store object at 0x8005b160 via cls_1062112c_new, and calls
 *   prepend_to_singly_linked_list with a parameter pointer. Returns the address of the
 *   store object (0x8005b160) in all cases. This acts as a singleton accessor for the
 *   system parameter configuration module.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_sysparam_store_instance(void)

{
  if (_DAT_8005b1d0 == 0) {
    _DAT_8005b1d0 = 1;
    cls_1062112c_new((cls_1062112c *)0x8005b160);
    prepend_to_singly_linked_list((void *)0x80014908);
  }
  return 0x8005b160;
}

/* @k10d initialize_sysparam_flag_if_empty @ 0x10534f6a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Parses SYSPARAM.TXT and sets the initialized flag if the flag byte is zero.
 * summary:
 *   Checks if the first byte of the parameter struct is null. If so, it calls two unknown
 *   setup functions, then calls debug_mode_wrapper. If that returns non-zero, it calls
 *   parse_sysparam_store_sections to load the factory engineering configuration and sets
 *   the flag byte to 1. This acts as a lazy initialization guard for the system parameter
 *   store.
 * @end */

void initialize_sysparam_flag_if_empty(char *param_1)

{
  int iVar1;
  
  if (*param_1 == '\0') {
    img_proc_subsys_mgr_get_instance();
    iVar1 = debug_mode_wrapper();
    if (iVar1 != 0) {
      parse_sysparam_store_sections((int)param_1);
      *param_1 = '\x01';
    }
  }
  return;
}

/* @k10d read_sysparam_byte @ 0x10534f9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * @end */

uint8_t read_sysparam_byte(uint8_t *param_1)

{
  return *param_1;
}

/* @k10d get_sysparam_store_byte @ 0x10534fa0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Returns a byte from the SYSPARAM store config struct at an index, gated by a validity
 *   check.
 * summary:
 *   Calls read_sysparam_byte(param_1) to check if the store is valid/initialized. If non-
 *   zero, it maps the 32-bit param_2 (0-30) to an index (1-31) and returns the byte at
 *   param_1[index]. If invalid or index out of range, returns 0. Part of the
 *   system_parameter_store module which manages SYSPARAM.TXT configuration.
 * @end */

uint8_t get_sysparam_store_byte(uint8_t *param_1,uint32_t param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  cVar1 = read_sysparam_byte(param_1);
  if (cVar1 != '\0') {
    switch(param_2) {
    case 0:
      iVar3 = 1;
      break;
    case 1:
      iVar3 = 2;
      break;
    case 2:
      iVar3 = 3;
      break;
    case 3:
      iVar3 = 4;
      break;
    case 4:
      iVar3 = 5;
      break;
    case 5:
      iVar3 = 6;
      break;
    case 6:
      iVar3 = 7;
      break;
    case 7:
      iVar3 = 8;
      break;
    case 8:
      iVar3 = 9;
      break;
    case 9:
      iVar3 = 10;
      break;
    case 10:
      iVar3 = 0xb;
      break;
    case 0xb:
      iVar3 = 0xc;
      break;
    case 0xc:
      iVar3 = 0xd;
      break;
    case 0xd:
      iVar3 = 0xe;
      break;
    case 0xe:
      iVar3 = 0xf;
      break;
    case 0xf:
      iVar3 = 0x10;
      break;
    case 0x10:
      iVar3 = 0x11;
      break;
    case 0x11:
      iVar3 = 0x12;
      break;
    case 0x12:
      iVar3 = 0x13;
      break;
    case 0x13:
      iVar3 = 0x14;
      break;
    case 0x14:
      iVar3 = 0x15;
      break;
    case 0x15:
      iVar3 = 0x16;
      break;
    case 0x16:
      iVar3 = 0x17;
      break;
    case 0x17:
      iVar3 = 0x18;
      break;
    case 0x18:
      iVar3 = 0x19;
      break;
    case 0x19:
      iVar3 = 0x1a;
      break;
    case 0x1a:
      iVar3 = 0x1b;
      break;
    case 0x1b:
      iVar3 = 0x1c;
      break;
    case 0x1c:
      iVar3 = 0x1d;
      break;
    case 0x1d:
      iVar3 = 0x1e;
      break;
    case 0x1e:
      iVar3 = 0x1f;
      break;
    default:
      goto LAB_1053503e;
    }
    uVar2 = param_1[iVar3];
  }
LAB_1053503e:
  return uVar2;
}

/* @k10d set_sysparam_store_entry @ 0x10535046
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit value into a bounded array field of the system parameter store struct.
 * summary:
 *   The function checks if param_2 is less than 10 and, if so, stores param_3 at offset
 *   0x44 plus param_2*4 within the structure pointed to by param_1. It belongs to the
 *   system_parameter_store module, which manages configuration data parsed from
 *   SYSPARAM.TXT. The specific field at offset 0x44 is likely one of the store
 *   configuration arrays (e.g., STOREPREBAYER, STOREGEN, etc.), but the exact semantic
 *   meaning of the index is not determinable from the pseudocode alone.
 * @end */

void set_sysparam_store_entry(int param_1,int param_2,uint32_t param_3)

{
  if (param_2 < 10) {
    *(uint32_t *)(param_1 + 0x44 + param_2 * 4) = param_3;
  }
  return;
}

/* @k10d read_sysparam_store_entry @ 0x10535056
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from a fixed-offset array in the SYSPARAM config struct, returning
 *   0 if the index is out of range.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If the index is
 *   less than 10, it returns the 32-bit value at offset 0x44 + index*4 from the base
 *   pointer. Otherwise, it returns 0. It is part of the system_parameter_store module,
 *   which manages factory engineering settings parsed from SYSPARAM.TXT.
 * @end */

uint32_t read_sysparam_store_entry(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 10) {
    uVar1 = *(uint32_t *)(param_1 + 0x44 + param_2 * 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d parse_sysparam_store_sections @ 0x10535068
 * name: verified (structural evidence: decomp + d314 proof: debug fw reads+parses SYSPARAM.TXT at boot, sets flags, boots normally; stores fire at capture time)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Reads SYSPARAM.TXT from the card root and parses its [SPn] sections + tokens into the
 *   sensor/store config struct. Factory engineering backdoor controlling raw-sensor/AFE/ADC
 *   behaviour and artifact stores.
 * summary:
 *   VERIFIED: decomp + d314 proof: debug fw reads+parses SYSPARAM.TXT at boot, sets flags,
 *   boots normally; stores fire at capture time
 * @end */

/* WARNING: Instruction at (ram,0x1053513c) overlaps instruction at (ram,0x1053513a)
    */

void parse_sysparam_store_sections(int param_1)

{
  struct {   /* the stock frame: SP-0xbd0 .. SP+0x0, every local at its stock offset */
    char *pcStack_bd0;
    char *pcStack_bcc;
    char *pcStack_bc8;
    uint8_t _pad_c[12];
    int iStack_bb8;
    uint8_t _pad_1c[4];
    uint32_t uStack_bb0;
    char acStack_bac[128];
    char acStack_b2c[128];
    uint8_t auStack_aac[128];
    uint8_t auStack_a2c[128];
    uint8_t auStack_9ac[2432];
    cls_105ab468 cStack_2c;
    uint32_t uStack_c;
    uint8_t _pad_bc8[8];
  } _frm;
  char cVar1;
  bool bVar2;
  bool bVar3;
  int *piVar4;
  char *pcVar5;
  int iVar6;
  char *pcVar7;
  ushort uVar9;
  uint32_t uVar8;
  uint16_t uVar10;
  int iVar11;
  bool bVar12;
  
  iVar6 = media_root_mgr_get_instance();
  piVar4 = *(int **)(iVar6 + 0xc);
  _frm.uStack_c = 0;
  _frm.uStack_bb0 = (uint32_t)(&_frm.cStack_2c);
  sd_file_info_new((SdFileInfo *)(uintptr_t)((void*)(_frm.uStack_bb0)));
  iVar6 = sdfs_locked_stat((SdFsLocked *)(uintptr_t)(piVar4), s_S_TC__SYSPARAM_TXT_10621139 + 3, (void*)(_frm.uStack_bb0));
  if (iVar6 != 0) {
    _frm.iStack_bb8 = _frm.cStack_2c.field_0x10;
    if (0x400 < _frm.cStack_2c.field_0x10) {
      _frm.iStack_bb8 = 0x400;
    }
    iVar6 = (((vtbl_entry*)(*piVar4))[5].fn)
                      ((int)((vtbl_entry*)(*piVar4))[5].adj + (int)piVar4,s_C__SYSPARAM_TXT_1062114c,1,
                       &_frm.uStack_c);
    if (iVar6 != 0) {
      pcVar7 = (char *)heap_alloc_2(_frm.iStack_bb8);
      if (pcVar7 != (char *)0x0) {
        iVar6 = 0x80;
        do {
          iVar11 = iVar6 + -1;
          _frm.acStack_bac[iVar6 + -1] = s_C__SYSPARAM_TXT_1062114c[iVar6 + 0xf];
          iVar6 = iVar11;
        } while (iVar11 != 0);
        iVar6 = (((vtbl_entry*)(*piVar4))[7].fn)
                          ((int)((vtbl_entry*)(*piVar4))[7].adj + (int)piVar4,_frm.uStack_c,pcVar7,_frm.iStack_bb8)
        ;
        if (iVar6 != 0) {
          bVar2 = false;
          bVar3 = false;
          iVar6 = 0;
          _frm.pcStack_bcc = pcVar7;
          if (pcVar7 < pcVar7 + _frm.iStack_bb8) {
            do {
              cVar1 = *_frm.pcStack_bcc;
              if (cVar1 == '#') break;
              if (cVar1 == '[') {
                _frm.pcStack_bc8 = _frm.acStack_bac;
                bVar2 = true;
                pcVar5 = (char *)0x0;
                iVar11 = -0xbbc;
LAB_105359c6:
                *(char **)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xbc8)) + 0x0) + iVar11) = pcVar5;
              }
              else {
                if (cVar1 == ']') {
                  *_frm.pcStack_bc8 = '\0';
                  bVar2 = false;
                  bVar3 = true;
                  iVar6 = 0;
                  pcVar5 = _frm.acStack_b2c;
                  iVar11 = -0xbc8;
                  goto LAB_105359c6;
                }
                if (bVar2) {
                  iVar11 = -0xbc0;
                  *_frm.pcStack_bc8 = cVar1;
                  pcVar5 = _frm.pcStack_bc8 + 1;
                  goto LAB_105359c6;
                }
                if (((cVar1 != '\r') && (cVar1 != '\n')) && (cVar1 != ' ')) {
                  if (bVar3) {
                    if (cVar1 == ',') {
                      iVar11 = -0xbc8;
                      *_frm.pcStack_bd0 = '\0';
                      iVar6 = iVar6 + 1;
                      pcVar5 = _frm.acStack_b2c + iVar6 * 0x80;
                    }
                    else {
                      if (cVar1 == '@') {
                        *_frm.pcStack_bd0 = '\0';
                        iVar6 = iVar6 + 1;
                        _frm.pcStack_bd0 = _frm.acStack_b2c + iVar6 * 0x80;
                        bVar3 = false;
                        iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREPREBAYER_106211dc);
                        if (iVar11 == 0) {
                          iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                          *(bool *)(param_1 + 0x12) = iVar11 != 0;
                          *(uint8_t *)(param_1 + 1) = 1;
                          iVar11 = 2;
LAB_1053534c:
                          bVar12 = true;
                          *(uint8_t *)(iVar11 + param_1) = 1;
                          iVar11 = 5;
                        }
                        else {
                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREGEN_106211ec);
                          if (iVar11 == 0) goto LAB_10535490;
                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STORECPU_106211f8);
                          if (iVar11 == 0) {
                            *(uint8_t *)(param_1 + 1) = 1;
                            iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                            bVar12 = iVar11 != 0;
                            iVar11 = 2;
                            goto LAB_10535878;
                          }
                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREAE_10621204);
                          if (iVar11 == 0) {
                            *(uint8_t *)(param_1 + 1) = 1;
                            iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                            bVar12 = iVar11 != 0;
                            iVar11 = 3;
LAB_10535822:
                            *(bool *)(iVar11 + param_1) = bVar12;
                            goto LAB_105359d0;
                          }
                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREAF_1062120c);
                          if (iVar11 != 0) {
                            iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREWD_10621214);
                            if (iVar11 == 0) {
                              iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                              *(bool *)(param_1 + 0x17) = iVar11 != 0;
                            }
                            else {
                              iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREDP_1062121c);
                              if (iVar11 != 0) {
                                iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_STOREDEFECTPIXELDATA_10621224);
                                if (iVar11 == 0) {
                                  *(uint8_t *)(param_1 + 1) = 1;
                                  iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                  bVar12 = iVar11 != 0;
                                  iVar11 = 0x14;
LAB_10535878:
                                  *(bool *)(iVar11 + param_1) = bVar12;
                                }
                                else {
                                  iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_FORCENR_1062123c);
                                  if (iVar11 == 0) {
                                    iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                    bVar12 = iVar11 != 0;
                                    iVar11 = 0x1a;
                                    goto LAB_10535822;
                                  }
                                  iVar11 = compare_null_terminated_strings(_frm.acStack_bac,&DAT_10621244);
                                  if (iVar11 == 0) {
                                    iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                    *(bool *)(param_1 + 10) = iVar11 != 0;
                                    uVar9 = parse_signed_decimal_token(_frm.auStack_aac);
                                    uVar9 = (uVar9 & 0xf) << 4;
                                    iVar11 = 0x20;
                                  }
                                  else {
                                    iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_GRAYCODE_1062124c);
                                    if (iVar11 == 0) {
                                      iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                      bVar12 = iVar11 != 0;
                                      iVar11 = 0xc;
                                      goto LAB_10535878;
                                    }
                                    iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_AFECDS_10621258);
                                    if (iVar11 != 0) {
                                      iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_AFEVOFSOFFSET_10621260);
                                      if (iVar11 == 0) {
                                        *(uint8_t *)(param_1 + 0xe) = 1;
                                        uVar8 = parse_signed_decimal_token(_frm.acStack_b2c);
                                        *(uint32_t *)(param_1 + 0x24) = uVar8;
                                        uVar8 = parse_signed_decimal_token(_frm.auStack_aac);
                                        *(uint32_t *)(param_1 + 0x28) = uVar8;
                                      }
                                      else {
                                        iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_AFEDIFFMODE_10621270);
                                        if (iVar11 == 0) {
                                          iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                          bVar12 = iVar11 != 0;
                                          iVar11 = 0xf;
                                          goto LAB_105358b8;
                                        }
                                        iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_DISABLEBLC_1062127c);
                                        if (iVar11 != 0) {
                                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_OBCORRECT_10621288);
                                          if (iVar11 == 0) {
                                            iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                            bVar12 = iVar11 != 0;
                                            iVar11 = 0x1b;
                                            goto LAB_10535822;
                                          }
                                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_OBVALIDBIT_10621294);
                                          if (iVar11 == 0) {
                                            uVar9 = parse_signed_decimal_token(_frm.acStack_b2c);
                                            iVar11 = 0x32;
                                          }
                                          else {
                                            iVar11 = compare_null_terminated_strings(_frm.acStack_bac,s_LINEOB_106212a0);
                                            if (iVar11 != 0) {
                                              iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                    s_ENABLEDPCFULL_106212a8);
                                              if (iVar11 == 0) {
                                                iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                bVar12 = iVar11 != 0;
                                                iVar11 = 0x1d;
                                              }
                                              else {
                                                iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                      s_DISABLEDPC_106212b8);
                                                if (iVar11 == 0) {
                                                  iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                  bVar12 = iVar11 != 0;
                                                  iVar11 = 0x15;
                                                }
                                                else {
                                                  iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                        s_DISABLEBAYFLT_106212c4);
                                                  if (iVar11 == 0) {
                                                    iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                    bVar12 = iVar11 != 0;
                                                    iVar11 = 0x16;
                                                  }
                                                  else {
                                                    iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                          s_ENABLEFLATIMAGE_106212d4
                                                                         );
                                                    if (iVar11 == 0) {
                                                      iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                      bVar12 = iVar11 != 0;
                                                      iVar11 = 0x1e;
                                                      goto LAB_10535822;
                                                    }
                                                    iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                          s_ADCCALIB_106212e4);
                                                    if (iVar11 != 0) {
                                                      iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                            s_ADCCALTEST_106212f0);
                                                      if (iVar11 == 0) {
                                                        iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                        *(bool *)(param_1 + 0x11) = iVar11 != 0;
                                                        bVar12 = true;
                                                        iVar11 = 1;
                                                        goto LAB_105358b8;
                                                      }
                                                      iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                            s_AFEPOWERCTRL_106212fc)
                                                      ;
                                                      if (iVar11 == 0) {
                                                        uVar9 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                        uVar9 = uVar9 & 0xf;
                                                        iVar11 = 0x34;
                                                      }
                                                      else {
                                                        iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                              s_BFTOFFSET_1062130c);
                                                        if (iVar11 == 0) {
                                                          *(uint8_t *)(param_1 + 0x1f) = 1;
                                                          uVar10 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                          *(uint16_t *)(param_1 + 0x3a) = uVar10;
                                                          uVar10 = parse_signed_decimal_token(_frm.auStack_aac);
                                                          *(uint16_t *)(param_1 + 0x3c) = uVar10;
                                                          uVar10 = parse_signed_decimal_token(_frm.auStack_a2c);
                                                          *(uint16_t *)(param_1 + 0x3e) = uVar10;
                                                          uVar9 = parse_signed_decimal_token(_frm.auStack_9ac);
                                                          iVar11 = 0x40;
                                                        }
                                                        else {
                                                          iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                                                                                                                
                                                  s_TGMAININDEX_10621318);
                                                  if (iVar11 == 0) {
                                                    uVar9 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                    iVar11 = 0x36;
                                                  }
                                                  else {
                                                    iVar11 = compare_null_terminated_strings(_frm.acStack_bac,
                                                                          s_TGSUBINDEX_10621324);
                                                    if (iVar11 != 0) goto LAB_105359d0;
                                                    uVar9 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                    iVar11 = 0x38;
                                                  }
                                                  }
                                                  }
                                                  goto LAB_105359b0;
                                                  }
                                                  iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                                  *(bool *)(param_1 + 6) = iVar11 != 0;
                                                  iVar11 = parse_signed_decimal_token(_frm.auStack_aac);
                                                  bVar12 = iVar11 != 0;
                                                  iVar11 = 0x10;
                                                  }
                                                }
                                              }
                                              goto LAB_10535878;
                                            }
                                            iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                            *(bool *)(param_1 + 0x1c) = iVar11 != 0;
                                            uVar10 = parse_signed_decimal_token(_frm.auStack_aac);
                                            *(uint16_t *)(param_1 + 0x2c) = uVar10;
                                            uVar10 = parse_signed_decimal_token(_frm.auStack_a2c);
                                            *(uint16_t *)(param_1 + 0x2e) = uVar10;
                                            uVar9 = parse_signed_decimal_token(_frm.auStack_9ac);
                                            iVar11 = 0x30;
                                          }
                                          goto LAB_105359b0;
                                        }
                                        iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                                        *(bool *)(param_1 + 7) = iVar11 != 0;
                                      }
                                      goto LAB_105359d0;
                                    }
                                    *(uint8_t *)(param_1 + 0xd) = 1;
                                    uVar9 = parse_signed_decimal_token(_frm.acStack_b2c);
                                    iVar11 = 0x22;
                                  }
LAB_105359b0:
                                  *(ushort *)(iVar11 + param_1) = uVar9;
                                }
                                goto LAB_105359d0;
                              }
                              iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                              *(bool *)(param_1 + 0x13) = iVar11 != 0;
                            }
LAB_10535490:
                            iVar11 = 1;
                            goto LAB_1053534c;
                          }
                          *(uint8_t *)(param_1 + 1) = 1;
                          iVar11 = parse_signed_decimal_token(_frm.acStack_b2c);
                          bVar12 = iVar11 != 0;
                          iVar11 = 4;
                        }
LAB_105358b8:
                        *(bool *)(iVar11 + param_1) = bVar12;
                        goto LAB_105359d0;
                      }
                      iVar11 = -0xbc8;
                      *_frm.pcStack_bd0 = *_frm.pcStack_bcc;
                      pcVar5 = _frm.pcStack_bd0 + 1;
                    }
                    goto LAB_105359c6;
                  }
                  if (cVar1 == '\x1a') break;
                }
              }
LAB_105359d0:
              _frm.pcStack_bcc = _frm.pcStack_bcc + 1;
            } while (_frm.pcStack_bcc < pcVar7 + _frm.iStack_bb8);
          }
        }
      }
      heap_free_2((void *)pcVar7);
    }
    (((vtbl_entry*)(*piVar4))[6].fn)((int)((vtbl_entry*)(*piVar4))[6].adj + (int)piVar4,_frm.uStack_c);
  }
  sd_file_info_delete((SdFileInfo *)(uintptr_t)((void*)(_frm.uStack_bb0)), 2);
  return;
}

/* @k10d cls_1062112c_new @ 0x10535a46
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x1062112c; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1062112c (vtable 0x1062112c, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x1062112c; returns param_1
 * @end */

void cls_1062112c_new(cls_1062112c *obj)

{
  int byte_off;
  int iter;

  if ((obj != (cls_1062112c *)0x0) ||
     (obj = (cls_1062112c *)heap_alloc((void *)0x70), obj != (cls_1062112c *)0x0)) {
    /* vtable pointer at offset 0x6c */
    obj->field_0x6c = (uintptr_t)(&DAT_1062112c);
    byte_off = 0;
    obj->field_0x0 = 0;
    obj->field_0x1 = 0;
    obj->field_0x2 = 0;
    obj->field_0x3 = 0;
    obj->field_0x4 = 0;
    obj->field_0x5 = 0;
    obj->field_0x6 = 0;
    obj->field_0x7 = 0;
    obj->field_0x8 = 0;
    obj->field_0x9 = 0;
    obj->field_0xa = 0;
    obj->field_0xc = 0;
    obj->field_0xd = 0;
    obj->field_0xe = 0;
    obj->field_0xf = 0;
    obj->field_0x10 = 1;
    obj->field_0x11 = 0;
    obj->field_0x12 = 0;
    obj->field_0x13 = 0;
    obj->field_0x14 = 0;
    obj->field_0x15 = 0;
    obj->field_0x16 = 0;
    obj->field_0x17 = 0;
    obj->field_0x18 = 0;
    obj->field_0x19 = 0;
    obj->field_0x1a = 0;
    obj->field_0x1b = 1;
    obj->field_0x1c = 1;
    obj->field_0x1d = 0;
    obj->field_0x1e = 0;
    obj->field_0x1f = 0;
    obj->field_0x20 = 0;
    obj->field_0x22 = 0;
    obj->field_0x24 = 0;
    obj->field_0x28 = 0;
    obj->field_0x2c = 0x20;
    obj->field_0x2e = 0x20;
    obj->field_0x30 = 0;
    obj->field_0x32 = 0;
    obj->field_0x34 = 8;
    obj->field_0x36 = 0;
    obj->field_0x38 = 0;
    obj->field_0x3a = 0;
    obj->field_0x3c = 0;
    obj->field_0x3e = 0;
    obj->field_0x40 = 0;
    iter = 1;
    do {
      *(uint32_t *)((int)&obj->field_0x44 + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x48 + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x4c + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x50 + byte_off) = 0;
      *(uint32_t *)((int)&obj->field_0x54 + byte_off) = 0;
      iter = iter + -1;
      byte_off = byte_off + 0x14;
    } while (-1 < iter);
  }
  return;
}

/* @k10d reset_vtable_and_free_object @ 0x10535b54
 * name: model (proposed by the local model from the decompile, confidence 0.92)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Resets the object's vtable pointer to the class vtable and frees the heap block when
 *   the flag bit is set.
 * summary:
 *   This is virtual method slot 1 of class cls_1062112c. It writes the class vtable address
 *   (0x1062112c) into the object's vtable pointer at offset 0x6c, then calls heap_free on
 *   the object if param_2 has bit 0 set. The pattern matches a C++ deleting destructor or
 *   cleanup routine that invalidates the vtable before releasing the heap allocation.
 * @end */

void reset_vtable_and_free_object(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 0x6c) = &DAT_1062112c, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_10621600_new @ 0x10535b76
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x10621600; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10621600 (vtable 0x10621600, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x10621600; returns param_1
 * @end */

cls_105bde1c * cls_10621600_new(cls_10621600 *param_1)

{
  if ((param_1 != (cls_10621600 *)0x0) ||
     (param_1 = (cls_10621600 *)heap_alloc((void *)0x24), param_1 != (cls_10621600 *)0x0)) {
    cls_105bde1c_new((cls_105bde1c *)param_1);
    ((cls_105bde1c *)param_1)->field_0x8 = (uint32_t)&DAT_10621600;
  }
  return (cls_105bde1c *)param_1;
}

/* @k10d cls_10621600_delete @ 0x10535bac
 * name: verified (structural evidence: stores vtable 0x10621600 to *this; heap_free(this) under (param_2 & 1))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10621600 (vtable 0x10621600): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10621600 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_10621600_delete(cls_10621600 *param_1,uint param_2)

{
  if (param_1 != (cls_10621600 *)0x0) {
    param_1->field_0x8 = (uint32_t)&DAT_10621600;
    cls_105bde1c_delete((cls_105bde1c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_10535be4 @ 0x10535be4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 293_system_parameter_manager (address-natural: after cls_10621600_delete 0x10535bac)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10535be4(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  *(uint32_t *)(param_1 + 0x20) = 1;
  *(uint16_t *)(param_1 + 0xc) = 0x4003;
  return;
}

/* @k10d cls_1062190c_new @ 0x10535bfa
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x1062190c; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1062190c (vtable 0x1062190c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x1062190c; returns param_1
 * @end */

int cls_1062190c_new(cls_1062190c *param_1)

{
  if ((param_1 != (cls_1062190c *)0x0) ||
     (param_1 = (cls_1062190c *)heap_alloc((void *)0x18), param_1 != (cls_1062190c *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uint32_t)&DAT_1062190c;
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_1062190c_delete @ 0x10535c30
 * name: verified (structural evidence: stores vtable 0x1062190c to *this; heap_free(this) under (param_2 & 1))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1062190c (vtable 0x1062190c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1062190c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1062190c_delete(cls_1062190c *param_1,uint param_2)

{
  if (param_1 != (cls_1062190c *)0x0) {
    param_1->field_0x14 = (uint)(uint32_t *)&DAT_1062190c;
    reset_vtable_and_free_if_owned_104df8f6((uint)(uint32_t *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d load_system_parameter_entry_10535c68 @ 0x10535c68
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Loads a system parameter entry from the store, returning 1 on success or 9 on failure.
 * summary:
 *   This is virtual method slot 2 of class cls_1062190c within the system_parameter_store
 *   module. It calls release_object_members to prepare the object, then
 *   validate_sequence_counter to check a condition. If the condition is non-zero, it
 *   retrieves a value via get_object_field_at_offset_0x14; if that value is 0xffffffff or
 *   the subsequent call to store_parameter_value fails, it calls
 *   initialize_linked_struct_fields with argument 0x2009 and returns 9. On success, it
 *   returns 1.
 * @end */

uint32_t load_system_parameter_entry_10535c68(cls_1062190c *param_1)

{
  int iVar1;
  uint uVar2;
  uint32_t uVar3;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  uVar3 = 9;
  if (iVar1 == 0) {
    uVar3 = 9;
  }
  else {
    uVar2 = get_object_field_at_offset_0x14(param_1->field_0x0);
    if (uVar2 == 0xffffffff) {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
      uVar3 = 9;
    }
    else {
      iVar1 = store_parameter_value((int)param_1,uVar2);
      if (iVar1 == 0) {
        initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
      }
      else {
        uVar3 = 1;
      }
    }
  }
  return uVar3;
}

/* @k10d store_parameter_value @ 0x10535cce
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Stores a parameter value by delegating to invoke_dynamic_handler_and_decrement_counters
 *   with the object's member at offset 8.
 * summary:
 *   This function is a thin wrapper that extracts an integer from param_1 at offset 8 and
 *   passes it along with param_2 to invoke_dynamic_handler_and_decrement_counters,
 *   returning the result. It is virtual method slot 2 of class cls_1062190c, which resides
 *   in the system_parameter_store module. The module handles system parameters related to
 *   Bayer, general, CPU, and AE settings, suggesting this function stores one such
 *   parameter value.
 * @end */

int store_parameter_value(int param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = invoke_dynamic_handler_and_decrement_counters(*(int *)(param_1 + 8),param_2);
  return iVar1;
}

/* @k10d cls_10621c08_new @ 0x10535ce0
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x10621c08; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10621c08 (vtable 0x10621c08, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x10621c08; returns param_1
 * @end */

int cls_10621c08_new(cls_10621c08 *param_1)

{
  if ((param_1 != (cls_10621c08 *)0x0) ||
     (param_1 = (cls_10621c08 *)heap_alloc((void *)0x18), param_1 != (cls_10621c08 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uint32_t)&DAT_10621c08;
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_10621c08_delete @ 0x10535d16
 * name: verified (structural evidence: stores vtable 0x10621c08 to *this; heap_free(this) under (param_2 & 1))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10621c08 (vtable 0x10621c08): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10621c08 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_10621c08_delete(cls_10621c08 *param_1,uint param_2)

{
  if (param_1 != (cls_10621c08 *)0x0) {
    *(uint32_t *)&param_1->field_0x14 = (uint32_t)&DAT_10621c08;
    reset_vtable_and_free_if_owned_104df8f6((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d load_system_parameter_entry_10535d4e @ 0x10535d4e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Loads a system parameter entry from the store, validating its type and size before
 *   committing it.
 * summary:
 *   This is virtual slot 2 of class cls_10621c08 in the system_parameter_store module. It
 *   calls release_object_members to prepare the object, then checks a status via
 *   validate_sequence_counter. If valid, it retrieves a value
 *   (get_object_field_at_offset_0x14) and a type indicator (get_field_at_offset_0x18),
 *   rejecting types other than 0 or 1 with error code 0x201d. It then calls
 *   call_slot_handler_if_index_valid with the object's third member, the value, and the
 *   type, returning 1 on success or 9 on failure (with error 0x2009 if the final call
 *   fails).
 * @end */

uint32_t load_system_parameter_entry_10535d4e(cls_10621c08 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar1 == 0) {
    uVar2 = 9;
  }
  else {
    uVar2 = get_object_field_at_offset_0x14(param_1->field_0x0);
    iVar1 = get_field_at_offset_0x18(param_1->field_0x0);
    if (iVar1 == 0) {
      uVar3 = 0;
    }
    else {
      if (iVar1 != 1) {
        initialize_linked_struct_fields(&param_1->base_105bbbb4,0x201d);
        return 9;
      }
      uVar3 = 1;
    }
    iVar1 = call_slot_handler_if_index_valid(param_1->field_0x8,uVar2,uVar3);
    if (iVar1 == 0) {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x2009);
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d cls_10621c28_new_10535dd4 @ 0x10535dd4
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x10621c28; returns param_1)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10621c28 (vtable 0x10621c28, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x10621c28; returns param_1
 * @end */

void cls_10621c28_new_10535dd4(cls_10621c28 *param_1)

{
  if ((param_1 != (cls_10621c28 *)0x0) ||
     (param_1 = (cls_10621c28 *)heap_alloc((void *)4), param_1 != (cls_10621c28 *)0x0)) {
    param_1->field_0x0 = (uint32_t)&DAT_10621c28;
  }
  return;
}

/* @k10d cls_10621c28_delete @ 0x10535df4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10621c28: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the object's first word to the vtable address 0x10621c28, then calls heap_free on
 *   the object if param_2 bit 0 is set. This is the standard Cfront deleting-destructor
 *   pattern for a 4-byte class. It is virtual slot 2 of cls_10621c28 and is called by
 *   cls_105d8b38_delete during its member cleanup.
 * @end */

void cls_10621c28_delete(cls_10621c28 *param_1,uint param_2)

{
  if ((param_1 != (cls_10621c28 *)0x0) && (param_1->field_0x0 = (uint)&DAT_10621c28, (param_2 & 1) != 0))
  {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_10621c28_new_10535e14 @ 0x10535e14
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_10621c28 object by heap-allocating it and three sub-arrays, then
 *   calling an init routine.
 * summary:
 *   Allocates 0x14 bytes for the object (or uses the provided pointer), then allocates
 *   three sub-arrays sized by globals _DAT_8005b1d4, _DAT_8005b1d8, and _DAT_8005b1dc.
 *   Stores the pointers in the first three fields, zeros the next two, and calls
 *   initialize_sysparam_store_fields to complete initialization. Returns the object
 *   pointer.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t * cls_10621c28_new_10535e14(uint32_t *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    uVar1 = heap_alloc_2(_DAT_8005b1d4/*SDRAM*/ << 2);
    *param_1 = uVar1;
    uVar1 = heap_alloc_2(_DAT_8005b1d8/*SDRAM*/ << 2);
    param_1[1] = uVar1;
    uVar1 = heap_alloc_2(_DAT_8005b1dc/*SDRAM*/ << 2);
    param_1[2] = uVar1;
    param_1[3] = 0;
    param_1[4] = 0;
    initialize_sysparam_store_fields(param_1);
  }
  return param_1;
}

/* @k10d destroy_sysparam_entry @ 0x10535e84
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Destroys three members of a system-parameter object in reverse order and optionally
 *   frees the object.
 * summary:
 *   Takes a pointer to an object whose first three words are sub-objects; calls heap_free_2
 *   on each (param_1[2], param_1[1], *param_1) to tear them down. If the low bit of param_2
 *   is set, calls heap_free on the object itself, matching the C++ deleting-destructor
 *   idiom seen in neighbouring cls_10621c08_delete. Lives in the system_parameter_store
 *   module, so it likely finalises a stored parameter record.
 * @end */

void destroy_sysparam_entry(int *param_1,uint param_2)

{
  if (param_1 != (int *)0x0) {
    heap_free_2((cls_105c0074 *)param_1[2]);
    heap_free_2((cls_105c0074 *)param_1[1]);
    heap_free_2((cls_105c0074 *)*param_1);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_sysparam_store_fields @ 0x10535ec8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a system parameter store object by setting three fields via a helper and
 *   zeroing two others.
 * summary:
 *   The function takes a pointer to a structure (param_1) and calls zero_memory_region
 *   three times to initialize fields at offsets 0, 8, and 4 with values 0x1f, 0xd, and 0x10
 *   respectively. It then explicitly sets the fields at offsets 12 and 16 to zero. Given
 *   the module context 'system_parameter_store', this appears to be an initialization
 *   routine for a configuration or parameter object.
 * @end */

void initialize_sysparam_store_fields(uint32_t *param_1)

{
  usb_buf_zero((void *)*param_1, 0x1f, 0);
  usb_buf_zero((void *)param_1[2], 0x10, 0);
  usb_buf_zero((void *)param_1[1], 0xd, 0);
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}

/* @k10d copy_sysparam_record @ 0x10535f0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * @end */

void copy_sysparam_record(void *param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t auStack_18 [3];
  int iVar2;
  
  auStack_18[2] = 0x1f;
  auStack_18[1] = *param_2;
  initialize_sysparam_store_fields(param_2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + (int)param_1) = *(uint32_t *)((int)auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}

/* @k10d parse_usb_sysparam_record @ 0x10535f3a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 16-byte system parameter block into param_1 and, if param_3 is 0x1f, validates
 *   and parses a 'USBC' header from param_2.
 * summary:
 *   The function unconditionally copies 16 bytes from a stack buffer into the memory
 *   pointed to by param_1. If param_3 equals 0x1f, it reads a 4-byte magic value and a
 *   length byte from the object pointed to by *param_2. If the magic is 0x43425355 ('USBC')
 *   and the length is less than 0x11, it calls copy_bytes_aligned to process the data,
 *   reads two more 4-byte values, stores one in param_2[4], and calls
 *   write_sysparam_record. The module context suggests this is part of the system parameter
 *   store logic.
 * @end */

void parse_usb_sysparam_record(void *param_1,int *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  void *pvVar3;
  int iVar4;
  uint32_t local_24 [6];
  
  local_24[0] = 0;
  local_24[1] = 0;
  local_24[2] = 0;
  local_24[3] = 0;
  local_24[4] = 0;
  local_24[5] = 0;
  if (param_3 == 0x1f) {
    pvVar3 = (void *)*param_2;
    uVar1 = usb_buf_read_le(pvVar3,4);
    uVar2 = (uint)*(byte *)((int)pvVar3 + 0xe);
    param_2[3] = uVar2;
    if ((uVar1 == 0x43425355) && (uVar2 < 0x11)) {
      usb_buf_copy_bytes((uint8_t *)(param_2[2]),(uint8_t *)((int)pvVar3 + 0xf),(uint)(uVar2),(uint)(0));
      local_24[5] = (uint32_t)param_2[3];
      local_24[4] = (uint32_t)param_2[2];
      uVar1 = usb_buf_read_le((char *)((int)pvVar3 + 4),4);
      local_24[0] = uVar1;
      local_24[1] = (uint32_t)*(byte *)((int)pvVar3 + 0xd);
      if ((*(byte *)((int)pvVar3 + 0xc) & 0x80) != 0) {
        local_24[2] = 1;
      }
      uVar2 = usb_buf_read_le((char *)((int)pvVar3 + 8),4);
      param_2[4] = uVar2;
      local_24[3] = uVar2;
      write_sysparam_record(param_2,uVar1);
    }
  }
  for (iVar4 = 5; iVar4 >= 0; iVar4--) {
    ((uint32_t *)param_1)[iVar4] = local_24[iVar4];
  }
  return;
}

/* @k10d store_sysparam_entry @ 0x10535ffe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 16-byte system parameter record to a destination buffer and updates a block's
 *   free-space accounting.
 * summary:
 *   The function copies 16 bytes from a stack buffer into param_1. It then uses param_2 as
 *   a pointer to a block descriptor, reading a base pointer at offset 4 and a free-space
 *   counter at offset 0x10. It calls write_little_endian_bytes to update metadata at
 *   offsets 8 and 0xc of the block, passing status codes (0, 1, or 2) and the remaining
 *   free space. The source module is identified as system_parameter_store, which handles
 *   SYSPARAM.TXT and STOREPREBAYER/STOREGEN/STORECPU/STOREAE sections.
 * @end */

void store_sysparam_entry(void *param_1,int param_2,int param_3,uint param_4)

{
  uint32_t stk_frame[6];   /* frame slots Ghidra left untyped (stack0xffffffe8..) */
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_2 + 4);
  stk_frame[4] = iVar1;   /* stock result pair at fp-8: {*(param_2+4), 0xd} */
  stk_frame[5] = 0xd;
  if ((*(uint *)(param_2 + 0x10) == 0) || (param_4 <= *(uint *)(param_2 + 0x10))) {
    if (param_3 != 0) {
      usb_buf_write_le(iVar1 + 0xc,0,1);
    }
    if (*(int *)(param_2 + 0x10) != 0) {
      iVar2 = *(int *)(param_2 + 0x10) - param_4;
      *(int *)(param_2 + 0x10) = iVar2;
      usb_buf_write_le(iVar1 + 8,iVar2,4);
    }
  }
  else {
    usb_buf_write_le(iVar1 + 0xc,2,1);
  }
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + (int)param_1) = *(uint32_t *)((uint8_t *)&stk_frame[4] + iVar2);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}

/* @k10d write_sysparam_record @ 0x10536082
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * @end */

void write_sysparam_record(void *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 4);
  usb_buf_write_le(iVar1,0x53425355,4);
  usb_buf_write_le(iVar1 + 4,param_2,4);
  usb_buf_write_le(iVar1 + 0xc,1,1);
  return;
}

/* @k10d allocate_sysparam_sections @ 0x105360c4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Allocates three fixed-size system parameter store sections and stores their pointers.
 * summary:
 *   Calls extract_bitfield_with_offset three times with sizes 0x1f, 0xd, and 0x10, storing
 *   the returned pointers in DAT_8005b1d4, DAT_8005b1d8, and DAT_8005b1dc. The module
 *   context indicates these are system parameter storage areas (SYSPARAM.TXT related). The
 *   specific role of each section is not determinable from the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void allocate_sysparam_sections(void)

{
  _DAT_8005b1d4/*SDRAM*/ = usb_buf_div_pow2(0x1f,4,1);
  _DAT_8005b1d8/*SDRAM*/ = usb_buf_div_pow2(0xd,4,1);
  _DAT_8005b1dc/*SDRAM*/ = usb_buf_div_pow2(0x10,4,1);
  return;
}

/* @k10d init_system_parameter_block @ 0x10536110
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and zero-initializes a 0x30-byte system parameter structure, setting one
 *   field via a helper call.
 * summary:
 *   The function either uses the provided pointer or allocates a 0x30-byte block from the
 *   heap. It zeroes out most of the structure's fields, including a byte at offset 0x14 and
 *   another at offset 0x2c. It calls cls_10621c28_new_10535e14 with 0 to initialize the
 *   field at offset 0x10. This appears to be a constructor or initialization routine for a
 *   system parameter object within the system_parameter_store module.
 * @end */

uint32_t * init_system_parameter_block(uint32_t *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    uVar1 = (uintptr_t)(cls_10621c28_new_10535e14(0));
    param_1[4] = uVar1;
    *(uint8_t *)(param_1 + 5) = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    *(uint8_t *)(param_1 + 0xb) = 0;
  }
  return param_1;
}

/* @k10d destroy_system_parameter_entry @ 0x1053616e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Resets fields of a system parameter object and optionally frees its heap memory.
 * summary:
 *   The function nulls out three fields at offsets 0x14, 0x18, and 0x1c of the object
 *   pointed to by param_1. It then calls destroy_sysparam_entry with the value at offset
 *   0x10 and the constant 3. If the low bit of param_2 is set, it calls heap_free to
 *   release the object. This behavior is consistent with a destructor or cleanup routine
 *   for a parameter store entry.
 * @end */

void destroy_system_parameter_entry(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)(param_1 + 0x1c) = 0;
    *(uint32_t *)(param_1 + 0x18) = 0;
    *(uint8_t *)(param_1 + 0x14) = 0;
    destroy_sysparam_entry((int *)(*(uint32_t *)(param_1 + 0x10)),3);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d release_system_parameter_entries @ 0x105361ae
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 293_system_parameter_manager (unit names are model-proposed)
 * purpose:
 *   Frees a single parameter object and an array of parameter entries referenced by a
 *   system parameter store structure.
 * summary:
 *   Clears the field at offset 8 of the structure pointed to by param_1. Calls
 *   initialize_sysparam_store_fields on the pointer at offset 0x10. If the pointer at
 *   offset 0x28 is non-null and the count at offset 0x2c is non-zero, iterates through the
 *   array of pointers and calls start_async_operation on each element. The module context
 *   suggests this is part of the system parameter store cleanup.
 * @end */

void release_system_parameter_entries(int param_1)

{
  uint uVar1;
  
  *(uint32_t *)(param_1 + 8) = 0;
  initialize_sysparam_store_fields((uint32_t *)(*(uint32_t *)(param_1 + 0x10)));
  if ((*(int *)(param_1 + 0x28) != 0) && (uVar1 = 0, *(char *)(param_1 + 0x2c) != '\0')) {
    do {
      usb_msc_block_dev_load_media((UsbMscBlockDev *)(uintptr_t)((int *)(*(uint32_t *)(*(int *)(param_1 + 0x28) + uVar1 * 4))));
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < *(byte *)(param_1 + 0x2c));
  }
  return;
}

/* @k10d FUN_105361fc @ 0x105361fc
 * unit: 293_system_parameter_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void FUN_105361fc(int param_1,uint8_t param_2,uint32_t param_3,uint32_t param_4)

{
  *(uint8_t *)(param_1 + 0x14) = param_2;
  *(uint32_t *)(param_1 + 0x18) = param_3;
  *(uint32_t *)(param_1 + 0x1c) = param_4;
  return;
}

/* @k10d FUN_1053620a @ 0x1053620a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 293_system_parameter_manager (address-natural: after FUN_105361fc 0x105361fc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1053620a(int param_1,uint32_t param_2,uint8_t param_3)

{
  *(uint32_t *)(param_1 + 0x28) = param_2;
  *(uint8_t *)(param_1 + 0x2c) = param_3;
  return;
}

/* @k10d FUN_10536214 @ 0x10536214
 * unit: 293_system_parameter_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void FUN_10536214(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  return;
}
