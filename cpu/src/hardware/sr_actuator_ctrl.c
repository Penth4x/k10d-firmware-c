/* Target #182 Phase B: ExifTagFactories (cls_1061e380/3d0/420/470), GuiSpacerProxy (cls_1061e4c0),
 * KeyEventPairStore (0x8005b13c), and Service Menu 24x48 Bitmap Font Blitter (67 functions).
 * Completes 100% typing of cpu/src/hardware/.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sys_param_mgr.h"
#include "ae_param_mgr.h"
#include "exif_gui_font_ops.h"
#include "exif_subifd_tag_entry.h"
#include "exif_tag_entry.h"
#include "exif_tag_factory_base.h"
#include "gui_component.h"
#include "gui_drawable.h"
#include "gui_leaf.h"
#include "exif_sr_meta_ops.h"

/* =========================================================================
 * ExifDngPrivateFactory (cls_1061e380, 0x08 B, SDRAM singleton 0x8005b108)
 * ========================================================================= */

/* @k10d get_or_create_singleton_object_10533898 @ 0x10533898
 * name: verified (ExifDngPrivateFactory singleton accessor at SDRAM 0x8005b108)
 * unit: hardware
 * @end */
ExifDngPrivateFactory *exif_dng_factory_get_instance(void)
{
    if (iRam8005b110 == 0) {
        iRam8005b110 = 1;
        exif_dng_factory_new((ExifDngPrivateFactory *)0x8005b108/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x80014890/*SDRAM*/);
    }
    return (ExifDngPrivateFactory *)0x8005b108/*SDRAM*/;
}

/* @k10d store_result_at_offset_four_105338ca @ 0x105338ca
 * name: verified (ExifDngPrivateFactory vslot[2]: bind sub_factory from 0x10516ff2)
 * unit: hardware
 * @end */
uint32_t exif_dng_factory_init(ExifDngPrivateFactory *self)
{
    self->sub_factory = (void *)exif_pef_factory_get_instance();
    return 1U;
}

/* @k10d dispatch_event_via_vtable_chain @ 0x105338e4
 * name: verified (ExifDngPrivateFactory vslot[3]: create SubIFD, DNGPrivate, ExifTag, or delegate)
 * unit: hardware
 * @end */
void exif_dng_factory_create_tag(ExifDngPrivateFactory *self,
                                 uint32_t tag_id,
                                 uint32_t tag_type,
                                 int count,
                                 uint32_t val)
{
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->base.vtable;
    int match;
    uint32_t auStack_1c[1];

    match = vt[5].fn((int)(uintptr_t)self + (int)vt[5].adj, tag_id, tag_type, count);
    if (match == 0) {
        match = vt[6].fn((int)(uintptr_t)self + (int)vt[6].adj, tag_id);
        if (match == 0) {
            match = (int)exif_dng_factory_is_direct_tag((uint32_t)(uintptr_t)self, tag_id);
            if (match == 0) {
                const vtbl_entry *sub_vt = *(const vtbl_entry *const *)self->sub_factory;
                auStack_1c[0] = val;
                sub_vt[3].fn((void *)((int)(uintptr_t)self->sub_factory + (int)sub_vt[3].adj),
                             tag_id, tag_type, count, auStack_1c[0]);
            } else {
                auStack_1c[0] = val;
                exif_tag_entry_new((ExifTagEntry *)0, (uint16_t)tag_id, (uint16_t)tag_type, (uint32_t)count, auStack_1c[0]);
            }
        } else {
            auStack_1c[0] = val;
            construct_cls_105fa778_object(0, tag_id, tag_type, count);
        }
    } else {
        auStack_1c[0] = val;
        exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)0, tag_id, tag_type, (uint32_t)count, auStack_1c[0]);
    }
}

/* @k10d return_0_stub_1053398c @ 0x1053398c
 * name: verified (ExifDngPrivateFactory vslot[4]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_dng_factory_vslot4_zero(void)
{
    return 0U;
}

/* @k10d invoke_virtual_slot_11_10533990 @ 0x10533990
 * name: verified (ExifDngPrivateFactory vslot[5]: forward to sub_factory vslot[5])
 * unit: hardware
 * @end */
void exif_dng_factory_vslot5_fwd(ExifDngPrivateFactory *self)
{
    const vtbl_entry *vt = *(const vtbl_entry *const *)self->sub_factory;
    vt[5].fn((void *)((int)(uintptr_t)self->sub_factory + (int)vt[5].adj));
}

/* @k10d FUN_105339aa @ 0x105339aa
 * name: verified (ExifDngPrivateFactory vslot[6]: true iff tag_id == 0xc634 DNGPrivateData)
 * unit: hardware
 * @end */
bool exif_dng_factory_is_dng_private(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    return tag_id == 0xc634;
}

/* @k10d invoke_virtual_slot_seven_105339b8 @ 0x105339b8
 * name: verified (ExifDngPrivateFactory vslot[7]: forward to sub_factory vslot[7])
 * unit: hardware
 * @end */
void exif_dng_factory_vslot7_fwd(ExifDngPrivateFactory *self)
{
    const vtbl_entry *vt = *(const vtbl_entry *const *)self->sub_factory;
    vt[7].fn((void *)((int)(uintptr_t)self->sub_factory + (int)vt[7].adj));
}

/* @k10d invoke_virtual_slot_if_param2_not_330_105339d2 @ 0x105339d2
 * name: verified (ExifDngPrivateFactory vslot[9]: forward to sub_factory vslot[9] unless tag 0x14a)
 * unit: hardware
 * @end */
void exif_dng_factory_vslot9_fwd(ExifDngPrivateFactory *self, int tag_id)
{
    if (tag_id != 0x14a) {
        const vtbl_entry *vt = *(const vtbl_entry *const *)self->sub_factory;
        vt[9].fn((void *)((int)(uintptr_t)self->sub_factory + (int)vt[9].adj), tag_id);
    }
}

/* @k10d return_0_stub_105339f4 @ 0x105339f4
 * name: verified (ExifDngPrivateFactory vslot[8]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_dng_factory_vslot8_zero(void)
{
    return 0U;
}

/* @k10d return_zero_stub_105339f8 @ 0x105339f8
 * name: verified (ExifDngPrivateFactory helper: always returns 0; noipa preserves call site)
 * unit: hardware
 * @end */
__attribute__((noipa))
uint32_t exif_dng_factory_is_direct_tag(uint32_t self_raw, uint32_t tag_id)
{
    (void)self_raw;
    (void)tag_id;
    return 0U;
}

/* @k10d cls_1061e380_new @ 0x105339fc
 * name: verified (ExifDngPrivateFactory constructor: heap_alloc(0x08), vtable 0x1061e380)
 * unit: hardware
 * @end */
ExifTagFactoryBase *exif_dng_factory_new(ExifDngPrivateFactory *self)
{
    if ((self != (ExifDngPrivateFactory *)0) ||
        (self = (ExifDngPrivateFactory *)heap_alloc((void *)sizeof(ExifDngPrivateFactory)),
         self != (ExifDngPrivateFactory *)0)) {
        exif_tag_factory_base_new(&self->base);
        self->base.vtable = 0x1061e380U;
        self->sub_factory = (void *)0;
    }
    return (self != (ExifDngPrivateFactory *)0) ? &self->base : (ExifTagFactoryBase *)0;
}

/* @k10d cls_1061e380_delete @ 0x10533a36
 * name: verified (ExifDngPrivateFactory deleting destructor, vtable 0x1061e380)
 * unit: hardware
 * @end */
void exif_dng_factory_delete(ExifDngPrivateFactory *self, uint32_t flags)
{
    if (self != (ExifDngPrivateFactory *)0) {
        self->base.vtable = 0x1061e380U;
        exif_tag_factory_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* =========================================================================
 * ExifInteropMakerFactory (cls_1061e3d0, 0x08 B, SDRAM singleton 0x8005b114)
 * ========================================================================= */

/* @k10d get_or_init_ram_object_10533a6c @ 0x10533a6c
 * name: verified (ExifInteropMakerFactory singleton accessor at SDRAM 0x8005b114)
 * unit: hardware
 * @end */
ExifInteropMakerFactory *exif_interop_factory_get_instance(void)
{
    if (iRam8005b11c == 0) {
        iRam8005b11c = 1;
        exif_interop_factory_new((ExifInteropMakerFactory *)0x8005b114/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x800148a4/*SDRAM*/);
    }
    return (ExifInteropMakerFactory *)0x8005b114/*SDRAM*/;
}

/* @k10d return_true_stub_10533a9e @ 0x10533a9e
 * name: verified (ExifInteropMakerFactory vslot[2]: init returning 1)
 * unit: hardware
 * @end */
uint32_t exif_interop_factory_init(void)
{
    return 1U;
}

/* @k10d dispatch_virtual_slot_three_10533aa2 @ 0x10533aa2
 * name: verified (ExifInteropMakerFactory vslot[3]: create SubIFD, MakerNote, or ExifTag)
 * unit: hardware
 * @end */
uint32_t exif_interop_factory_create_tag(ExifInteropMakerFactory *self,
                                         int tag_id,
                                         uint32_t tag_type,
                                         int count,
                                         uint32_t val)
{
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->base.vtable;
    int match;
    uint32_t ret = 0U;
    uint32_t auStack_20[1];

    match = vt[5].fn((int)(uintptr_t)self + (int)vt[5].adj, tag_id, tag_type, count);
    if (match == 0) {
        match = vt[6].fn((int)(uintptr_t)self + (int)vt[6].adj, tag_id);
        if (match == 0) {
            match = (int)exif_interop_factory_is_valid_tag(self, tag_id);
            if (match != 0) {
                auStack_20[0] = val;
                ret = (uint32_t)(uintptr_t)exif_tag_entry_new((ExifTagEntry *)0, (uint16_t)tag_id, (uint16_t)tag_type, (uint32_t)count, auStack_20[0]);
            }
        } else {
            auStack_20[0] = val;
            ret = construct_cls_105fa778_object(0, (uint32_t)tag_id, tag_type, count);
        }
    } else {
        auStack_20[0] = val;
        ret = (uint32_t)(uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)0, (uint32_t)tag_id, tag_type, (uint32_t)count, auStack_20[0]);
    }
    return ret;
}

/* @k10d return_0_stub_10533b3a @ 0x10533b3a
 * name: verified (ExifInteropMakerFactory vslot[4]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_interop_factory_vslot4_zero(void)
{
    return 0U;
}

/* @k10d FUN_10533b3e @ 0x10533b3e
 * name: verified (ExifInteropMakerFactory vslot[5]: true iff tag_id == 0xa005 InteropIFD)
 * unit: hardware
 * @end */
bool exif_interop_factory_is_interop_ifd(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    return tag_id == 0xa005;
}

/* @k10d FUN_10533b4c @ 0x10533b4c
 * name: verified (ExifInteropMakerFactory vslot[6]: true iff tag_id == 0x927c MakerNote)
 * unit: hardware
 * @end */
bool exif_interop_factory_is_makernote(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    return tag_id == 0x927c;
}

/* @k10d FUN_10533b5a @ 0x10533b5a
 * name: verified (ExifInteropMakerFactory vslot[7]: returns 2 for 0xa005 else -1)
 * unit: hardware
 * @end */
uint32_t exif_interop_factory_get_subifd_idx(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    return (tag_id == 0xa005) ? 2U : 0xffffffffU;
}

/* @k10d handle_message_0xa005_10533b6a @ 0x10533b6a
 * name: verified (ExifInteropMakerFactory vslot[8]: bind interop_ifd for tag 0xa005)
 * unit: hardware
 * @end */
bool exif_interop_factory_set_subifd(ExifInteropMakerFactory *self, int tag_id, void *ifd)
{
    if (tag_id == 0xa005) {
        self->interop_ifd = ifd;
    }
    return tag_id == 0xa005;
}

/* @k10d FUN_10533b7e @ 0x10533b7e
 * name: verified (ExifInteropMakerFactory vslot[9]: get interop_ifd for tag 0xa005)
 * unit: hardware
 * @end */
uint32_t exif_interop_factory_get_subifd(ExifInteropMakerFactory *self, int tag_id)
{
    if (tag_id == 0xa005) {
        return (uint32_t)(uintptr_t)self->interop_ifd;
    }
    return 0U;
}

/* @k10d check_event_id_allowed @ 0x10533b90
 * name: verified (ExifInteropMakerFactory: EXIF SubIFD allowed tag whitelist)
 * unit: hardware
 * @end */
uint32_t exif_interop_factory_is_valid_tag(void *self, int tag_id)
{
    (void)self;
    if (tag_id != 0x9208) {
        if (tag_id < 0x9209) {
            if (tag_id != 0x8827) {
                if (tag_id < 0x8828) {
                    if ((tag_id != 1) && (tag_id != 2) && (tag_id != 0x829a) && (tag_id != 0x829d)) {
                        return 0U;
                    }
                } else if ((tag_id != 0x9000) && (tag_id != 0x9003) &&
                           (tag_id != 0x9204) && (tag_id != 0x9207)) {
                    return 0U;
                }
            }
        } else if (tag_id != 0xa003) {
            if (tag_id < 0xa004) {
                if ((tag_id != 0x9209) && (tag_id != 0x920a) &&
                    (tag_id != 0xa001) && (tag_id != 0xa002)) {
                    return 0U;
                }
            } else if ((tag_id != 0xa005) && (tag_id != 0xa408) &&
                       (tag_id != 0xa409) && (tag_id != 0xa40a)) {
                return 0U;
            }
        }
    }
    return 1U;
}

/* @k10d cls_1061e3d0_new @ 0x10533c38
 * name: verified (ExifInteropMakerFactory constructor: heap_alloc(0x08), vtable 0x1061e3d0)
 * unit: hardware
 * @end */
ExifTagFactoryBase *exif_interop_factory_new(ExifInteropMakerFactory *self)
{
    if ((self != (ExifInteropMakerFactory *)0) ||
        (self = (ExifInteropMakerFactory *)heap_alloc((void *)sizeof(ExifInteropMakerFactory)),
         self != (ExifInteropMakerFactory *)0)) {
        exif_tag_factory_base_new(&self->base);
        self->base.vtable = 0x1061e3d0U;
        self->interop_ifd = (void *)0;
    }
    return (self != (ExifInteropMakerFactory *)0) ? &self->base : (ExifTagFactoryBase *)0;
}

/* @k10d cls_1061e3d0_delete @ 0x10533c72
 * name: verified (ExifInteropMakerFactory deleting destructor, vtable 0x1061e3d0)
 * unit: hardware
 * @end */
void exif_interop_factory_delete(ExifInteropMakerFactory *self, uint32_t flags)
{
    if (self != (ExifInteropMakerFactory *)0) {
        self->base.vtable = 0x1061e3d0U;
        exif_tag_factory_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* =========================================================================
 * ExifStdTagFactory (cls_1061e420, 0x04 B, SDRAM singleton 0x8005b120)
 * ========================================================================= */

/* @k10d get_or_create_singleton_object_10533ca8 @ 0x10533ca8
 * name: verified (ExifStdTagFactory singleton accessor at SDRAM 0x8005b120)
 * unit: hardware
 * @end */
ExifStdTagFactory *exif_std_factory_get_instance(void)
{
    if (iRam8005b124 == 0) {
        iRam8005b124 = 1;
        exif_std_factory_new((ExifStdTagFactory *)0x8005b120/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x800148b8/*SDRAM*/);
    }
    return (ExifStdTagFactory *)0x8005b120/*SDRAM*/;
}

/* @k10d return_true_constant_10533cda @ 0x10533cda
 * name: verified (ExifStdTagFactory vslot[2]: init returning 1)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_init(void)
{
    return 1U;
}

/* @k10d call_helper_if_flag_set_10533cde @ 0x10533cde
 * name: verified (ExifStdTagFactory vslot[3]: create ExifTagEntry if tag_id valid)
 * unit: hardware
 * @end */
void exif_std_factory_create_tag(uint32_t self_raw,
                                 uint16_t tag_id,
                                 uint16_t tag_type,
                                 uint32_t count,
                                 uint32_t val)
{
    uint32_t auStack_18[1];

    if (exif_std_factory_is_valid_tag(self_raw, (int)(uint32_t)tag_id) != 0U) {
        auStack_18[0] = val;
        exif_tag_entry_new((ExifTagEntry *)0, tag_id, tag_type, count, auStack_18[0]);
    }
}

/* @k10d return_0_stub_10533d12 @ 0x10533d12
 * name: verified (ExifStdTagFactory vslot[4]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_vslot4_zero(void) { return 0U; }

/* @k10d return_0_stub_10533d16 @ 0x10533d16
 * name: verified (ExifStdTagFactory vslot[5]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_vslot5_zero(void) { return 0U; }

/* @k10d return_0_stub_10533d1a @ 0x10533d1a
 * name: verified (ExifStdTagFactory vslot[6]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_vslot6_zero(void) { return 0U; }

/* @k10d return_0xffffffff_stub_10533d1e @ 0x10533d1e
 * name: verified (ExifStdTagFactory vslot[7]: returns -1)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_vslot7_neg1(void) { return 0xffffffffU; }

/* @k10d return_0_stub_10533d24 @ 0x10533d24
 * name: verified (ExifStdTagFactory vslot[8]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_vslot8_zero(void) { return 0U; }

/* @k10d return_0_stub_10533d28 @ 0x10533d28
 * name: verified (ExifStdTagFactory vslot[9]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_vslot9_zero(void) { return 0U; }

/* @k10d validate_event_code @ 0x10533d2c
 * name: verified (ExifStdTagFactory: Pentax MakerNote allowed tag whitelist)
 * unit: hardware
 * @end */
uint32_t exif_std_factory_is_valid_tag(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    if (tag_id != 0x20) {
        if (tag_id < 0x21) {
            if (tag_id != 0xc) {
                if (tag_id < 0xd) {
                    if ((tag_id != 2) && (tag_id != 3) && (tag_id != 4) && (tag_id != 8)) {
                        return 0U;
                    }
                } else if (tag_id != 0x18) {
                    if (tag_id < 0x19) {
                        if ((tag_id != 0xd) && (tag_id != 0xe)) {
                            return 0U;
                        }
                    } else if ((tag_id != 0x19) && (tag_id != 0x1f)) {
                        return 0U;
                    }
                }
            }
        } else if (tag_id != 0x3e) {
            if (tag_id < 0x3f) {
                if ((tag_id != 0x21) && (tag_id != 0x33) && (tag_id != 0x34) && (tag_id != 0x37)) {
                    return 0U;
                }
            } else if (tag_id != 0x4f) {
                if (tag_id < 0x50) {
                    if ((tag_id != 0x3f) && (tag_id != 0x4d)) {
                        return 0U;
                    }
                } else if ((tag_id != 0x50) && (tag_id != 0x222)) {
                    return 0U;
                }
            }
        }
    }
    return 1U;
}

/* @k10d cls_1061e420_new @ 0x10533dc2
 * name: verified (ExifStdTagFactory constructor: heap_alloc(0x04), vtable 0x1061e420)
 * unit: hardware
 * @end */
ExifTagFactoryBase *exif_std_factory_new(ExifStdTagFactory *self)
{
    if ((self != (ExifStdTagFactory *)0) ||
        (self = (ExifStdTagFactory *)heap_alloc((void *)sizeof(ExifStdTagFactory)),
         self != (ExifStdTagFactory *)0)) {
        exif_tag_factory_base_new(&self->base);
        self->base.vtable = 0x1061e420U;
    }
    return (self != (ExifStdTagFactory *)0) ? &self->base : (ExifTagFactoryBase *)0;
}

/* @k10d cls_1061e420_delete @ 0x10533df6
 * name: verified (ExifStdTagFactory deleting destructor, vtable 0x1061e420)
 * unit: hardware
 * @end */
void exif_std_factory_delete(ExifStdTagFactory *self, uint32_t flags)
{
    if (self != (ExifStdTagFactory *)0) {
        self->base.vtable = 0x1061e420U;
        exif_tag_factory_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* =========================================================================
 * ExifRootIfdFactory (cls_1061e470, 0x10 B, SDRAM singleton 0x8005b128)
 * ========================================================================= */

/* @k10d get_or_create_singleton_object_10533e2c @ 0x10533e2c
 * name: verified (ExifRootIfdFactory singleton accessor at SDRAM 0x8005b128)
 * unit: hardware
 * @end */
ExifRootIfdFactory *exif_root_factory_get_instance(void)
{
    if (iRam8005b138 == 0) {
        iRam8005b138 = 1;
        exif_root_factory_new((ExifRootIfdFactory *)0x8005b128/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x800148cc/*SDRAM*/);
    }
    return (ExifRootIfdFactory *)0x8005b128/*SDRAM*/;
}

/* @k10d return_true_stub_10533e5e @ 0x10533e5e
 * name: verified (ExifRootIfdFactory vslot[2]: init returning 1)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_init(void)
{
    return 1U;
}

/* @k10d dispatch_virtual_slot5_or_init @ 0x10533e62
 * name: verified (ExifRootIfdFactory vslot[3]: create SubIFD or TIFF/IFD0 ExifTagEntry)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_create_tag(ExifRootIfdFactory *self,
                                      int tag_id,
                                      uint32_t tag_type,
                                      int count,
                                      uint32_t val)
{
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->base.vtable;
    int match;
    uint32_t ret = 0U;
    uint32_t auStack_20[1];

    match = vt[5].fn((int)(uintptr_t)self + (int)vt[5].adj, tag_id, tag_type, count);
    if (match == 0) {
        match = (int)exif_root_factory_is_valid_tag(self, tag_id);
        if (match != 0) {
            auStack_20[0] = val;
            ret = (uint32_t)(uintptr_t)exif_tag_entry_new((ExifTagEntry *)0, (uint16_t)tag_id, (uint16_t)tag_type, (uint32_t)count, auStack_20[0]);
        }
    } else {
        auStack_20[0] = val;
        ret = (uint32_t)(uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)0, (uint32_t)tag_id, tag_type, (uint32_t)count, auStack_20[0]);
    }
    return ret;
}

/* @k10d return_0_stub_10533ecc @ 0x10533ecc
 * name: verified (ExifRootIfdFactory vslot[4]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_vslot4_zero(void)
{
    return 0U;
}

/* @k10d FUN_10533ed0 @ 0x10533ed0
 * name: verified (ExifRootIfdFactory vslot[5]: true iff tag_id in {0x14a, 0x8769, 0x8825})
 * unit: hardware
 * @end */
uint32_t exif_root_factory_is_subifd_tag(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    if ((tag_id == 0x14a) || (tag_id == 0x8769) || (tag_id == 0x8825)) {
        return 1U;
    }
    return 0U;
}

/* @k10d return_0_stub_10533ef0 @ 0x10533ef0
 * name: verified (ExifRootIfdFactory vslot[6]: returns 0)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_vslot6_zero(void)
{
    return 0U;
}

/* @k10d FUN_10533ef4 @ 0x10533ef4
 * name: verified (ExifRootIfdFactory vslot[7]: map SubIFD tag 0x14a->0, 0x8769->1, 0x8825->3, else -1)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_get_subifd_idx(uint32_t self_raw, int tag_id)
{
    (void)self_raw;
    if (tag_id == 0x14a) {
        return 0U;
    }
    if (tag_id == 0x8769) {
        return 1U;
    }
    if (tag_id == 0x8825) {
        return 3U;
    }
    return 0xffffffffU;
}

/* @k10d set_pointer_by_type_id_10533f1e @ 0x10533f1e
 * name: verified (ExifRootIfdFactory vslot[8]: bind sub_ifd/exif_ifd/gps_ifd by tag)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_set_subifd(ExifRootIfdFactory *self, int tag_id, void *ifd)
{
    if (tag_id == 0x14a) {
        self->sub_ifd = ifd;
        return 1U;
    }
    if (tag_id == 0x8769) {
        self->exif_ifd = ifd;
        return 1U;
    }
    if (tag_id == 0x8825) {
        self->gps_ifd = ifd;
        return 1U;
    }
    return 0U;
}

/* @k10d FUN_10533f4e @ 0x10533f4e
 * name: verified (ExifRootIfdFactory vslot[9]: get sub_ifd/exif_ifd/gps_ifd by tag)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_get_subifd(ExifRootIfdFactory *self, int tag_id)
{
    if (tag_id == 0x14a) {
        return (uint32_t)(uintptr_t)self->sub_ifd;
    }
    if (tag_id == 0x8769) {
        return (uint32_t)(uintptr_t)self->exif_ifd;
    }
    if (tag_id == 0x8825) {
        return (uint32_t)(uintptr_t)self->gps_ifd;
    }
    return 0U;
}

/* @k10d check_event_code_validity @ 0x10533f7a
 * name: verified (ExifRootIfdFactory: TIFF IFD0 allowed tag whitelist)
 * unit: hardware
 * @end */
uint32_t exif_root_factory_is_valid_tag(void *self, int tag_id)
{
    (void)self;
    if (tag_id != 0x112) {
        if (tag_id < 0x113) {
            if (tag_id != 0x103) {
                if (tag_id < 0x104) {
                    if ((tag_id != 0xfe) && (tag_id != 0x100) && (tag_id != 0x101) && (tag_id != 0x102)) {
                        return 0U;
                    }
                } else if ((tag_id != 0x106) && (tag_id != 0x10f) &&
                           (tag_id != 0x110) && (tag_id != 0x111)) {
                    return 0U;
                }
            }
        } else if (tag_id != 0x131) {
            if (tag_id < 0x132) {
                if ((tag_id != 0x115) && (tag_id != 0x116) && (tag_id != 0x117) && (tag_id != 0x11c)) {
                    return 0U;
                }
            } else if ((tag_id != 0x14a) && (tag_id != 0x201) && (tag_id != 0x202) && (tag_id != 0x8769)) {
                return 0U;
            }
        }
    }
    return 1U;
}

/* @k10d cls_1061e470_new @ 0x10534028
 * name: verified (ExifRootIfdFactory constructor: heap_alloc(0x10), vtable 0x1061e470)
 * unit: hardware
 * @end */
ExifTagFactoryBase *exif_root_factory_new(ExifRootIfdFactory *self)
{
    if ((self != (ExifRootIfdFactory *)0) ||
        (self = (ExifRootIfdFactory *)heap_alloc((void *)sizeof(ExifRootIfdFactory)),
         self != (ExifRootIfdFactory *)0)) {
        exif_tag_factory_base_new(&self->base);
        self->base.vtable = 0x1061e470U;
        self->sub_ifd = (void *)0;
        self->exif_ifd = (void *)0;
        self->gps_ifd = (void *)0;
    }
    return (self != (ExifRootIfdFactory *)0) ? &self->base : (ExifTagFactoryBase *)0;
}

/* @k10d cls_1061e470_delete @ 0x1053406a
 * name: verified (ExifRootIfdFactory deleting destructor, vtable 0x1061e470)
 * unit: hardware
 * @end */
void exif_root_factory_delete(ExifRootIfdFactory *self, uint32_t flags)
{
    if (self != (ExifRootIfdFactory *)0) {
        self->base.vtable = 0x1061e470U;
        exif_tag_factory_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* =========================================================================
 * GuiSpacerProxy (cls_1061e4c0, 0x14 B, GuiLeaf + child ptr)
 * ========================================================================= */

/* @k10d write_field_at_offset_0x10 @ 0x105340a0
 * name: verified (GuiSpacerProxy: bind child GuiComponent pointer at +0x10)
 * unit: hardware
 * @end */
void gui_spacer_proxy_set_child(GuiSpacerProxy *self, void *child)
{
    self->child = child;
}

/* @k10d cls_1061e4c0_new @ 0x105340a6
 * name: verified (GuiSpacerProxy constructor: heap_alloc(0x14), vtable 0x1061e4c0)
 * unit: hardware
 * @end */
GuiSpacerProxy *gui_spacer_proxy_new(GuiSpacerProxy *self)
{
    if ((self != (GuiSpacerProxy *)0) ||
        (self = (GuiSpacerProxy *)heap_alloc((void *)sizeof(GuiSpacerProxy)),
         self != (GuiSpacerProxy *)0)) {
        gui_leaf_new(&self->base);
        self->base.vtable = (const vtbl_entry *)(void *)&DAT_1061e4c0;
        self->child = (void *)0;
    }
    return self;
}

/* @k10d cls_1061e4c0_delete @ 0x105340e2
 * name: verified (GuiSpacerProxy deleting destructor, destroys child via vslot[6])
 * unit: hardware
 * @end */
void gui_spacer_proxy_delete(GuiSpacerProxy *self, uint32_t flags)
{
    if (self != (GuiSpacerProxy *)0) {
        self->base.vtable = (const vtbl_entry *)(void *)&DAT_1061e4c0;
        if (self->child != (void *)0) {
            const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
            cvt[6].fn((int)(uintptr_t)self->child + (int)cvt[6].adj, 3);
        }
        gui_leaf_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d invoke_virtual_slot_8_on_nested_object @ 0x10534138
 * name: verified (GuiSpacerProxy: forward vslot[8] to child)
 * unit: hardware
 * @end */
void gui_spacer_proxy_vslot8_fwd(GuiSpacerProxy *self)
{
    const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
    cvt[8].fn((int)(uintptr_t)self->child + (int)cvt[8].adj);
}

/* @k10d dispatch_object_state_change_10534156 @ 0x10534156
 * name: verified (GuiSpacerProxy: draw if clean via child vslot[9], else bind child surface & clear dirty)
 * unit: hardware
 * @end */
uint32_t gui_spacer_proxy_draw(GuiSpacerProxy *self)
{
    if (self->base.dirty == 0U) {
        const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
        return cvt[9].fn((int)(uintptr_t)self->child + (int)cvt[9].adj);
    }
    if ((gui_component_is_visible(&self->base) != 0) && (self->child != (void *)0)) {
        const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
        uint32_t drw = cvt[18].fn((int)(uintptr_t)self->child + (int)cvt[18].adj);
        gui_drawable_bind_surface((GuiDrawable *)(uintptr_t)drw);
    }
    self->base.vtable[21].fn((int)(uintptr_t)self + (int)self->base.vtable[21].adj, 0);
    return 0U;
}

/* @k10d invoke_virtual_then_call_helper_105341d4 @ 0x105341d4
 * name: verified (GuiSpacerProxy: forward vslot[10] to child then gui_leaf_render)
 * unit: hardware
 * @end */
void gui_spacer_proxy_render(GuiSpacerProxy *self)
{
    const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
    cvt[10].fn((int)(uintptr_t)self->child + (int)cvt[10].adj);
    gui_leaf_render(&self->base);
}

/* @k10d invoke_virtual_method_on_nested_object_10534202 @ 0x10534202
 * name: verified (GuiSpacerProxy: set dirty on self and forward vslot[21] to child)
 * unit: hardware
 * @end */
void gui_spacer_proxy_set_dirty(GuiSpacerProxy *self, uint32_t dirty)
{
    const vtbl_entry *cvt;
    gui_component_set_dirty(&self->base, (uint8_t)dirty);
    cvt = ((GuiComponent *)self->child)->vtable;
    cvt[21].fn((int)(uintptr_t)self->child + (int)cvt[21].adj, dirty);
}

/* @k10d dispatch_virtual_if_flag_clear @ 0x10534238
 * name: verified (GuiSpacerProxy: match component ID, else forward vslot[25] to child)
 * unit: hardware
 * @end */
void gui_spacer_proxy_match_id_fwd(GuiSpacerProxy *self, uint32_t id)
{
    if (gui_component_match_id(&self->base, (int)id) == (GuiComponent *)0) {
        const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
        cvt[25].fn((int)(uintptr_t)self->child + (int)cvt[25].adj, id);
    }
}

/* @k10d invoke_virtual_slot_if_flag_set_1053426c @ 0x1053426c
 * name: verified (GuiSpacerProxy: if no own drawable and child non-NULL, invoke child vslot[18])
 * unit: hardware
 * @end */
void gui_spacer_proxy_bind_drawable_fwd(GuiSpacerProxy *self)
{
    if ((gui_component_get_drawable(&self->base) == (void *)0) && (self->child != (void *)0)) {
        const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
        cvt[18].fn((int)(uintptr_t)self->child + (int)cvt[18].adj);
    }
}

/* @k10d forward_virtual_call_via_member @ 0x105342a0
 * name: verified (GuiSpacerProxy: set visible on self and forward vslot[1] to child)
 * unit: hardware
 * @end */
void gui_spacer_proxy_set_visible(GuiSpacerProxy *self, uint32_t visible)
{
    const vtbl_entry *cvt;
    gui_leaf_set_visible(&self->base, (uint8_t)visible);
    cvt = ((GuiComponent *)self->child)->vtable;
    cvt[1].fn((int)(uintptr_t)self->child + (int)cvt[1].adj, visible);
}

/* @k10d invoke_virtual_method_if_flag_clear_105342ce @ 0x105342ce
 * name: verified (GuiSpacerProxy: if clean, forward vslot[22] to child)
 * unit: hardware
 * @end */
void gui_spacer_proxy_flush_if_clean(GuiSpacerProxy *self)
{
    if (gui_component_is_dirty(&self->base) == 0U) {
        const vtbl_entry *cvt = ((GuiComponent *)self->child)->vtable;
        cvt[22].fn((int)(uintptr_t)self->child + (int)cvt[22].adj);
    }
}

/* =========================================================================
 * KeyEventPairStore (0x10 B, SDRAM singleton 0x8005b13c)
 * ========================================================================= */

/* @k10d get_or_init_sram_block_105342fe @ 0x105342fe
 * name: verified (KeyEventPairStore singleton accessor at SDRAM 0x8005b13c)
 * unit: hardware
 * @end */
KeyEventPairStore *key_event_pair_store_get_instance(void)
{
    if (_DAT_8005b14c/*SDRAM*/ == 0U) {
        _DAT_8005b14c/*SDRAM*/ = 1U;
        key_event_pair_store_new((KeyEventPairStore *)0x8005b13c/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x800148e0/*SDRAM*/);
    }
    return (KeyEventPairStore *)0x8005b13c/*SDRAM*/;
}

/* @k10d write_field_by_id @ 0x10534330
 * name: verified (KeyEventPairStore: store word by key ID 0x2c/0x1a/0x29/0x0b)
 * unit: hardware
 * @end */
void key_event_pair_store_set(KeyEventPairStore *self, int key_id, uint32_t val)
{
    if (key_id == 0x2c) {
        self->field_2c = val;
    } else if (key_id == 0x1a) {
        self->field_1a = val;
    } else if (key_id == 0x29) {
        self->field_29 = val;
    } else if (key_id == 0x0b) {
        self->field_0b = val;
    }
}

/* @k10d FUN_10534358 @ 0x10534358
 * name: verified (KeyEventPairStore: read word by key ID 0x2c/0x1a/0x29/0x0b, else 0)
 * unit: hardware
 * @end */
uint32_t key_event_pair_store_get(KeyEventPairStore *self, int key_id)
{
    if (key_id == 0x2c) {
        return self->field_2c;
    }
    if (key_id == 0x1a) {
        return self->field_1a;
    }
    if (key_id == 0x29) {
        return self->field_29;
    }
    if (key_id == 0x0b) {
        return self->field_0b;
    }
    return 0U;
}

/* @k10d init_two_word_pair_struct @ 0x10534384
 * name: verified (KeyEventPairStore constructor: heap_alloc(0x10), init fields 0..2)
 * unit: hardware
 * @end */
void key_event_pair_store_new(KeyEventPairStore *self)
{
    if ((self != (KeyEventPairStore *)0) ||
        (self = (KeyEventPairStore *)heap_alloc((void *)sizeof(KeyEventPairStore)),
         self != (KeyEventPairStore *)0)) {
        self->field_2c = 0xffffU;
        self->field_1a = 0U;
        self->field_29 = 0xffffU;
    }
}

/* @k10d free_heap_if_flag_set_105343ac @ 0x105343ac
 * name: verified (KeyEventPairStore deleting destructor)
 * unit: hardware
 * @end */
void key_event_pair_store_delete(KeyEventPairStore *self, uint32_t flags)
{
    if ((self != (KeyEventPairStore *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* =========================================================================
 * Service Menu 24x48 Bitmap Font Blitter (0x105343c4..0x1053447c)
 * ========================================================================= */

/* @k10d get_or_init_sram_block_105343c4 @ 0x105343c4
 * name: verified (Service menu bitmap font blitter singleton at SDRAM 0x8005b150)
 * unit: hardware
 * @end */
uint32_t svc_font_blitter_get_instance(void)
{
    if (_DAT_8005b154/*SDRAM*/ == 0U) {
        _DAT_8005b154/*SDRAM*/ = 1U;
        alloc_sysparam_store_if_null(0x8005b150/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x800148f4/*SDRAM*/);
    }
    return 0x8005b150/*SDRAM*/;
}

/* @k10d actuator_drive @ 0x105343f6
 * name: verified (Service menu string renderer: iterates ASCII 0x20..0x86 and blits 24x48 glyphs)
 * unit: hardware
 * @end */
void svc_font_draw_string(uint32_t blitter, byte *text, short col, short row, int fb_addr,
                          uint16_t fb_width, uint16_t fb_height, uint16_t fg_color, uint16_t bg_color)
{
    byte ch;
    uint32_t ch_u;
    int glyph_off;
    uint32_t x_px;
    int *piVar5;
    int local_34[5];

    piVar5 = local_34;
    x_px = ((uint32_t)(uint16_t)col * 0x18U) & 0xffffU;
    ch = *text;
    while ((ch_u = (uint32_t)ch) != 0U) {
        if ((0x1fU < ch_u) && (ch_u < 0x87U)) {
            glyph_off = *(int *)(DAT_1061e5a8 + (ch_u - 0x20U) * 4U);
            *piVar5 = fb_addr;
            *(uint16_t *)((int)(uintptr_t)piVar5 + 6) = fb_width;
            *(uint16_t *)((int)(uintptr_t)piVar5 + 10) = fb_height;
            *(uint16_t *)((int)(uintptr_t)piVar5 + 0xe) = fg_color;
            *(uint16_t *)((int)(uintptr_t)piVar5 + 0x12) = bg_color;
            svc_font_draw_glyph_24x48(blitter, DAT_1061e744 + glyph_off, (int)x_px,
                                      ((uint32_t)(uint16_t)row * 0x30U) & 0xffffU,
                                      *piVar5,
                                      *(uint16_t *)((int)(uintptr_t)piVar5 + 6),
                                      *(uint16_t *)((int)(uintptr_t)piVar5 + 10),
                                      *(uint16_t *)((int)(uintptr_t)piVar5 + 0xe),
                                      *(uint16_t *)((int)(uintptr_t)piVar5 + 0x12));
            x_px = (x_px + 0x18U) & 0xffffU;
        }
        text = text + 1;
        ch = *text;
    }
}

/* @k10d expand_bayer_macro_to_rgb @ 0x1053447c
 * name: verified (Service menu 24x48 RLE monochrome glyph blitter to YCbCr + alpha planes)
 * unit: hardware
 * @end */
void svc_font_draw_glyph_24x48(uint32_t param_1, byte *param_2, int param_3, uint32_t param_4, int param_5,
                               uint16_t param_6, uint16_t param_7, uint16_t param_8, uint16_t param_9)
{
  byte bVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint8_t uVar4;
  uint8_t uVar5;
  uint8_t uVar6;
  int iVar7;
  uint8_t uVar9;
  int iVar8;
  byte bVar10;
  byte *pbVar11;
  uint8_t *puVar12;
  byte *pbVar13;
  int iVar14;
  uint uVar15;
  uint8_t *puVar16;
  ushort uVar18;
  uint uVar17;
  int iVar19;
  int iVar20;
  int iVar21;
  uint uVar22;
  /* stock frame offsets 0x294..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_294;
    uint8_t pad_0_[4];
    uint8_t* puStack_28c;
    uint8_t pad_1_[16];
    byte* pbStack_278;
    uint8_t* puStack_274;
    uint8_t* puStack_270;
    uint8_t pad_2_[28];
    byte abStack_250[576];
    uint8_t auStack_10[4];
    uint8_t auStack_c[4];
    uint8_t auStack_8[4];
  } frame_;
  uVar15 = (uint)param_6;
  iVar7 = (int)uVar15 >> 1;
  iVar20 = iVar7 * ((int)(uint)param_7 >> 1);
  iVar14 = uVar15 * param_7 + param_5;
  frame_.puStack_28c = (uint8_t *)(param_5 + param_3 + (param_4 & 0xffff) * uVar15);
  iVar8 = ((int)param_4 >> 1) * iVar7;
  iVar21 = iVar14 + iVar20;
  iVar19 = param_3 >> 1;
  frame_.puStack_270 = (uint8_t *)(iVar14 + iVar8 + iVar19);
  frame_.puStack_274 = (uint8_t *)(iVar21 + iVar8 + iVar19);
  frame_.pbStack_278 = (byte *)(iVar20 + iVar21 + param_4 * iVar7 + iVar19);
  iVar20 = (uint)param_8 * 3;
  uVar2 = (DAT_105984dc/*ROM*/)[iVar20];
  uVar3 = DAT_105984de[iVar20];
  uVar4 = DAT_105984dd[iVar20];
  if (param_9 == 0xff) {
    uVar5 = 0;
    uVar9 = 0x80;
    uVar6 = 0x80;
  }
  else {
    iVar20 = (uint)param_9 * 3;
    uVar5 = (DAT_105984dc/*ROM*/)[iVar20];
    uVar6 = DAT_105984de[iVar20];
    uVar9 = DAT_105984dd[iVar20];
  }
  for (iVar20 = 0; iVar20 < (int)sizeof(frame_.abStack_250); iVar20++) {
    frame_.abStack_250[iVar20] = 0;
  }
  pbVar11 = frame_.abStack_250;
  iVar20 = 0;
  do {
    uVar18 = 0;
    do {
      switch(*param_2) {
      case 3:
        *pbVar11 = 0;
        pbVar11[1] = 0;
        pbVar11[2] = 0;
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xc:
        iVar8 = 1;
        do {
          *pbVar11 = 0;
          pbVar11[1] = 0;
          pbVar11[2] = 0;
          iVar8 = iVar8 + -1;
          pbVar11 = pbVar11 + 3;
        } while (-1 < iVar8);
        uVar18 = uVar18 + 6;
        break;
      case 0xf:
        iVar8 = 2;
        do {
          *pbVar11 = 0;
          pbVar11[1] = 0;
          pbVar11[2] = 0;
          pbVar11[3] = 0;
          iVar8 = iVar8 + -1;
          pbVar11 = pbVar11 + 4;
        } while (-1 < iVar8);
        uVar18 = uVar18 + 0xc;
        break;
      case 0x33:
        if (pbVar11 >= frame_.abStack_250 + 3) {
          *pbVar11 = pbVar11[-3];
          pbVar11[1] = pbVar11[-2];
          pbVar11[2] = pbVar11[-1];
        }
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0x3c:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          *pbVar11 = pbVar11[-6];
          pbVar11[1] = pbVar11[-5];
        }
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0x3f:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          *pbVar11 = pbVar11[-6];
          pbVar11[1] = pbVar11[-5];
          pbVar11[2] = pbVar11[-4];
        }
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xc0:
        *pbVar11 = 0x55;
        pbVar11[1] = 0x55;
        pbVar11[2] = 0x55;
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xc3:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          pbVar13 = pbVar11 + -6;
          iVar8 = 1;
          do {
            *pbVar11 = *pbVar13;
            pbVar11[1] = pbVar13[1];
            pbVar11[2] = pbVar13[2];
            pbVar11 = pbVar11 + 3;
            iVar8 = iVar8 + -1;
            pbVar13 = pbVar13 + 3;
          } while (-1 < iVar8);
        } else {
          pbVar11 = pbVar11 + 6;
        }
        uVar18 = uVar18 + 6;
        break;
      case 0xcc:
        *pbVar11 = 0xaa;
        pbVar11[1] = 0xaa;
        pbVar11[2] = 0xaa;
        pbVar11 = pbVar11 + 3;
        uVar18 = uVar18 + 3;
        break;
      case 0xcf:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          pbVar13 = pbVar11 + -6;
          iVar8 = 1;
          do {
            *pbVar11 = *pbVar13;
            pbVar11[1] = pbVar13[1];
            pbVar11[2] = pbVar13[2];
            pbVar11 = pbVar11 + 3;
            iVar8 = iVar8 + -1;
            pbVar13 = pbVar13 + 3;
          } while (-1 < iVar8);
        } else {
          pbVar11 = pbVar11 + 6;
        }
        uVar18 = uVar18 + 6;
        break;
      case 0xf0:
        *pbVar11 = 0;
        pbVar11[1] = 0;
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0xf3:
        *pbVar11 = 0x55;
        pbVar11[1] = 0x55;
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0xfc:
        *pbVar11 = 0xaa;
        pbVar11[1] = 0xaa;
        pbVar11 = pbVar11 + 2;
        uVar18 = uVar18 + 2;
        break;
      case 0xff:
        if (pbVar11 >= frame_.abStack_250 + 6) {
          pbVar13 = pbVar11 + -6;
          iVar8 = 2;
          do {
            *pbVar11 = *pbVar13;
            pbVar11[1] = pbVar13[1];
            pbVar11[2] = pbVar13[2];
            pbVar11[3] = pbVar13[3];
            pbVar11 = pbVar11 + 4;
            iVar8 = iVar8 + -1;
            pbVar13 = pbVar13 + 4;
          } while (-1 < iVar8);
        } else {
          pbVar11 = pbVar11 + 12;
        }
        uVar18 = uVar18 + 0xc;
        break;
      default:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xd:
      case 0xe:
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
      case 0x14:
      case 0x15:
      case 0x16:
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1a:
      case 0x1b:
      case 0x1c:
      case 0x1d:
      case 0x1e:
      case 0x1f:
      case 0x20:
      case 0x21:
      case 0x22:
      case 0x23:
      case 0x24:
      case 0x25:
      case 0x26:
      case 0x27:
      case 0x28:
      case 0x29:
      case 0x2a:
      case 0x2b:
      case 0x2c:
      case 0x2d:
      case 0x2e:
      case 0x2f:
      case 0x30:
      case 0x31:
      case 0x32:
      case 0x34:
      case 0x35:
      case 0x36:
      case 0x37:
      case 0x38:
      case 0x39:
      case 0x3a:
      case 0x3b:
      case 0x3d:
      case 0x3e:
      case 0x40:
      case 0x41:
      case 0x42:
      case 0x43:
      case 0x44:
      case 0x45:
      case 0x46:
      case 0x47:
      case 0x48:
      case 0x49:
      case 0x4a:
      case 0x4b:
      case 0x4c:
      case 0x4d:
      case 0x4e:
      case 0x4f:
      case 0x50:
      case 0x51:
      case 0x52:
      case 0x53:
      case 0x54:
      case 0x55:
      case 0x56:
      case 0x57:
      case 0x58:
      case 0x59:
      case 0x5a:
      case 0x5b:
      case 0x5c:
      case 0x5d:
      case 0x5e:
      case 0x5f:
      case 0x60:
      case 0x61:
      case 0x62:
      case 99:
      case 100:
      case 0x65:
      case 0x66:
      case 0x67:
      case 0x68:
      case 0x69:
      case 0x6a:
      case 0x6b:
      case 0x6c:
      case 0x6d:
      case 0x6e:
      case 0x6f:
      case 0x70:
      case 0x71:
      case 0x72:
      case 0x73:
      case 0x74:
      case 0x75:
      case 0x76:
      case 0x77:
      case 0x78:
      case 0x79:
      case 0x7a:
      case 0x7b:
      case 0x7c:
      case 0x7d:
      case 0x7e:
      case 0x7f:
      case 0x80:
      case 0x81:
      case 0x82:
      case 0x83:
      case 0x84:
      case 0x85:
      case 0x86:
      case 0x87:
      case 0x88:
      case 0x89:
      case 0x8a:
      case 0x8b:
      case 0x8c:
      case 0x8d:
      case 0x8e:
      case 0x8f:
      case 0x90:
      case 0x91:
      case 0x92:
      case 0x93:
      case 0x94:
      case 0x95:
      case 0x96:
      case 0x97:
      case 0x98:
      case 0x99:
      case 0x9a:
      case 0x9b:
      case 0x9c:
      case 0x9d:
      case 0x9e:
      case 0x9f:
      case 0xa0:
      case 0xa1:
      case 0xa2:
      case 0xa3:
      case 0xa4:
      case 0xa5:
      case 0xa6:
      case 0xa7:
      case 0xa8:
      case 0xa9:
      case 0xaa:
      case 0xab:
      case 0xac:
      case 0xad:
      case 0xae:
      case 0xaf:
      case 0xb0:
      case 0xb1:
      case 0xb2:
      case 0xb3:
      case 0xb4:
      case 0xb5:
      case 0xb6:
      case 0xb7:
      case 0xb8:
      case 0xb9:
      case 0xba:
      case 0xbb:
      case 0xbc:
      case 0xbd:
      case 0xbe:
      case 0xbf:
      case 0xc1:
      case 0xc2:
      case 0xc4:
      case 0xc5:
      case 0xc6:
      case 199:
      case 200:
      case 0xc9:
      case 0xca:
      case 0xcb:
      case 0xcd:
      case 0xce:
      case 0xd0:
      case 0xd1:
      case 0xd2:
      case 0xd3:
      case 0xd4:
      case 0xd5:
      case 0xd6:
      case 0xd7:
      case 0xd8:
      case 0xd9:
      case 0xda:
      case 0xdb:
      case 0xdc:
      case 0xdd:
      case 0xde:
      case 0xdf:
      case 0xe0:
      case 0xe1:
      case 0xe2:
      case 0xe3:
      case 0xe4:
      case 0xe5:
      case 0xe6:
      case 0xe7:
      case 0xe8:
      case 0xe9:
      case 0xea:
      case 0xeb:
      case 0xec:
      case 0xed:
      case 0xee:
      case 0xef:
      case 0xf1:
      case 0xf2:
      case 0xf4:
      case 0xf5:
      case 0xf6:
      case 0xf7:
      case 0xf8:
      case 0xf9:
      case 0xfa:
      case 0xfb:
      case 0xfd:
      case 0xfe:
        *pbVar11 = *param_2;
        pbVar11 = pbVar11 + 1;
        uVar18 = uVar18 + 1;
      }
      param_2 = param_2 + 1;
    } while (uVar18 < 6);
    iVar20 = iVar20 + 1;
  } while (iVar20 < 0x30);
  iVar20 = 0;
  pbVar11 = frame_.abStack_250;
  frame_.auStack_10[0] = uVar5;
  frame_.auStack_10[1] = 0;
  frame_.auStack_10[2] = uVar2;
  frame_.auStack_10[3] = uVar2;
  do {
    iVar8 = 1;
    puVar12 = frame_.puStack_28c;
    do {
      uVar15 = (uint)*pbVar11;
      *puVar12 = frame_.auStack_10[(int)uVar15 >> 6];
      puVar12[1] = frame_.auStack_10[(int)uVar15 >> 4 & 3];
      puVar12[2] = frame_.auStack_10[(int)uVar15 >> 2 & 3];
      puVar12[3] = frame_.auStack_10[uVar15 & 3];
      uVar15 = (uint)pbVar11[1];
      puVar12[4] = frame_.auStack_10[(int)uVar15 >> 6];
      puVar12[5] = frame_.auStack_10[(int)uVar15 >> 4 & 3];
      puVar12[6] = frame_.auStack_10[(int)uVar15 >> 2 & 3];
      puVar12[7] = frame_.auStack_10[uVar15 & 3];
      uVar15 = (uint)pbVar11[2];
      pbVar11 = pbVar11 + 3;
      puVar12[8] = frame_.auStack_10[(int)uVar15 >> 6];
      puVar12[9] = frame_.auStack_10[(int)uVar15 >> 4 & 3];
      puVar12[10] = frame_.auStack_10[(int)uVar15 >> 2 & 3];
      puVar12[0xb] = frame_.auStack_10[uVar15 & 3];
      iVar8 = iVar8 + -1;
      puVar12 = puVar12 + 0xc;
    } while (-1 < iVar8);
    iVar20 = iVar20 + 1;
    frame_.puStack_28c = frame_.puStack_28c + param_6;
  } while (iVar20 < 0x30);
  frame_.auStack_c[0] = uVar6;
  frame_.auStack_c[1] = 0x80;
  pbVar11 = frame_.abStack_250;
  frame_.auStack_c[2] = uVar3;
  frame_.auStack_c[3] = uVar3;
  frame_.auStack_8[1] = 0x80;
  frame_.auStack_8[0] = uVar9;
  uVar15 = 0;
  frame_.auStack_8[2] = uVar4;
  frame_.auStack_8[3] = uVar4;
  do {
    if ((uVar15 & 1) == 0) {
      pbVar11 = pbVar11 + 6;
    }
    else {
      iVar20 = 1;
      puVar12 = frame_.puStack_270;
      puVar16 = frame_.puStack_274;
      do {
        bVar10 = *pbVar11;
        uVar22 = (int)(uint)bVar10 >> 4 & 3;
        *puVar12 = frame_.auStack_c[uVar22];
        uVar17 = bVar10 & 3;
        *puVar16 = frame_.auStack_8[uVar22];
        puVar12[1] = frame_.auStack_c[uVar17];
        puVar16[1] = frame_.auStack_8[uVar17];
        bVar10 = pbVar11[1];
        uVar17 = (int)(uint)bVar10 >> 4 & 3;
        puVar12[2] = frame_.auStack_c[uVar17];
        puVar16[2] = frame_.auStack_8[uVar17];
        uVar17 = bVar10 & 3;
        puVar12[3] = frame_.auStack_c[uVar17];
        puVar16[3] = frame_.auStack_8[uVar17];
        bVar10 = pbVar11[2];
        pbVar11 = pbVar11 + 3;
        uVar17 = (int)(uint)bVar10 >> 4 & 3;
        puVar12[4] = frame_.auStack_c[uVar17];
        puVar16[4] = frame_.auStack_8[uVar17];
        uVar17 = bVar10 & 3;
        puVar12[5] = frame_.auStack_c[uVar17];
        puVar16[5] = frame_.auStack_8[uVar17];
        puVar16 = puVar16 + 6;
        iVar20 = iVar20 + -1;
        puVar12 = puVar12 + 6;
      } while (-1 < iVar20);
      frame_.puStack_270 = frame_.puStack_270 + iVar7;
      frame_.puStack_274 = frame_.puStack_274 + iVar7;
    }
    uVar15 = uVar15 + 1;
  } while ((int)uVar15 < 0x30);
  pbVar11 = frame_.abStack_250;
  frame_.iStack_294 = 0;
code_r0x105349c0:
  iVar20 = 1;
  pbVar13 = frame_.pbStack_278;
  do {
    bVar1 = *pbVar11;
    uVar15 = (uint)bVar1;
    bVar10 = 0;
    if (((int)uVar15 >> 6 != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if ((((int)uVar15 >> 4 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534a10:
      if (bVar10 == 0xf) goto LAB_10534a14;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534a10;
LAB_10534a14:
      bVar10 = 0xc;
    }
    *pbVar13 = bVar10;
    bVar10 = 0;
    if ((((int)uVar15 >> 2 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534a54:
      if (bVar10 == 0xf) goto LAB_10534a58;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534a54;
LAB_10534a58:
      bVar10 = 0xc;
    }
    pbVar13[1] = bVar10;
    bVar1 = pbVar11[1];
    uVar15 = (uint)bVar1;
    bVar10 = 0;
    if (((int)uVar15 >> 6 != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if ((((int)uVar15 >> 4 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534aa4:
      if (bVar10 == 0xf) goto LAB_10534aa8;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534aa4;
LAB_10534aa8:
      bVar10 = 0xc;
    }
    pbVar13[2] = bVar10;
    bVar10 = 0;
    if ((((int)uVar15 >> 2 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534ae8:
      if (bVar10 == 0xf) goto LAB_10534aec;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534ae8;
LAB_10534aec:
      bVar10 = 0xc;
    }
    pbVar13[3] = bVar10;
    bVar1 = pbVar11[2];
    uVar15 = (uint)bVar1;
    pbVar11 = pbVar11 + 3;
    bVar10 = 0;
    if (((int)uVar15 >> 6 != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if ((((int)uVar15 >> 4 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534b38:
      if (bVar10 == 0xf) goto LAB_10534b3c;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534b38;
LAB_10534b3c:
      bVar10 = 0xc;
    }
    pbVar13[4] = bVar10;
    bVar10 = 0;
    if ((((int)uVar15 >> 2 & 3U) != 0) || (param_9 != 0xff)) {
      bVar10 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_9 != 0xff)) {
      bVar10 = bVar10 | 0xe;
    }
    if ((bVar10 == 0xe0) || (bVar10 == 0xf0)) {
      bVar10 = 0xc0;
LAB_10534b7c:
      if (bVar10 == 0xf) goto LAB_10534b80;
    }
    else {
      if (bVar10 != 0xe) goto LAB_10534b7c;
LAB_10534b80:
      bVar10 = 0xc;
    }
    pbVar13[5] = bVar10;
    iVar20 = iVar20 + -1;
    if (iVar20 < 0) break;
    pbVar13 = pbVar13 + 6;
  } while( true );
  frame_.pbStack_278 = frame_.pbStack_278 + iVar7;
  frame_.iStack_294 = frame_.iStack_294 + 1;
  if (0x2f < frame_.iStack_294) {
    return;
  }
  goto code_r0x105349c0;
}
