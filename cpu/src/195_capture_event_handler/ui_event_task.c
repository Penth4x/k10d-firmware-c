/* ──────────────────────────────────────────────────────────────────────
 * ui_event_task.c — UiEventTask (cls_105b432c)
 * Unit 195: 4 functions consolidated from individual .c files.
 * Sorted by @k10d VA. Verbatim headers preserved.
 * ────────────────────────────────────────────────────────────────────── */
#include "frv_intrinsics.h"
#include "globals.h"
#include "structs.h"
#include "funcs.h"

/* @k10d ui_event_task_get_instance @ 0x10492ade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

uint32_t ui_event_task_get_instance(void)

{
  if (iRam80048f78 == 0) {
    iRam80048f78 = 1;
    cls_105b432c_new((void *)0x80048f38/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800104dc/*SDRAM*/);
  }
  return 0x80048f38/*SDRAM*/;
}

/* @k10d ui_event_task_init_fields @ 0x10492b10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Initializes specific fields of a 0x40-byte object by calling helper functions to set
 *   values at offsets 4, 0x24, 0x2c, and 0x34.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls four helper functions to
 *   initialize or set values at specific offsets within the object. It calls
 *   alloc_pool_and_init_task with offset 4, size 0x10, and other parameters, then calls
 *   forward_three_args_to_helper_10459d64 with offset 0x24, and
 *   forward_three_args_to_helper_10459edc twice with offsets 0x2c and 0x34. It returns 1
 *   upon completion. The specific roles of the helper functions are unknown, but the
 *   pattern suggests field initialization or configuration.
 * @end */

uint32_t ui_event_task_init_fields(cls_105b432c *param_1)

{
  alloc_pool_and_init_task(&param_1->base_105a2b50.base_105a2c1c,0x10,0x1000,4);
  forward_three_args_to_helper_10459d64(&param_1->field_0x24,1,0x1f);
  forward_three_args_to_helper_10459edc(&param_1->field_0x2c,1,1);
  forward_three_args_to_helper_10459edc(&param_1->field_0x34,1,1);
  return 1;
}

/* @k10d ui_event_task_stub_true @ 0x10492b60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

uint32_t ui_event_task_stub_true(void)

{
  return 1;
}

/* @k10d ui_event_task_stub_ret @ 0x10492b64
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 195_capture_event_handler (address-natural: after ui_event_task_stub_true 0x10492b60)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t ui_event_task_stub_ret(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
