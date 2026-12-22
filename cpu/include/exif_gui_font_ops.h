/* ---------------------------------------------------------------------------
 * exif_gui_font_ops.h — EXIF/TIFF IFD Tag Factories, GuiSpacerProxy,
 * KeyEventPairStore & Service Menu 24x48 Bitmap Font Blitter
 * (Target #182 Phase B, 67 functions in cpu/src/hardware/sr_actuator_ctrl.c)
 *
 * Classes (fixing 4 oversized structs.h placeholders):
 *   - ExifDngPrivateFactory   (cls_1061e380, 0x08 B [was 0x10], SDRAM 0x8005b108)
 *   - ExifInteropMakerFactory (cls_1061e3d0, 0x08 B [was 0x10], SDRAM 0x8005b114)
 *   - ExifStdTagFactory       (cls_1061e420, 0x04 B [was 0x10], SDRAM 0x8005b120)
 *   - ExifRootIfdFactory      (cls_1061e470, 0x10 B,            SDRAM 0x8005b128)
 *   - GuiSpacerProxy          (cls_1061e4c0, 0x14 B [was 0xb4], GuiLeaf + child ptr)
 *   - KeyEventPairStore       (0x10 B,                          SDRAM 0x8005b13c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_EXIF_GUI_FONT_OPS_H
#define K10D_EXIF_GUI_FONT_OPS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "exif_tag_factory_base.h"
#include "gui_leaf.h"

/* ExifDngPrivateFactory (cls_1061e380, 0x08 bytes; ctor @ 0x105339fc) */
typedef struct ExifDngPrivateFactory {
    ExifTagFactoryBase base;        /* +0x00: vtable 0x1061e380 */
    void              *sub_factory; /* +0x04: delegate factory (0x10516ff2) */
} ExifDngPrivateFactory;
_Static_assert(sizeof(ExifDngPrivateFactory) == 0x08, "ExifDngPrivateFactory size");
_Static_assert(offsetof(ExifDngPrivateFactory, base)        == 0x00, "ExifDngPrivateFactory.base");
_Static_assert(offsetof(ExifDngPrivateFactory, sub_factory) == 0x04, "ExifDngPrivateFactory.sub_factory");

/* ExifInteropMakerFactory (cls_1061e3d0, 0x08 bytes; ctor @ 0x10533c38) */
typedef struct ExifInteropMakerFactory {
    ExifTagFactoryBase base;        /* +0x00: vtable 0x1061e3d0 */
    void              *interop_ifd; /* +0x04: Interop IFD (tag 0xa005) */
} ExifInteropMakerFactory;
_Static_assert(sizeof(ExifInteropMakerFactory) == 0x08, "ExifInteropMakerFactory size");
_Static_assert(offsetof(ExifInteropMakerFactory, base)        == 0x00, "ExifInteropMakerFactory.base");
_Static_assert(offsetof(ExifInteropMakerFactory, interop_ifd) == 0x04, "ExifInteropMakerFactory.interop_ifd");

/* ExifStdTagFactory (cls_1061e420, 0x04 bytes; ctor @ 0x10533dc2) */
typedef struct ExifStdTagFactory {
    ExifTagFactoryBase base; /* +0x00: vtable 0x1061e420 */
} ExifStdTagFactory;
_Static_assert(sizeof(ExifStdTagFactory) == 0x04, "ExifStdTagFactory size");
_Static_assert(offsetof(ExifStdTagFactory, base) == 0x00, "ExifStdTagFactory.base");

/* ExifRootIfdFactory (cls_1061e470, 0x10 bytes; ctor @ 0x10534028) */
typedef struct ExifRootIfdFactory {
    ExifTagFactoryBase base;     /* +0x00: vtable 0x1061e470 */
    void              *sub_ifd;  /* +0x04: SubIFDs (tag 0x014a) */
    void              *exif_ifd; /* +0x08: ExifIFD (tag 0x8769) */
    void              *gps_ifd;  /* +0x0c: GPSInfoIFD (tag 0x8825) */
} ExifRootIfdFactory;
_Static_assert(sizeof(ExifRootIfdFactory) == 0x10, "ExifRootIfdFactory size");
_Static_assert(offsetof(ExifRootIfdFactory, base)     == 0x00, "ExifRootIfdFactory.base");
_Static_assert(offsetof(ExifRootIfdFactory, sub_ifd)  == 0x04, "ExifRootIfdFactory.sub_ifd");
_Static_assert(offsetof(ExifRootIfdFactory, exif_ifd) == 0x08, "ExifRootIfdFactory.exif_ifd");
_Static_assert(offsetof(ExifRootIfdFactory, gps_ifd)  == 0x0c, "ExifRootIfdFactory.gps_ifd");

/* GuiSpacerProxy (cls_1061e4c0, 0x14 bytes; ctor @ 0x105340a6) */
typedef struct GuiSpacerProxy {
    GuiLeaf base;  /* +0x00..+0x0f: GuiComponent / GuiLeaf (vtable 0x1061e4c0 at +0x0c) */
    void   *child; /* +0x10: wrapped child GuiComponent */
} GuiSpacerProxy;
_Static_assert(sizeof(GuiSpacerProxy) == 0x14, "GuiSpacerProxy size");
_Static_assert(offsetof(GuiSpacerProxy, base)  == 0x00, "GuiSpacerProxy.base");
_Static_assert(offsetof(GuiSpacerProxy, child) == 0x10, "GuiSpacerProxy.child");

/* KeyEventPairStore (0x10 bytes; ctor @ 0x10534384, SDRAM singleton 0x8005b13c) */
typedef struct KeyEventPairStore {
    uint32_t field_2c; /* +0x00: key 0x2c (init 0xffff) */
    uint32_t field_1a; /* +0x04: key 0x1a (init 0) */
    uint32_t field_29; /* +0x08: key 0x29 (init 0xffff) */
    uint32_t field_0b; /* +0x0c: key 0x0b */
} KeyEventPairStore;
_Static_assert(sizeof(KeyEventPairStore) == 0x10, "KeyEventPairStore size");
_Static_assert(offsetof(KeyEventPairStore, field_2c) == 0x00, "KeyEventPairStore.field_2c");
_Static_assert(offsetof(KeyEventPairStore, field_1a) == 0x04, "KeyEventPairStore.field_1a");
_Static_assert(offsetof(KeyEventPairStore, field_29) == 0x08, "KeyEventPairStore.field_29");
_Static_assert(offsetof(KeyEventPairStore, field_0b) == 0x0c, "KeyEventPairStore.field_0b");

/* ExifDngPrivateFactory (0x10533898..0x10533a36) */
ExifDngPrivateFactory *exif_dng_factory_get_instance(void);
uint32_t exif_dng_factory_init(ExifDngPrivateFactory *self);
void     exif_dng_factory_create_tag(ExifDngPrivateFactory *self, uint32_t tag_id, uint32_t tag_type, int count, uint32_t val);
uint32_t exif_dng_factory_vslot4_zero(void);
void     exif_dng_factory_vslot5_fwd(ExifDngPrivateFactory *self);
bool     exif_dng_factory_is_dng_private(uint32_t self_raw, int tag_id);
void     exif_dng_factory_vslot7_fwd(ExifDngPrivateFactory *self);
void     exif_dng_factory_vslot9_fwd(ExifDngPrivateFactory *self, int tag_id);
uint32_t exif_dng_factory_vslot8_zero(void);
uint32_t exif_dng_factory_is_direct_tag(uint32_t self_raw, uint32_t tag_id);
ExifTagFactoryBase *exif_dng_factory_new(ExifDngPrivateFactory *self);
void     exif_dng_factory_delete(ExifDngPrivateFactory *self, uint32_t flags);

/* ExifInteropMakerFactory (0x10533a6c..0x10533c72) */
ExifInteropMakerFactory *exif_interop_factory_get_instance(void);
uint32_t exif_interop_factory_init(void);
uint32_t exif_interop_factory_create_tag(ExifInteropMakerFactory *self, int tag_id, uint32_t tag_type, int count, uint32_t val);
uint32_t exif_interop_factory_vslot4_zero(void);
bool     exif_interop_factory_is_interop_ifd(uint32_t self_raw, int tag_id);
bool     exif_interop_factory_is_makernote(uint32_t self_raw, int tag_id);
uint32_t exif_interop_factory_get_subifd_idx(uint32_t self_raw, int tag_id);
bool     exif_interop_factory_set_subifd(ExifInteropMakerFactory *self, int tag_id, void *ifd);
uint32_t exif_interop_factory_get_subifd(ExifInteropMakerFactory *self, int tag_id);
uint32_t exif_interop_factory_is_valid_tag(void *self, int tag_id);
ExifTagFactoryBase *exif_interop_factory_new(ExifInteropMakerFactory *self);
void     exif_interop_factory_delete(ExifInteropMakerFactory *self, uint32_t flags);

/* ExifStdTagFactory (0x10533ca8..0x10533df6) */
ExifStdTagFactory *exif_std_factory_get_instance(void);
uint32_t exif_std_factory_init(void);
void     exif_std_factory_create_tag(uint32_t self_raw, uint16_t tag_id, uint16_t tag_type, uint32_t count, uint32_t val);
uint32_t exif_std_factory_vslot4_zero(void);
uint32_t exif_std_factory_vslot5_zero(void);
uint32_t exif_std_factory_vslot6_zero(void);
uint32_t exif_std_factory_vslot7_neg1(void);
uint32_t exif_std_factory_vslot8_zero(void);
uint32_t exif_std_factory_vslot9_zero(void);
uint32_t exif_std_factory_is_valid_tag(uint32_t self_raw, int tag_id);
ExifTagFactoryBase *exif_std_factory_new(ExifStdTagFactory *self);
void     exif_std_factory_delete(ExifStdTagFactory *self, uint32_t flags);

/* ExifRootIfdFactory (0x10533e2c..0x1053406a) */
ExifRootIfdFactory *exif_root_factory_get_instance(void);
uint32_t exif_root_factory_init(void);
uint32_t exif_root_factory_create_tag(ExifRootIfdFactory *self, int tag_id, uint32_t tag_type, int count, uint32_t val);
uint32_t exif_root_factory_vslot4_zero(void);
uint32_t exif_root_factory_is_subifd_tag(uint32_t self_raw, int tag_id);
uint32_t exif_root_factory_vslot6_zero(void);
uint32_t exif_root_factory_get_subifd_idx(uint32_t self_raw, int tag_id);
uint32_t exif_root_factory_set_subifd(ExifRootIfdFactory *self, int tag_id, void *ifd);
uint32_t exif_root_factory_get_subifd(ExifRootIfdFactory *self, int tag_id);
uint32_t exif_root_factory_is_valid_tag(void *self, int tag_id);
ExifTagFactoryBase *exif_root_factory_new(ExifRootIfdFactory *self);
void     exif_root_factory_delete(ExifRootIfdFactory *self, uint32_t flags);

/* GuiSpacerProxy (0x105340a0..0x105342ce) */
void            gui_spacer_proxy_set_child(GuiSpacerProxy *self, void *child);
GuiSpacerProxy *gui_spacer_proxy_new(GuiSpacerProxy *self);
void            gui_spacer_proxy_delete(GuiSpacerProxy *self, uint32_t flags);
void            gui_spacer_proxy_vslot8_fwd(GuiSpacerProxy *self);
uint32_t        gui_spacer_proxy_draw(GuiSpacerProxy *self);
void            gui_spacer_proxy_render(GuiSpacerProxy *self);
void            gui_spacer_proxy_set_dirty(GuiSpacerProxy *self, uint32_t dirty);
void            gui_spacer_proxy_match_id_fwd(GuiSpacerProxy *self, uint32_t id);
void            gui_spacer_proxy_bind_drawable_fwd(GuiSpacerProxy *self);
void            gui_spacer_proxy_set_visible(GuiSpacerProxy *self, uint32_t visible);
void            gui_spacer_proxy_flush_if_clean(GuiSpacerProxy *self);

/* KeyEventPairStore (0x105342fe..0x105343ac) */
KeyEventPairStore *key_event_pair_store_get_instance(void);
void     key_event_pair_store_set(KeyEventPairStore *self, int key_id, uint32_t val);
uint32_t key_event_pair_store_get(KeyEventPairStore *self, int key_id);
void     key_event_pair_store_new(KeyEventPairStore *self);
void     key_event_pair_store_delete(KeyEventPairStore *self, uint32_t flags);

/* Service Menu 24x48 Bitmap Font Blitter (0x105343c4..0x1053447c) */
uint32_t svc_font_blitter_get_instance(void);
void     svc_font_draw_string(uint32_t blitter, byte *text, short col, short row, int fb_addr,
                              uint16_t fb_width, uint16_t fb_height, uint16_t fg_color, uint16_t bg_color);
void     svc_font_draw_glyph_24x48(uint32_t blitter, byte *glyph_rle, int x_px, uint32_t y_px, int fb_addr,
                                   uint16_t fb_width, uint16_t fb_height, uint16_t fg_color, uint16_t bg_color);

#endif /* K10D_EXIF_GUI_FONT_OPS_H */
