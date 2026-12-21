/* @k10d dispatch_mode_change_request_1038b35c @ 0x1038b35c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 1-7 mode index to an internal code and invokes a virtual handler to apply the
 *   change.
 * summary:
 *   Retrieves an object pointer via menu_item_register and calls two virtual methods (slots
 *   3 and 1) to prepare state. It translates the input parameter into a specific value
 *   (0-6) and passes it to dispatch_mode_update_request_1038b660. Finally, it calls
 *   free_heap_block_if_flagged_1045bc54 with the local buffer and a constant 2, likely to
 *   finalize or notify the subsystem.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void dispatch_mode_change_request_1038b35c(int obj_ptr, uint32_t mode_index)

{
  int first_obj;
  int second_obj;
  uint32_t mapped_code;
  uint32_t work_buf[4];

  first_obj  = menu_item_register(obj_ptr,0x3100049);
  second_obj = menu_item_register(obj_ptr,0x310004a);

  /* vtable slot 3: prepare work_buf with this-adjusted self */
  ((vtbl_entry *)(*(int *)(first_obj + 0xc)))[3].fn(
      work_buf,
      ((vtbl_entry *)(*(int *)(first_obj + 0xc)))[3].adj + first_obj);

  /* vtable slot 1: notify with flag=1 */
  ((vtbl_entry *)(*(int *)(first_obj + 0xc)))[1].fn(
      *(short *)(*(int *)(first_obj + 0xc) + 8) + first_obj, 1);

  switch (mode_index) {
  case 1:  mapped_code = 1; break;
  case 2:  mapped_code = 3; break;
  case 3:  mapped_code = 5; break;
  case 4:  mapped_code = 2; break;
  case 5:  mapped_code = 4; break;
  case 6:  mapped_code = 0; break;
  case 7:  mapped_code = 6; break;
  default:
    /* out-of-range: reset both objects via vtable slot 1 with flag=0 */
    ((vtbl_entry *)(*(int *)(first_obj + 0xc)))[1].fn(
        *(short *)(*(int *)(first_obj + 0xc) + 8) + first_obj, 0);
    ((vtbl_entry *)(*(int *)(second_obj + 0xc)))[1].fn(
        *(short *)(*(int *)(second_obj + 0xc) + 8) + second_obj, 0);
    goto finalize;
  }

  dispatch_mode_update_request_1038b660(obj_ptr, second_obj, work_buf, mapped_code);

  /* vtable slot 1 on second object: confirm with flag=1 */
  ((vtbl_entry *)(*(int *)(second_obj + 0xc)))[1].fn(
      *(short *)(*(int *)(second_obj + 0xc) + 8) + second_obj, 1);

finalize:
  gui_point_delete((GuiPoint *)(void *)work_buf, 2);
  return;
}
