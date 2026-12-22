/* ---------------------------------------------------------------------------
 * imgp_base_interface.h — ImgpBaseInterface (cls_105d4544, 0x04 B, 81 methods)
 *
 * Abstract base class for the Milbeaut PRIME IMGP imaging pipeline interface:
 * deleting destructor + 80 default virtual slot stubs (vtable 0x105d4544).
 * --------------------------------------------------------------------------- */
#ifndef K10D_IMGP_BASE_INTERFACE_H
#define K10D_IMGP_BASE_INTERFACE_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct ImgpBaseInterface {
    uint32_t vtable; /* +0x00: vtable pointer (0x105d4544) */
} ImgpBaseInterface;

_Static_assert(offsetof(ImgpBaseInterface, vtable) == 0x00, "ImgpBaseInterface.vtable");
_Static_assert(sizeof(ImgpBaseInterface) == 0x04, "ImgpBaseInterface size");

void imgp_base_interface_delete(ImgpBaseInterface *self, uint flags);
uint32_t imgp_base_vslot_ret0_104fcb2a(void);
uint32_t imgp_base_vslot_ret0_104fcb2e(void);
uint32_t imgp_base_vslot_ret0_104fcb32(void);
uint32_t imgp_base_vslot_ret0_104fcb36(void);
uint32_t imgp_base_vslot_ret0_104fcb3a(void);
uint32_t imgp_base_vslot_ret0_104fcb52(void);
uint32_t imgp_base_vslot_ret0_104fcb56(void);
uint32_t imgp_base_vslot_ret0_104fcb5a(void);
uint32_t imgp_base_vslot_ret0_104fcb5e(void);
uint32_t imgp_base_vslot_ret0_104fcb62(void);
uint32_t imgp_base_vslot_ret0_104fcb66(void);
uint32_t imgp_base_vslot_ret0_104fcb6a(void);
uint32_t imgp_base_vslot_ret0_104fcb6e(void);
uint32_t imgp_base_vslot_ret0_104fcb72(void);
uint32_t imgp_base_vslot_ret0_104fcb76(void);
uint32_t imgp_base_vslot_ret0_104fcb7e(void);
uint32_t imgp_base_vslot_ret0_104fcb82(void);
uint32_t imgp_base_vslot_ret0_104fcb86(void);
uint32_t imgp_base_vslot_ret0_104fcb8a(void);
uint32_t imgp_base_vslot_ret0_104fcb8e(void);
uint32_t imgp_base_vslot_ret0_104fcb92(void);
uint32_t imgp_base_vslot_ret0_104fcb96(void);
uint32_t imgp_base_vslot_ret0_104fcb9a(void);
uint32_t imgp_base_vslot_ret0_104fcb9e(void);
uint32_t imgp_base_vslot_ret0_104fcba2(void);
uint32_t imgp_base_vslot_ret0_104fcba6(void);
uint32_t imgp_base_vslot_ret0_104fcbaa(void);
uint32_t imgp_base_vslot_ret0_104fcbae(void);
uint32_t imgp_base_vslot_ret0_104fcbb2(void);
uint32_t imgp_base_vslot_ret0_104fcbb6(void);
uint32_t imgp_base_vslot_ret0_104fcbba(void);
uint32_t imgp_base_vslot_ret0_104fcbbe(void);
uint32_t imgp_base_vslot_ret0_104fcbc6(void);
uint32_t imgp_base_vslot_ret0_104fcbce(void);
uint32_t imgp_base_vslot_ret0_104fcbd2(void);
uint32_t imgp_base_vslot_ret0_104fcbda(void);
uint32_t imgp_base_vslot_ret0_104fcbde(void);
uint32_t imgp_base_vslot_ret0_104fcbe2(void);
uint32_t imgp_base_vslot_ret0_104fcbe6(void);
uint32_t imgp_base_vslot_ret0_104fcbea(void);
uint32_t imgp_base_vslot_ret0_104fcbee(void);
uint32_t imgp_base_vslot_ret0_104fcbf2(void);
uint32_t imgp_base_vslot_ret0_104fcbf6(void);
uint32_t imgp_base_vslot_ret0_104fcbfa(void);
uint32_t imgp_base_vslot_ret0_104fcbfe(void);
uint32_t imgp_base_vslot_ret0_104fcc02(void);
uint32_t imgp_base_vslot_ret0_104fcc06(void);
uint32_t imgp_base_vslot_ret0_104fcc0a(void);
uint32_t imgp_base_vslot_ret0_104fcc0e(void);
uint32_t imgp_base_vslot_ret0_104fcc12(void);
uint32_t imgp_base_vslot_ret0_104fcc16(void);
uint32_t imgp_base_vslot_ret0_104fcc1a(void);
uint32_t imgp_base_vslot_ret0_104fcc1e(void);
uint32_t imgp_base_vslot_ret0_104fcc22(void);
uint32_t imgp_base_vslot_ret0_104fcc26(void);
uint32_t imgp_base_vslot_ret0_104fcc2a(void);
uint32_t imgp_base_vslot_ret0_104fcc2e(void);
uint32_t imgp_base_vslot_ret0_104fcc32(void);
uint32_t imgp_base_vslot_ret0_104fcc36(void);
uint32_t imgp_base_vslot_ret0_104fcc3a(void);
uint32_t imgp_base_vslot_ret0_104fcc3e(void);
uint32_t imgp_base_vslot_ret0_104fcc46(void);
uint32_t imgp_base_vslot_ret0_104fcc4a(void);
uint32_t imgp_base_vslot_ret0_104fcc4e(void);
uint32_t imgp_base_vslot_ret0_104fcc52(void);
uint32_t imgp_base_vslot_ret0_104fcc56(void);
uint32_t imgp_base_vslot_ret0_104fcc5a(void);
uint32_t imgp_base_vslot_ret0_104fcc62(void);
uint32_t imgp_base_vslot_ret0_104fcc66(void);
uint32_t imgp_base_vslot_ret1_104fcb3e(void);
uint32_t imgp_base_vslot_ret1_104fcb42(void);
uint32_t imgp_base_vslot_ret1_104fcb46(void);
uint32_t imgp_base_vslot_ret1_104fcb4a(void);
uint32_t imgp_base_vslot_ret1_104fcb7a(void);
uint32_t imgp_base_vslot_ret1_104fcbc2(void);
uint32_t imgp_base_vslot_ret1_104fcbca(void);
uint32_t imgp_base_vslot_ret1_104fcbd6(void);
uint32_t imgp_base_vslot_ret1_104fcc42(void);
uint32_t imgp_base_vslot_ret1_104fcc5e(void);
uint32_t imgp_base_vslot_ret2_104fcb4e(void);

#endif /* K10D_IMGP_BASE_INTERFACE_H */
