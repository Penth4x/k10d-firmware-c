/* @k10d event_dispatcher @ 0x104fb05c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_event_to_handlers)
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Scans a table of 8 event-handler pairs and invokes the matching handler's virtual
 *   method for the given event ID.
 * summary:
 *   Iterates through 8 entries in a structure starting at param_1. For each entry, it
 *   checks if the event ID at offset 0x88+4*i matches param_2. If it matches and the
 *   handler object pointer at offset 8+4*i is non-null, it calls virtual slot 2 (vtable
 *   offset 0x14) on that object, passing the adjusted this pointer, the event ID, and
 *   param_3. The return value of the last matching handler call is returned.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t event_dispatcher(cls_105d4190 *obj, int event_id, uint32_t event_data)

{
  int *handler;
  uint32_t result;
  int byte_offset;
  int remaining;

  result = 0;
  remaining = 7;
  byte_offset = 0;
  do {
    if ((*(int *)((int)obj + byte_offset + 0x88) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 8), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    if ((*(int *)((int)obj + byte_offset + 0x8c) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 0xc), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    if ((*(int *)((int)obj + byte_offset + 0x90) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 0x10), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    if ((*(int *)((int)obj + byte_offset + 0x94) == event_id) &&
       (handler = *(int **)((int)obj + byte_offset + 0x14), handler != (int *)0x0)) {
      result = (((vtbl_entry*)(*handler))[2].fn)
                         ((int)((vtbl_entry*)(*handler))[2].adj + (int)handler, event_id, event_data);
    }
    remaining = remaining + -1;
    byte_offset = byte_offset + 0x10;
  } while (-1 < remaining);
  return result;
}
