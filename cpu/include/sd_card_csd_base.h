/* ---------------------------------------------------------------------------
 * sd_card_csd_base.h — SD/MMC host base + JEDEC MMC CID/CSD/EXT_CSD parsers
 *
 * Target #134 Phase B (-31 protos; completes 100% typing of cpu/src/storage/):
 *  - SdHostDriverBase   (cls_105a1798, 0x1c bytes): IrqSourceDriverBase + bus/capacity fields
 *  - SdCardServiceBase  (cls_105a1838, 0x08 bytes): ServiceBase subclass
 *  - SdCardRegsHelper   (0x01 byte singleton @ 0x8002efd0, guard iRam8002efd4)
 *  - MmcCidReg          (0x10 bytes): 16-byte raw MMC CID register
 *  - MmcCsdReg          (0x10 bytes): 16-byte raw MMC CSD register
 *  - MmcExtCsdReg       (0x200 bytes): 512-byte raw MMC EXT_CSD register
 * --------------------------------------------------------------------------- */
#ifndef K10D_SD_CARD_CSD_BASE_H
#define K10D_SD_CARD_CSD_BASE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct SdHostDriverBase {
    IrqSourceDriverBase base;            /* +0x00..+0x0f: vtables 0x105a1798 / 0x105a1810 */
    uint32_t            bus_id;          /* +0x10: bus/controller ID */
    uint32_t            capacity_blocks; /* +0x14: block capacity */
    uint16_t            field_0x18;      /* +0x18: initialized to 0 */
    uint16_t            field_0x1a;      /* +0x1a: initialized to 0 */
} SdHostDriverBase;

_Static_assert(sizeof(SdHostDriverBase) == 0x1c, "SdHostDriverBase size");
_Static_assert(offsetof(SdHostDriverBase, base)            == 0x00, "SdHostDriverBase.base");
_Static_assert(offsetof(SdHostDriverBase, bus_id)          == 0x10, "SdHostDriverBase.bus_id");
_Static_assert(offsetof(SdHostDriverBase, capacity_blocks) == 0x14, "SdHostDriverBase.capacity_blocks");
_Static_assert(offsetof(SdHostDriverBase, field_0x18)      == 0x18, "SdHostDriverBase.field_0x18");
_Static_assert(offsetof(SdHostDriverBase, field_0x1a)      == 0x1a, "SdHostDriverBase.field_0x1a");

typedef struct SdCardServiceBase {
    ServiceBase base; /* +0x00..+0x07: vtable @ +0x04 = 0x105a1838 */
} SdCardServiceBase;

_Static_assert(sizeof(SdCardServiceBase) == 0x08, "SdCardServiceBase size");
_Static_assert(offsetof(SdCardServiceBase, base) == 0x00, "SdCardServiceBase.base");

typedef struct MmcCidReg {
    uint8_t bytes[0x10];
} MmcCidReg;
_Static_assert(sizeof(MmcCidReg) == 0x10, "MmcCidReg size");

typedef struct MmcCsdReg {
    uint8_t bytes[0x10];
} MmcCsdReg;
_Static_assert(sizeof(MmcCsdReg) == 0x10, "MmcCsdReg size");

typedef struct MmcExtCsdReg {
    uint8_t bytes[0x200];
} MmcExtCsdReg;
_Static_assert(sizeof(MmcExtCsdReg) == 0x200, "MmcExtCsdReg size");

/* SdHostDriverBase (cls_105a1798) */
SdHostDriverBase  *sd_host_driver_base_new(SdHostDriverBase *self, uint32_t bus_id);
void               sd_host_driver_base_delete(SdHostDriverBase *self, uint32_t flags);

/* SdCardServiceBase (cls_105a1838) */
SdCardServiceBase *sd_card_service_base_new(SdCardServiceBase *self);
void               sd_card_service_base_delete(SdCardServiceBase *self, uint32_t flags);

/* SdCardRegsHelper (singleton @ 0x8002efd0) */
void              *sd_card_regs_helper_get_instance(void);
void               sd_card_regs_helper_new(void *self);
void               sd_card_regs_helper_delete(void *self, uint32_t flags);

/* MmcCidReg (16B) */
MmcCidReg         *mmc_cid_new(MmcCidReg *self);
void               mmc_cid_delete(MmcCidReg *self, uint32_t flags);
uint32_t           mmc_cid_raw_ptr(uint32_t self_raw);
uint8_t            mmc_cid_get_mdt_byte(const MmcCidReg *self);
int32_t            mmc_cid_get_mfg_year(const MmcCidReg *self);
uint32_t           mmc_cid_get_mfg_month(const MmcCidReg *self);

/* MmcCsdReg (16B) */
MmcCsdReg         *mmc_csd_new(MmcCsdReg *self);
void               mmc_csd_delete(MmcCsdReg *self, uint32_t flags);
uint32_t           mmc_csd_raw_ptr(uint32_t self_raw);
uint32_t           mmc_csd_get_spec_vers(const MmcCsdReg *self);
uint8_t            mmc_csd_get_tran_speed(const MmcCsdReg *self);
uint8_t            mmc_csd_get_read_bl_len(const MmcCsdReg *self);
uint32_t           mmc_csd_get_c_size(const MmcCsdReg *self);
uint32_t           mmc_csd_get_c_size_mult(const MmcCsdReg *self);
uint32_t           mmc_csd_is_write_protected(const MmcCsdReg *self);
int32_t            mmc_csd_get_capacity_sectors(const MmcCsdReg *self);
int32_t            mmc_csd_get_max_clock_khz(const MmcCsdReg *self);

/* MmcExtCsdReg (512B) */
MmcExtCsdReg      *mmc_ext_csd_new(MmcExtCsdReg *self);
void               mmc_ext_csd_delete(MmcExtCsdReg *self, uint32_t flags);
uint32_t           mmc_ext_csd_raw_ptr(uint32_t self_raw);
uint32_t           mmc_ext_csd_get_sec_count(const MmcExtCsdReg *self);
bool               mmc_ext_csd_supports_52mhz(const MmcExtCsdReg *self);
bool               mmc_ext_csd_supports_26mhz(const MmcExtCsdReg *self);

/* Helper */
uint32_t           sd_clamp_u32_max(uint32_t val, uint32_t max_val);

#endif /* K10D_SD_CARD_CSD_BASE_H */
