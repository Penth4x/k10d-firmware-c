#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "key_record.h"
#include "script_key_monitor.h"

/* @k10d get_or_init_sram_buffer_104b7278 @ 0x104b7278
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Returns a fixed SDRAM address, initializing it once via two unknown callees on first
 *   call.
 * summary:
 *   Checks the global iRam800495bc; if zero, sets it to 1 and calls
 *   alloc_and_init_0x48_object(0x80049574) and prepend_to_singly_linked_list(0x80010764).
 *   Always returns the constant 0x80049574. The two callees are unnamed, so the specific
 *   subsystem (e.g., image pipeline, metering) cannot be determined from the pseudocode
 *   alone.
 * @end */
uint32_t script_key_monitor_get_instance(void)

{
  if (iRam800495bc == 0) {
    iRam800495bc = 1;
    script_key_monitor_new((void *)0x80049574/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010764/*SDRAM*/);
  }
  return 0x80049574/*SDRAM*/;
}

/* @k10d copy_and_decode_status_flags @ 0x104b72aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
void script_key_monitor_update(int param_1,int param_2)

{
  uint8_t *puVar1;
  int iVar2;
  int iVar3;
  byte abStack_17 [15];
  
  puVar1 = ((uint8_t *)abStack_17 + 0xf);
  iVar3 = 0xf;
  do {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + param_1 + 4) = *(uint8_t *)(iVar3 + param_2 + 4);
  } while (iVar3 != 0);
  iVar3 = 0xf;
  do {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + param_1 + 0x13) = *(uint8_t *)(iVar3 + param_2 + 0x13);
  } while (iVar3 != 0);
  iVar3 = 0xf;
  do {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + param_1 + 0x22) = *(uint8_t *)(iVar3 + param_2 + 0x22);
  } while (iVar3 != 0);
  iVar3 = 0xf;
  do {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + param_1 + 0x31) = *(uint8_t *)(iVar3 + param_2 + 0x31);
  } while (iVar3 != 0);
  *(uint8_t *)(param_1 + 0x40) = 0;
  *(uint8_t *)(param_1 + 0x42) = 0;
  if (*(char *)(param_1 + 0x41) == '\0') {
    return;
  }
  key_record_copy_newly_asserted((KeyRecord *)(uintptr_t)((int)(param_1)), (uint8_t *)(uintptr_t)((int)(abStack_17)));
  iVar3 = 0;
  do {
    puVar1[-0xf] = puVar1[-0xf] & *(byte *)(iVar3 + 0x105b89b8/*ROM*/);
    if (puVar1[-0xf] != '\0') {
      iVar2 = 0;
      goto LAB_104b7342;
    }
    iVar3 = iVar3 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar3 < 0xf);
  goto LAB_104b7384;
  while( true ) {
    iVar2 = iVar2 + 1;
    abStack_17[iVar3] = (byte)((int)(uint)abStack_17[iVar3] >> 1);
    if (7 < iVar2) break;
LAB_104b7342:
    if ((abStack_17[iVar3] & 1) == 1) {
      *(uint8_t *)(param_1 + 0x42) = 1;
      *(uint8_t *)(param_1 + 0x41) = 0;
      *(int *)(param_1 + 0x44) = iVar3 * 10 + iVar2;
      break;
    }
  }
LAB_104b7384:
  if (*(char *)(param_1 + 0x42) == '\0') {
    *(uint8_t *)(param_1 + 0x40) = 1;
  }
  return;
}

/* @k10d read_offset_0x44 @ 0x104b7398
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
uint32_t script_key_monitor_get_key_code(int param_1)

{
  return *(uint32_t *)(param_1 + 0x44);
}

/* @k10d read_byte_at_offset_0x42 @ 0x104b739e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
uint8_t script_key_monitor_is_matched(int param_1)

{
  return *(uint8_t *)(param_1 + 0x42);
}

/* @k10d clear_two_struct_fields_104b73a4 @ 0x104b73a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
void script_key_monitor_clear_match(int param_1)

{
  *(uint8_t *)(param_1 + 0x42) = 0;
  *(uint32_t *)(param_1 + 0x44) = 0xff;
  return;
}

/* @k10d set_two_flag_bytes @ 0x104b73b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * purpose:
 *   Sets two consecutive bytes at offsets 0x40 and 0x41 of a structure to 1.
 * summary:
 *   The function takes a pointer in param_1 and writes the value 1 to the bytes at offsets
 *   0x40 and 0x41. It has no callees and performs no other operations. The specific meaning
 *   of these flags is unknown without further context.
 * @end */
void script_key_monitor_arm(int param_1)

{
  *(uint8_t *)(param_1 + 0x40) = 1;
  *(uint8_t *)(param_1 + 0x41) = 1;
  return;
}

/* @k10d clear_byte_at_offset_0x40 @ 0x104b73be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 219_script_shutter_control (unit names are model-proposed)
 * @end */
void script_key_monitor_disarm(int param_1)

{
  *(uint8_t *)(param_1 + 0x40) = 0;
  return;
}

/* @k10d FUN_104b73c6 @ 0x104b73c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 219_script_shutter_control (address-natural: after clear_byte_at_offset_0x40 0x104b73be)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t script_key_monitor_is_active(int param_1)

{
  return *(uint8_t *)(param_1 + 0x40);
}

/* @k10d alloc_and_init_0x48_object @ 0x104b73cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
cls_105a8a1c * script_key_monitor_new(cls_105a8a1c *param_1)

{
  if ((param_1 != (cls_105a8a1c *)0x0) ||
     (param_1 = (cls_105a8a1c *)heap_alloc((void *)0x48), param_1 != (cls_105a8a1c *)0x0)) {
    key_record_new((KeyRecord *)(uintptr_t)(param_1));
    *(uint8_t *)&param_1[0x10].field_0x0 = 0;
    *(uint8_t *)((int)&param_1[0x10].field_0x0 + 1) = 0;
    *(uint8_t *)((int)&param_1[0x10].field_0x0 + 2) = 0;
    param_1[0x11].field_0x0 = (uintptr_t)((void *)0xff);
  }
  return param_1;
}

/* @k10d delete_object_with_flag_104b740c @ 0x104b740c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * purpose:
 *   Calls a delete routine on an object and frees its heap block if the flag bit is set.
 * summary:
 *   Checks that param_1 is non-NULL, then calls key_record_delete with a second argument
 *   of 2. If bit 0 of param_2 is set, it calls heap_free on param_1. This follows the C++
 *   operator delete pattern where the destructor is invoked before freeing memory.
 * @end */
void script_key_monitor_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) &&
     (key_record_delete((KeyRecord *)(uintptr_t)((cls_105a8a1c *)param_1), 2), (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}
