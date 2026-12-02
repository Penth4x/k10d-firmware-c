/* @k10d handle_fatal_task_error @ 0x1000db8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void handle_fatal_task_error(void)

{
  ushort *caller_r8;
  int caller_r9;
  
  if ((*caller_r8 & 2) == 0) {
    *(uint8_t *)(caller_r9 * 0x44 + 0x6a001c06) = 0x10;
  }
  else {
    cre_tsk_insert_setup();
  }
  return;
}
