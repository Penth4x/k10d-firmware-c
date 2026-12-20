/* @k10d key_event_decoder_new @ 0x10496978
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105b5410; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5410 (vtable 0x105b5410, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105b5410; returns param_1
 * @end */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "key_event_decoder.h"
#include "key_record.h"
cls_105b5410 * key_event_decoder_new(cls_105b5410 *param_1)

{
  if ((param_1 != (cls_105b5410 *)0x0) ||
     (param_1 = (cls_105b5410 *)heap_alloc((void *)0x44), param_1 != (cls_105b5410 *)0x0)) {
    cls_105f9ac8_new((cls_105f9ac8 *)param_1);
    param_1->field_0x0 = (uintptr_t)((void *)0x105b5410/*ROM*/);
    key_record_new((KeyRecord *)(uintptr_t)((cls_105a8a1c *)&param_1->field_0x4));
  }
  return param_1;
}

/* @k10d key_event_decoder_delete @ 0x104969b8
 * name: verified (structural evidence: stores vtable 0x105b5410 to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5410 (vtable 0x105b5410): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5410 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void key_event_decoder_delete(cls_105b5410 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5410 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b5410/*ROM*/);
    key_record_delete((KeyRecord *)(uintptr_t)((cls_105a8a1c *)&param_1->field_0x4), 2);
    cls_105f9ac8_delete((cls_105f9ac8 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d key_event_decoder_copy_record @ 0x104969fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 200_menu_event_router (address-natural: after key_event_decoder_delete 0x104969b8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void key_event_decoder_copy_record(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 8) = *(uint8_t *)(iVar1 + param_2 + 4);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x17) = *(uint8_t *)(iVar1 + param_2 + 0x13);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x26) = *(uint8_t *)(iVar1 + param_2 + 0x22);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x35) = *(uint8_t *)(iVar1 + param_2 + 0x31);
  } while (iVar1 != 0);
  return;
}

/* @k10d key_event_decoder_get_record @ 0x10496a46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 200_menu_event_router (address-natural: after key_event_decoder_copy_record 0x104969fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int key_event_decoder_get_record(int param_1)

{
  return param_1 + 4;
}

/* @k10d key_event_decoder_is_pressed @ 0x10496a4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t key_event_decoder_is_pressed(cls_105b5410 *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((((param_2 != 0xe) && (param_2 != 0xd)) && (param_2 != 0xf)) && (param_2 != 0x10)) ||
     (param_2 == (int)_DAT_8001053c/*SDRAM*/)) {
    uVar1 = status_item_asserted((KeyRecord *)(uintptr_t)((void *)&param_1->field_0x4), *(int *)(param_2 * 4 + 0x105b52c4/*ROM*/));
  }
  return uVar1;
}

/* @k10d key_event_decoder_is_released @ 0x10496a88
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from a table at param_2 and forwards it to a virtual method.
 * summary:
 *   The function indexes a 32-bit table at 0x105b52c4 using param_2 as the index (param_2 *
 *   4 + base). It then calls status_item_released, which is virtual method slot 3
 *   of class cls_105a8a1c, passing param_1 + 4 as the first argument and the table value as
 *   the second. This appears to be a virtual method (slot 3) of cls_105b5410 that
 *   dispatches a value from a lookup table to a base class or related object's virtual
 *   method.
 * @end */

void key_event_decoder_is_released(cls_105b5410 *param_1,int param_2)

{
  status_item_released((KeyRecord *)(uintptr_t)((void *)(&param_1->field_0x4)), *(int *)(param_2 * 4 + 0x105b52c4/*ROM*/));
  return;
}

/* @k10d key_event_decoder_is_newly_pressed @ 0x10496aa2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

bool key_event_decoder_is_newly_pressed(cls_105b5410 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;
  bool bVar5;
  
  if (param_2 == 0x1a) {
    iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b532c);
    iVar3 = iRam80010534;
    if (iVar1 == 0) {
      return false;
    }
    if (iRam80010534 == 0) {
      return false;
    }
    iRam80010534 = 0;
    uVar2 = get_or_init_sram_block_105342fe();
    uVar4 = 0x1a;
  }
  else {
    if (param_2 == 0x1e) {
      iVar3 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b533c);
      if (iVar3 == 0) {
        return false;
      }
      if (iRam80010538 == 0) {
        return false;
      }
      bVar5 = iRam80010538 != 0xffff;
      iRam80010538 = 0;
      return bVar5;
    }
    if (param_2 != 0xb) {
      bVar5 = status_item_newly_asserted((KeyRecord *)(uintptr_t)((cls_105a8a1c *)&param_1->field_0x4), *(uint32_t *)(param_2 * 4 + 0x105b52c4/*ROM*/));
      return bVar5;
    }
    iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b52f0);
    iVar3 = iRam80010544;
    if (iVar1 == 0) {
      return false;
    }
    if (iRam80010544 == 0) {
      return false;
    }
    iRam80010544 = 0;
    uVar2 = get_or_init_sram_block_105342fe();
    uVar4 = 0xb;
  }
  write_field_by_id((uint32_t *)(uVar2),(int)(uVar4),(uint32_t)(1));
  return iVar3 != 0xffff;
}

/* @k10d key_event_decoder_is_newly_released @ 0x10496b92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Checks if a specific status item was newly released and updates a corresponding state
 *   flag.
 * summary:
 *   Dispatches on param_2 to check the release status of different items using
 *   status_item_released or status_item_newly_released. For specific IDs (0x1a,
 *   0xb), it updates a state flag in RAM and calls write_field_by_id with the result of
 *   get_or_init_sram_block_105342fe. Returns 1 if the item was released and the flag was
 *   previously not set.
 * @end */

uint key_event_decoder_is_newly_released(cls_105b5410 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  uint32_t uVar5;
  bool bVar6;
  
  if (param_2 == 0x1a) {
    iVar1 = status_item_released((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b532c);
    iVar3 = iRam80010534;
    if (iVar1 == 0) {
      return 0;
    }
    if (iRam80010534 == 1) {
      return 0;
    }
    iRam80010534 = 1;
    uVar2 = get_or_init_sram_block_105342fe();
    uVar5 = 0x1a;
  }
  else {
    if (param_2 == 0x1e) {
      iVar3 = status_item_released((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b533c);
      if (iVar3 == 0) {
        return 0;
      }
      if (iRam80010538 == 1) {
        return 0;
      }
      bVar6 = iRam80010538 != 0xffff;
      iRam80010538 = 1;
      return (uint)bVar6;
    }
    if (param_2 != 0xb) {
      uVar4 = status_item_newly_released((KeyRecord *)(uintptr_t)((cls_105a8a1c *)&param_1->field_0x4), *(uint32_t *)(param_2 * 4 + 0x105b52c4/*ROM*/));
      return uVar4;
    }
    iVar1 = status_item_released((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b52f0);
    iVar3 = iRam80010544;
    if (iVar1 == 0) {
      return 0;
    }
    if (iRam80010544 == 1) {
      return 0;
    }
    iRam80010544 = 1;
    uVar2 = get_or_init_sram_block_105342fe();
    uVar5 = 0xb;
  }
  write_field_by_id((uint32_t *)(uVar2),(int)(uVar5),(uint32_t)(0));
  return (uint)(iVar3 != 0xffff);
}

/* @k10d key_event_decoder_poll_dial_change @ 0x10496c82
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Polls specific keypad key states and returns true if a tracked key state has changed.
 * summary:
 *   Dispatches on param_2 (key ID 0x22-0x2d) to query key state via extract_status_bitfield
 *   or key_event_decoder_is_changed_and_pressed. Compares the result against cached values in SDRAM
 *   (0x8001051c-0x80010540) and updates the cache if changed. Returns true if the state
 *   differs from the previous cached value (or is not 0xffff).
 * @end */

/* WARNING: Instruction at (ram,0x10496cce) overlaps instruction at (ram,0x10496ccc)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool key_event_decoder_poll_dial_change(cls_105b5410 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  bool bVar3;
  
  bVar3 = false;
  iVar1 = get_or_create_singleton_object_104fb12e();
  if (param_2 - 0x22U < 0xc) {
    switch(param_2) {
    case 0x22:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x16);
      if (_DAT_8001051c/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_8001051c/*SDRAM*/ != 0xffff;
        _DAT_8001051c/*SDRAM*/ = iVar1;
      }
      break;
    case 0x23:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x1a);
      if (_DAT_80010520/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_80010520/*SDRAM*/ != 0xffff;
        _DAT_80010520/*SDRAM*/ = iVar1;
      }
      break;
    case 0x24:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x20);
      if (_DAT_80010524/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_80010524/*SDRAM*/ != 0xffff;
        _DAT_80010524/*SDRAM*/ = iVar1;
      }
      break;
    case 0x25:
      iVar1 = key_event_decoder_is_changed_and_pressed((int)(param_1),(int)(0x29));
      if (iVar1 != 0) {
        iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x29);
        if (iVar1 < 1) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
      }
      break;
    case 0x26:
      iVar1 = key_event_decoder_is_changed_and_pressed((int)(param_1),(int)(0x29));
      if (iVar1 != 0) {
        iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x29);
        if (iVar1 < 0) {
          bVar3 = true;
        }
        else {
          bVar3 = false;
        }
      }
      break;
    case 0x27:
      iVar1 = key_event_decoder_is_changed_and_pressed((int)(param_1),(int)(0x2a));
      if (iVar1 != 0) {
        iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x2a);
        if (iVar1 < 1) {
          bVar3 = false;
        }
        else {
          bVar3 = true;
        }
      }
      break;
    case 0x28:
      iVar1 = key_event_decoder_is_changed_and_pressed((int)(param_1),(int)(0x2a));
      if (iVar1 != 0) {
        iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x2a);
        if (iVar1 < 0) {
          bVar3 = true;
        }
        else {
          bVar3 = false;
        }
      }
      break;
    case 0x29:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x2e);
      if (_DAT_80010518/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_80010518/*SDRAM*/ != 0xffff;
        _DAT_80010518/*SDRAM*/ = iVar1;
      }
      break;
    case 0x2a:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 8);
      if (_DAT_80010528/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_80010528/*SDRAM*/ != 0xffff;
        _DAT_80010528/*SDRAM*/ = iVar1;
      }
      break;
    case 0x2b:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x2f);
      if (_DAT_8001052c/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_8001052c/*SDRAM*/ != 0xffff;
        _DAT_8001052c/*SDRAM*/ = iVar1;
      }
      break;
    case 0x2c:
      iVar1 = query_object_property_via_temp_104f2482(*(uint32_t *)(iVar1 + 0x74));
      if (iVar1 == 0) {
        _DAT_80010530/*SDRAM*/ = 0xffff;
      }
      else {
        iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x31);
        if (_DAT_80010530/*SDRAM*/ != (uint32_t)iVar1) {
          bVar3 = _DAT_80010530/*SDRAM*/ != 0xffff;
          _DAT_80010530/*SDRAM*/ = iVar1;
          uVar2 = get_or_init_sram_block_105342fe();
          write_field_by_id((uint32_t *)(uVar2),(int)(0x2c),(uint32_t)(_DAT_80010530/*SDRAM*/));
        }
      }
      break;
    case 0x2d:
      iVar1 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x32);
      if (_DAT_80010540/*SDRAM*/ != (uint32_t)iVar1) {
        bVar3 = _DAT_80010540/*SDRAM*/ != 0xffff;
        _DAT_80010540/*SDRAM*/ = iVar1;
      }
    default:
      break;
    }
  }
  return bVar3;
}

/* @k10d key_event_decoder_get_dial_index @ 0x10496f62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Returns the index of a matching value in one of several static arrays based on a
 *   selector code.
 * summary:
 *   The function switches on param_2 (values 0x22-0x2d) to select one of several static
 *   arrays in ROM (DAT_105b534c through DAT_105b53f4). For most cases, it linearly searches
 *   the selected array for a specific constant value (e.g., _DAT_8001051c) and returns the
 *   index if found, or 0xffff if not. For cases 0x25/0x26 and 0x27/0x28, it calls a virtual
 *   method (extract_status_bitfield) on an object at param_1+4 and returns the absolute
 *   value of the result. Case 0x29 also calls get_or_init_sram_block_105342fe and
 *   write_field_by_id upon finding a match. The function acts as a dispatcher for looking
 *   up indices in various configuration or state tables.
 * @end */

/* WARNING: Instruction at (ram,0x10496f76) overlaps instruction at (ram,0x10496f74)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int key_event_decoder_get_dial_index(cls_105b5410 *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  switch(param_2) {
  case 0x22:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b5374/*ROM*/ + iVar1) == (int)_DAT_8001051c/*SDRAM*/) {
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 0xc);
    iVar3 = 0xffff;
    break;
  case 0x23:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b5380/*ROM*/ + iVar1) == (int)_DAT_80010520/*SDRAM*/) {
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 0xc);
    iVar3 = 0xffff;
    break;
  case 0x24:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b538c/*ROM*/ + iVar1) == (int)_DAT_80010524/*SDRAM*/) {
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 0xc);
    iVar3 = 0xffff;
    break;
  case 0x25:
  case 0x26:
    iVar3 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x29);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    break;
  case 0x27:
  case 0x28:
    iVar3 = extract_status_bitfield((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), 0x2a);
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    break;
  case 0x29:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b534c/*ROM*/ + iVar1) == (int)_DAT_80010518/*SDRAM*/) {
        uVar2 = get_or_init_sram_block_105342fe();
        write_field_by_id((uint32_t *)(uVar2),(int)(0x29),(uint32_t)(iVar3));
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 0x28);
    iVar3 = 0xffff;
    break;
  case 0x2a:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b5398/*ROM*/ + iVar1) == (int)_DAT_80010528/*SDRAM*/) {
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 0x10);
    iVar3 = 0xffff;
    break;
  case 0x2b:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b53a8/*ROM*/ + iVar1) == (int)_DAT_8001052c/*SDRAM*/) {
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 0x4c);
    iVar3 = 0xffff;
    break;
  case 0x2c:
    iVar3 = 0xffff;
    break;
  case 0x2d:
    iVar3 = 0;
    iVar1 = 0;
    do {
      if (*(int *)(DAT_105b53f4/*ROM*/ + iVar1) == (int)_DAT_80010540/*SDRAM*/) {
        return iVar3;
      }
      iVar1 = iVar1 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar1 < 8);
    iVar3 = 0xffff;
    break;
  default:
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d key_event_decoder_find_active_dir @ 0x1049712c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t key_event_decoder_find_active_dir(cls_105b5410 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (_DAT_8001053c/*SDRAM*/ == 0xffff) {
    iVar3 = 0;
    iVar2 = 0;
    do {
      iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), *(int *)(*(int *)(iVar2 + 0x105b5400/*ROM*/) * 4 + 0x105b52c4/*ROM*/));
      if (iVar1 != 0) {
        _DAT_8001053c/*SDRAM*/ = *(uint32_t *)(iVar3 * 4 + 0x105b5400/*ROM*/);
        return _DAT_8001053c/*SDRAM*/;
      }
      iVar2 = iVar2 + 4;
      iVar3 = iVar3 + 1;
    } while (iVar2 < 0x10);
  }
  return 0xffff;
}

/* @k10d key_event_decoder_poll_released_dir @ 0x10497198
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object to check a status condition and returns a cached
 *   value if the condition is met.
 * summary:
 *   The function checks if the global variable _DAT_8001053c is not 0xffff. If so, it calls
 *   virtual slot 2 of the object pointed to by param_1. If the virtual call returns 0, it
 *   resets _DAT_8001053c to 0xffff and returns the previous value of _DAT_8001053c.
 *   Otherwise, it returns 0xffff. This pattern suggests a one-shot status check or event
 *   consumption mechanism.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int key_event_decoder_poll_released_dir(cls_105b5410 *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0xffff;
  if ((_DAT_8001053c/*SDRAM*/ != 0xffff) &&
     (iVar2 = (((vtbl_entry*)(param_1->field_0x0))[2].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[2].adj,(uint32_t)_DAT_8001053c),
     iVar1 = _DAT_8001053c/*SDRAM*/, iVar2 == 0)) {
    _DAT_8001053c/*SDRAM*/ = 0xffff;
    iVar3 = iVar1;
  }
  return iVar3;
}

/* @k10d key_event_decoder_is_changed_and_pressed @ 0x104971d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */

uint32_t key_event_decoder_is_changed_and_pressed(int param_1,int param_2)

{
  bool bVar2;
  int iVar1;
  uint32_t uVar3;
  
  bVar2 = status_item_changed((KeyRecord *)(uintptr_t)((cls_105a8a1c *)(param_1 + 4)), param_2);
  uVar3 = 0;
  if ((bVar2) && (iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)((cls_105a8a1c *)(param_1 + 4)), param_2), iVar1 != 0)) {
    uVar3 = 1;
  }
  return uVar3;
}
