/*
 * AeStateBlock (cls_105d6d90, 0x70 bytes) + ImgColorLutLoader (cls_105d6da0, 0x1d4 bytes).
 * Consolidated from cpu/src/277_ae_settings_manager/ (8 functions).
 */
#include "img_color_lut_loader.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_state_ctrl_107.h"
#include "object_base.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "core_descriptor_ops.h"

/* @k10d cls_105d6d90_new @ 0x1051d6aa
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x105d6d90)
 * unit: settings
 * @end */
void ae_state_block_new(AeStateBlock *self)
{
    int i;

    if ((self != (AeStateBlock *)0) ||
        (self = (AeStateBlock *)heap_alloc((void *)sizeof(AeStateBlock)),
         self != (AeStateBlock *)0)) {
        self->vtable = (uint32_t)&DAT_105d6d90/*ROM*/;
        self->state_id = 0xffffU;
        self->sub_state = 0xffU;
        for (i = 0; i < 25; i++) {
            self->words[i] = 0U;
        }
        self->sentinel = 0xfffffffeU;
    }
}

/* @k10d deallocate_object_if_flagged_1051d6f6 @ 0x1051d6f6
 * name: verified (AeStateBlock deleting destructor, vtable 0x105d6d90 at +0x6c)
 * unit: settings
 * @end */
void ae_state_block_delete(AeStateBlock *self, uint32_t flags)
{
    if (self != (AeStateBlock *)0) {
        self->vtable = (uint32_t)&DAT_105d6d90/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d populate_object_with_two_values @ 0x1051d718
 * name: verified (ImgColorLutLoader vslot[2] init: binds NvSettingsMgr block0 and SDRAM 0x8001dedc target)
 * unit: settings
 * @end */
uint32_t img_color_lut_loader_init(ImgColorLutLoader *self)
{
    NvSettingsSubsystem *nv_sub = (NvSettingsSubsystem *)(uintptr_t)nv_settings_subsystem_get_instance();
    self->nv_block0 = (void *)(uintptr_t)nv_settings_mgr_get_block0((void *)nv_sub->mgr);
    self->calib_target = (void *)(uintptr_t)get_sram_address_0x8001dedc();
    return 1U;
}

/* @k10d call_helper_and_return_one_1051d74a @ 0x1051d74a
 * name: verified (ImgColorLutLoader vslot[3] start: uploads coeff matrices and RGB LUTs, returns 1)
 * unit: settings
 * @end */
uint32_t img_color_lut_loader_start(ImgColorLutLoader *self)
{
    img_color_lut_loader_upload(self);
    return 1U;
}

/* @k10d empty_stub_1051d754 @ 0x1051d754
 * name: verified (ImgColorLutLoader stop no-op bare ret)
 * unit: settings
 * @end */
uint32_t img_color_lut_loader_stop_noop(uint32_t self_raw)
{
    return self_raw;
}

/* @k10d cls_105d6da0_new @ 0x1051d756
 * name: verified (structural evidence: heap_alloc(0x1d4) when NULL; stores vtable 0x105d6da0; returns param_1)
 * unit: settings
 * @end */
ImgColorLutLoader *img_color_lut_loader_new(ImgColorLutLoader *self)
{
    int bank;
    int ch;
    int i;

    if ((self != (ImgColorLutLoader *)0) ||
        (self = (ImgColorLutLoader *)heap_alloc((void *)sizeof(ImgColorLutLoader)),
         self != (ImgColorLutLoader *)0)) {
        subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
        self->vtable = 0x105d6da0U/*ROM*/;
        self->nv_block0 = (void *)0;
        self->calib_target = (void *)0;
        for (bank = 0; bank < 3; bank++) {
            for (ch = 0; ch < 3; ch++) {
                for (i = 0; i < 4; i++) {
                    self->coeff_matrix[bank][ch][i] = 0U;
                }
            }
        }
        for (ch = 0; ch < 3; ch++) {
            for (i = 0; i < 0x80; i++) {
                self->rgb_lut[ch][i] = 0U;
            }
        }
    }
    return self;
}

/* @k10d cls_105d6da0_delete @ 0x1051d83a
 * name: verified (structural evidence: stores vtable 0x105d6da0 to *this; heap_free(this) under (param_2 & 1))
 * unit: settings
 * @end */
void img_color_lut_loader_delete(ImgColorLutLoader *self, uint32_t flags)
{
    if (self != (ImgColorLutLoader *)0) {
        self->vtable = 0x105d6da0U/*ROM*/;
        subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)(void *)self), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d write_structured_data_blocks @ 0x1051d870
 * name: verified (ImgColorLutLoader: uploads 3x3 4-entry coeff blocks and 3x128-byte RGB LUTs to calib_target)
 * unit: settings
 * @end */
void img_color_lut_loader_upload(ImgColorLutLoader *self)
{
    int bank;
    int ch;

    for (bank = 0; bank < 3; bank++) {
        for (ch = 0; ch < 3; ch++) {
            copy_structured_field_array(
                self->calib_target, ch, (char *)&self->coeff_matrix[bank][ch][0], 4, bank);
        }
    }
    for (ch = 0; ch < 3; ch++) {
        copy_rgb_triplets_from_struct(
            self->calib_target, (char *)&self->rgb_lut[ch][0], 0x80, ch);
    }
}
