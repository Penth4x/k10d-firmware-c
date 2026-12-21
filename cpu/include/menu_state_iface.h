/* menu_state_iface.h - Unit 200 Batch 1 Phase B
 * Typed MenuStateInterface struct (cls_105b5224, 0x04 bytes).
 */

#ifndef __UNIT200_MENU_STATE_IFACE__
#define __UNIT200_MENU_STATE_IFACE__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct MenuStateInterface {
  uint32_t vtable;        /* +0x00: vtable (0x105b5224) */
} MenuStateInterface;

_Static_assert(sizeof(MenuStateInterface) == 0x04, "MenuStateInterface must be 0x04 bytes");
_Static_assert(offsetof(MenuStateInterface, vtable) == 0x00, "vtable at +0x00");

void menu_state_iface_new(MenuStateInterface *self);
void menu_state_iface_delete(MenuStateInterface *self, uint param_2);

#endif /* __UNIT200_MENU_STATE_IFACE__ */
