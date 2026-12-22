/* Target #134 Phase B: SdHostDriverBase + SdCardServiceBase + JEDEC MMC
 * CID / CSD / EXT_CSD register parsers (31 functions, -31 protos).
 * 0x104467a6..0x1044742e — completes 100% typing of cpu/src/storage/.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sd_card_csd_base.h"

/* @k10d sd_host_driver_base_new @ 0x104467a6
 * name: verified (SdHostDriverBase ctor: heap_alloc(0x1c) when NULL; vtables 0x105a1798 / 0x105a1810)
 * unit: storage
 * @end */
SdHostDriverBase *sd_host_driver_base_new(SdHostDriverBase *self, uint32_t bus_id)
{
    if ((self != (SdHostDriverBase *)0) ||
        (self = (SdHostDriverBase *)heap_alloc((void *)sizeof(SdHostDriverBase)),
         self != (SdHostDriverBase *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a1798U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a1810U/*ROM*/;
        self->bus_id           = bus_id;
        self->capacity_blocks  = 0U;
        self->field_0x18       = 0U;
        self->field_0x1a       = 0U;
    }
    return self;
}

/* @k10d sd_host_driver_base_delete @ 0x104467fe
 * name: verified (SdHostDriverBase deleting dtor: resets vtables, destroys base, heap_free under flags&1)
 * unit: storage
 * @end */
void sd_host_driver_base_delete(SdHostDriverBase *self, uint32_t flags)
{
    if (self != (SdHostDriverBase *)0) {
        self->base.base.vtable = 0x105a1798U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a1810U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d sd_card_service_base_new @ 0x10446840
 * name: verified (SdCardServiceBase ctor: heap_alloc(0x8) when NULL; vtable 0x105a1838)
 * unit: storage
 * @end */
SdCardServiceBase *sd_card_service_base_new(SdCardServiceBase *self)
{
    if ((self != (SdCardServiceBase *)0) ||
        (self = (SdCardServiceBase *)heap_alloc((void *)sizeof(SdCardServiceBase)),
         self != (SdCardServiceBase *)0)) {
        service_base_new(&self->base);
        self->base.vtable = 0x105a1838U/*ROM*/;
    }
    return self;
}

/* @k10d sd_card_service_base_delete @ 0x10446876
 * name: verified (SdCardServiceBase deleting dtor: resets vtable 0x105a1838, destroys base, heap_free under flags&1)
 * unit: storage
 * @end */
void sd_card_service_base_delete(SdCardServiceBase *self, uint32_t flags)
{
    if (self != (SdCardServiceBase *)0) {
        self->base.vtable = 0x105a1838U/*ROM*/;
        service_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d sd_card_regs_helper_get_instance @ 0x10446e84
 * name: verified (SdCardRegsHelper singleton accessor @ 0x8002efd0, guard iRam8002efd4)
 * unit: storage
 * @end */
void *sd_card_regs_helper_get_instance(void)
{
    if (iRam8002efd4 == 0) {
        iRam8002efd4 = 1;
        sd_card_regs_helper_new((void *)0x8002efd0/*SDRAM*/);
        prepend_to_singly_linked_list((void *)0x8000fde4/*SDRAM*/);
    }
    return (void *)0x8002efd0/*SDRAM*/;
}

/* @k10d sd_card_regs_helper_new @ 0x10446eb6
 * name: verified (SdCardRegsHelper ctor: heap_alloc(1) when NULL)
 * unit: storage
 * @end */
void sd_card_regs_helper_new(void *self)
{
    if (self == (void *)0) {
        heap_alloc((void *)1);
    }
}

/* @k10d sd_card_regs_helper_delete @ 0x10446eca
 * name: verified (SdCardRegsHelper deleting dtor: heap_free under flags&1)
 * unit: storage
 * @end */
void sd_card_regs_helper_delete(void *self, uint32_t flags)
{
    if ((self != (void *)0) && ((flags & 1U) != 0U)) {
        heap_free(self);
    }
}

/* @k10d mmc_cid_new @ 0x10446ee2
 * name: verified (MmcCidReg ctor: heap_alloc(0x10) when NULL, zero 16 bytes)
 * unit: storage
 * @end */
MmcCidReg *mmc_cid_new(MmcCidReg *self)
{
    if ((self != (MmcCidReg *)0) ||
        (self = (MmcCidReg *)heap_alloc((void *)sizeof(MmcCidReg)),
         self != (MmcCidReg *)0)) {
        initialize_lens_update_object(self->bytes, 0x10);
        self->bytes[0]  = 0U;
        self->bytes[1]  = 0U;
        self->bytes[2]  = 0U;
        self->bytes[3]  = 0U;
        self->bytes[4]  = 0U;
        self->bytes[5]  = 0U;
        self->bytes[6]  = 0U;
        self->bytes[7]  = 0U;
        self->bytes[8]  = 0U;
        self->bytes[9]  = 0U;
        self->bytes[10] = 0U;
        self->bytes[11] = 0U;
        self->bytes[12] = 0U;
        self->bytes[13] = 0U;
        self->bytes[14] = 0U;
        self->bytes[15] = 0U;
    }
    return self;
}

/* @k10d mmc_cid_delete @ 0x10446f50
 * name: verified (MmcCidReg deleting dtor: heap_free under flags&1)
 * unit: storage
 * @end */
void mmc_cid_delete(MmcCidReg *self, uint32_t flags)
{
    if ((self != (MmcCidReg *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d mmc_cid_raw_ptr @ 0x10446fb6
 * name: verified (MmcCidReg raw buffer accessor: bare ret returning this)
 * unit: storage
 * @end */
uint32_t mmc_cid_raw_ptr(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d mmc_cid_get_mdt_byte @ 0x10446fce
 * name: verified (MmcCidReg MDT byte at offset 14)
 * unit: storage
 * @end */
uint8_t mmc_cid_get_mdt_byte(const MmcCidReg *self)
{
    return self->bytes[0xe];
}

/* @k10d mmc_cid_get_mfg_year @ 0x10446fd4
 * name: verified (MmcCidReg manufacturing year: (MDT & 0xf) + 1997)
 * unit: storage
 * @end */
int32_t mmc_cid_get_mfg_year(const MmcCidReg *self)
{
    uint32_t mdt = mmc_cid_get_mdt_byte(self);
    return (int32_t)((mdt & 0xfU) + 0x7cdU);
}

/* @k10d mmc_cid_get_mfg_month @ 0x10446fe8
 * name: verified (MmcCidReg manufacturing month: (MDT >> 4) & 0xf)
 * unit: storage
 * @end */
uint32_t mmc_cid_get_mfg_month(const MmcCidReg *self)
{
    int32_t mdt = mmc_cid_get_mdt_byte(self);
    return (uint32_t)(mdt >> 4) & 0xfU;
}

/* @k10d mmc_csd_new @ 0x10446ff8
 * name: verified (MmcCsdReg ctor: heap_alloc(0x10) when NULL, zero 16 bytes)
 * unit: storage
 * @end */
MmcCsdReg *mmc_csd_new(MmcCsdReg *self)
{
    if ((self != (MmcCsdReg *)0) ||
        (self = (MmcCsdReg *)heap_alloc((void *)sizeof(MmcCsdReg)),
         self != (MmcCsdReg *)0)) {
        initialize_lens_update_object(self->bytes, 0x10);
        self->bytes[0]  = 0U;
        self->bytes[1]  = 0U;
        self->bytes[2]  = 0U;
        self->bytes[3]  = 0U;
        self->bytes[4]  = 0U;
        self->bytes[5]  = 0U;
        self->bytes[6]  = 0U;
        self->bytes[7]  = 0U;
        self->bytes[8]  = 0U;
        self->bytes[9]  = 0U;
        self->bytes[10] = 0U;
        self->bytes[11] = 0U;
        self->bytes[12] = 0U;
        self->bytes[13] = 0U;
        self->bytes[14] = 0U;
        self->bytes[15] = 0U;
    }
    return self;
}

/* @k10d mmc_csd_delete @ 0x10447066
 * name: verified (MmcCsdReg deleting dtor: heap_free under flags&1)
 * unit: storage
 * @end */
void mmc_csd_delete(MmcCsdReg *self, uint32_t flags)
{
    if ((self != (MmcCsdReg *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d mmc_csd_raw_ptr @ 0x104470cc
 * name: verified (MmcCsdReg raw buffer accessor: bare ret returning this)
 * unit: storage
 * @end */
uint32_t mmc_csd_raw_ptr(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d mmc_csd_get_spec_vers @ 0x104470d8
 * name: verified (MMC CSD SPEC_VERS field: (bytes[0] >> 2) & 0xf)
 * unit: storage
 * @end */
uint32_t mmc_csd_get_spec_vers(const MmcCsdReg *self)
{
    return (uint32_t)((int)(uint32_t)self->bytes[0] >> 2) & 0xfU;
}

/* @k10d mmc_csd_get_tran_speed @ 0x104470ee
 * name: verified (MMC CSD TRAN_SPEED byte at offset 3)
 * unit: storage
 * @end */
uint8_t mmc_csd_get_tran_speed(const MmcCsdReg *self)
{
    return self->bytes[3];
}

/* @k10d mmc_csd_get_read_bl_len @ 0x1044710e
 * name: verified (MMC CSD READ_BL_LEN field: bytes[5] & 0xf)
 * unit: storage
 * @end */
uint8_t mmc_csd_get_read_bl_len(const MmcCsdReg *self)
{
    return self->bytes[5] & 0xfU;
}

/* @k10d mmc_csd_get_c_size @ 0x10447148
 * name: verified (MMC CSD 12-bit C_SIZE field: (b[6]&3)<<10 | b[7]<<2 | b[8]>>6)
 * unit: storage
 * @end */
uint32_t mmc_csd_get_c_size(const MmcCsdReg *self)
{
    return (((uint32_t)self->bytes[6] & 3U) << 10) |
           ((uint32_t)self->bytes[7] << 2) |
           (uint32_t)((int)(uint32_t)self->bytes[8] >> 6);
}

/* @k10d mmc_csd_get_c_size_mult @ 0x10447196
 * name: verified (MMC CSD 3-bit C_SIZE_MULT field: (b[9]&3)<<1 | b[10]>>7)
 * unit: storage
 * @end */
uint32_t mmc_csd_get_c_size_mult(const MmcCsdReg *self)
{
    return (((uint32_t)self->bytes[9] & 3U) << 1) |
           (uint32_t)((int)(uint32_t)self->bytes[10] >> 7);
}

/* @k10d mmc_csd_is_write_protected @ 0x10447236
 * name: verified (MMC CSD PERM_WRITE_PROTECT bit: (bytes[14] >> 5) & 1)
 * unit: storage
 * @end */
uint32_t mmc_csd_is_write_protected(const MmcCsdReg *self)
{
    return (uint32_t)((int)(uint32_t)self->bytes[0xe] >> 5) & 1U;
}

/* @k10d mmc_csd_get_capacity_sectors @ 0x10447266
 * name: verified (MMC CSD v1 capacity in 512B sectors: (C_SIZE+1) * 2^(MULT+2) * (2^BL_LEN >> 9))
 * unit: storage
 * @end */
int32_t mmc_csd_get_capacity_sectors(const MmcCsdReg *self)
{
    char bl_len = (char)mmc_csd_get_read_bl_len(self);
    char mult   = (char)mmc_csd_get_c_size_mult(self);
    int32_t c_size = (int32_t)mmc_csd_get_c_size(self);
    return (c_size + 1) * (2 << (mult + 1U & 0x1fU)) * (int32_t)((uint32_t)(2 << (bl_len - 1U & 0x1fU)) >> 9);
}

/* @k10d mmc_csd_get_max_clock_khz @ 0x10447296
 * name: verified (MMC CSD TRAN_SPEED decode using ROM rate/multiplier tables @ 0x105a18e4/0x105a1904)
 * unit: storage
 * @end */
int32_t mmc_csd_get_max_clock_khz(const MmcCsdReg *self)
{
    uint32_t unit_code = mmc_csd_get_tran_speed(self);
    int32_t  mult_code = mmc_csd_get_tran_speed(self);
    return *(const int32_t *)((uintptr_t)((mult_code >> 3 & 0xfU) * 4U) + 0x105a1904U/*ROM*/) *
           (int32_t)(*(const uint32_t *)((uintptr_t)((unit_code & 7U) * 4U) + 0x105a18e4U/*ROM*/) / 10U);
}

/* @k10d mmc_ext_csd_new @ 0x10447314
 * name: verified (MmcExtCsdReg ctor: heap_alloc(0x200) when NULL, zero 512 bytes)
 * unit: storage
 * @end */
MmcExtCsdReg *mmc_ext_csd_new(MmcExtCsdReg *self)
{
    if ((self != (MmcExtCsdReg *)0) ||
        (self = (MmcExtCsdReg *)heap_alloc((void *)sizeof(MmcExtCsdReg)),
         self != (MmcExtCsdReg *)0)) {
        initialize_lens_update_object(self->bytes, 0x200);
        fill_byte_array(self->bytes, 0, 0x200);
    }
    return self;
}

/* @k10d mmc_ext_csd_delete @ 0x10447356
 * name: verified (MmcExtCsdReg deleting dtor: heap_free under flags&1)
 * unit: storage
 * @end */
void mmc_ext_csd_delete(MmcExtCsdReg *self, uint32_t flags)
{
    if ((self != (MmcExtCsdReg *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d mmc_ext_csd_raw_ptr @ 0x1044736e
 * name: verified (MmcExtCsdReg raw buffer accessor: bare ret returning this)
 * unit: storage
 * @end */
uint32_t mmc_ext_csd_raw_ptr(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d mmc_ext_csd_get_sec_count @ 0x10447378
 * name: verified (MMC EXT_CSD SEC_COUNT little-endian u32 at bytes 212..215 / 0xd4..0xd7)
 * unit: storage
 * @end */
uint32_t mmc_ext_csd_get_sec_count(const MmcExtCsdReg *self)
{
    return ((uint32_t)self->bytes[0xd7] << 24) |
           ((uint32_t)self->bytes[0xd6] << 16) |
           ((uint32_t)self->bytes[0xd5] << 8)  |
           (uint32_t)self->bytes[0xd4];
}

/* @k10d mmc_ext_csd_supports_52mhz @ 0x104473da
 * name: verified (MMC EXT_CSD CARD_TYPE bit 1 @ byte 196 / 0xc4: 52 MHz HS MMC)
 * unit: storage
 * @end */
bool mmc_ext_csd_supports_52mhz(const MmcExtCsdReg *self)
{
    return (self->bytes[0xc4] & 2U) == 2U;
}

/* @k10d mmc_ext_csd_supports_26mhz @ 0x104473ec
 * name: verified (MMC EXT_CSD CARD_TYPE bit 0 @ byte 196 / 0xc4: 26 MHz HS MMC)
 * unit: storage
 * @end */
bool mmc_ext_csd_supports_26mhz(const MmcExtCsdReg *self)
{
    return (self->bytes[0xc4] & 1U) == 1U;
}

/* @k10d sd_clamp_u32_max @ 0x1044742e
 * name: verified (unsigned min/clamp: returns max_val if max_val <= val else val)
 * unit: storage
 * @end */
uint32_t sd_clamp_u32_max(uint32_t val, uint32_t max_val)
{
    if (max_val <= val) {
        val = max_val;
    }
    return val;
}
