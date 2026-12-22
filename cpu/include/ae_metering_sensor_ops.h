/* ---------------------------------------------------------------------------
 * ae_metering_sensor_ops.h — CaptureRingPool (40-entry capture descriptor ring)
 * + ToneCurvePair80 + AE metering / sensor helper ops (Target #184 Phase B,
 * 140 functions in cpu/src/imaging/ae_metering_sensor_ops.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_AE_METERING_SENSOR_OPS_H
#define K10D_AE_METERING_SENSOR_OPS_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "rtos_mutex.h"

/* CaptureRingPool (0x161d4 bytes; ctor @ 0x1051322c, owned by ImgPipelineSubsysMgr+0x08) */
typedef struct CaptureRingPool {
    uint8_t   entries[40][0x8d8]; /* +0x00000..+0x161bf: 40 x 0x8d8-byte capture descriptors (cls_1059e4d0) */
    int32_t   head_idx;           /* +0x161c0: ring head index [0..39] */
    int32_t   tail_idx;           /* +0x161c4: ring tail/next-alloc index [0..39] */
    void     *last_linked;        /* +0x161c8: most recently committed entry pointer */
    RtosMutex mutex;              /* +0x161cc..+0x161d3: 8-byte RTOS mutex */
} CaptureRingPool;
_Static_assert(sizeof(CaptureRingPool) == 0x161d4, "CaptureRingPool size");
_Static_assert(offsetof(CaptureRingPool, entries)     == 0x00000, "CaptureRingPool.entries");
_Static_assert(offsetof(CaptureRingPool, head_idx)    == 0x161c0, "CaptureRingPool.head_idx");
_Static_assert(offsetof(CaptureRingPool, tail_idx)    == 0x161c4, "CaptureRingPool.tail_idx");
_Static_assert(offsetof(CaptureRingPool, last_linked) == 0x161c8, "CaptureRingPool.last_linked");
_Static_assert(offsetof(CaptureRingPool, mutex)       == 0x161cc, "CaptureRingPool.mutex");

/* ToneCurvePair80 (0x142 bytes; ctor @ 0x10513b58) */
typedef struct ToneCurvePair80 {
    uint16_t lo[80]; /* +0x000..+0x09f: 80 16-bit entries */
    uint16_t hi[80]; /* +0x0a0..+0x13f: 80 16-bit entries */
    uint16_t active; /* +0x140..+0x141: active flag (init = 1) */
} ToneCurvePair80;
_Static_assert(sizeof(ToneCurvePair80) == 0x142, "ToneCurvePair80 size");
_Static_assert(offsetof(ToneCurvePair80, lo)     == 0x000, "ToneCurvePair80.lo");
_Static_assert(offsetof(ToneCurvePair80, hi)     == 0x0a0, "ToneCurvePair80.hi");
_Static_assert(offsetof(ToneCurvePair80, active) == 0x140, "ToneCurvePair80.active");

/* CaptureRingPool (20 methods, 0x1051322c..0x10513b22) */
CaptureRingPool *capture_ring_pool_new(CaptureRingPool *self);
void      capture_ring_pool_delete(CaptureRingPool *self, uint32_t flags);
void      capture_ring_pool_mark_ready(CaptureRingPool *self, void *entry);
int       capture_ring_pool_claim_ready(CaptureRingPool *self, void **out_entries, int max_count);
uint32_t *capture_ring_pool_alloc_tail(CaptureRingPool *self, uint32_t tag);
uint32_t *capture_ring_pool_alloc_any(CaptureRingPool *self, uint32_t tag);
void      capture_ring_pool_release(CaptureRingPool *self, uint32_t *entry);
void      capture_ring_pool_mark_done(CaptureRingPool *self, void *entry);
void      capture_ring_pool_get_all_ptrs(CaptureRingPool *self, void **out_40);
int       capture_ring_pool_count_ready(CaptureRingPool *self);
int       capture_ring_pool_count_in_flight(CaptureRingPool *self);
void      capture_ring_pool_list_in_flight(CaptureRingPool *self, void **out_entries, int max_count);
int       capture_ring_pool_count_done(CaptureRingPool *self);
void      capture_ring_pool_list_done(CaptureRingPool *self, void **out_entries, int max_count);
int       capture_ring_pool_count_busy(CaptureRingPool *self);
void      capture_ring_pool_list_busy(CaptureRingPool *self, void **out_entries, int max_count);
void     *capture_ring_pool_find_first_in_flight(CaptureRingPool *self);
int       capture_ring_pool_index_from_head(CaptureRingPool *self, int offset);
int       capture_ring_pool_next_index(CaptureRingPool *self, int idx);
int       capture_ring_pool_prev_index(CaptureRingPool *self, int idx);

/* AE metering, sensor geometry, POD init/free, const stubs & cls_105d624c ctor/dtor (120 functions) */
void copy_object_fields_to_target(int param_1);
void FUN_10511aac(int param_1);
uint32_t compare_two_short_pairs_10511af8(int param_1);
int FUN_10511b1e(int param_1);
void copy_or_compute_pair_from_flags(int param_1);
void init_sr_state_from_params(int param_1);
void update_mode_flags_from_lookup(int param_1);
void evaluate_flash_readiness_flags(int param_1);
void compute_exposure_metering_values(int param_1);
void dispatch_status_code_by_index(int param_1);
void set_flag_and_count_from_byte(int param_1);
void compute_sensor_region_offsets(int param_1);
void compute_pointer_offsets_and_init_struct(int param_1);
uint align_down_to_32_bytes(uint32_t param_1,int param_2);
void init_100_byte_struct(uint32_t *param_1);
void free_heap_if_flag_set_10512c6e(int param_1,uint param_2);
void zero_initialize_60_byte_object(uint32_t *param_1);
void free_heap_if_flag_set_10512ce0(int param_1,uint param_2);
void zero_init_36_byte_struct(uint16_t *param_1);
void free_heap_if_flag_set_10512d3a(int param_1,uint param_2);
void init_0x20_byte_object(uint8_t *param_1);
void free_heap_if_flag_set_10512da6(int param_1,uint param_2);
void init_16_byte_struct(uint16_t *param_1);
void free_heap_if_flag_set_10512dfa(int param_1,uint param_2);
uint16_t * alloc_and_init_0x2050_buffer(uint16_t *param_1);
void free_heap_if_flag_set_10512ed0(int param_1,uint param_2);
void init_0x38_byte_struct(uint32_t *param_1);
void free_heap_if_flag_set_10512f40(int param_1,uint param_2);
void zero_init_0x94_byte_struct(uint16_t *param_1);
void free_heap_if_flag_set_10513050(int param_1,uint param_2);
void cls_105d5aac_delete(cls_1059e2e0 *param_1,uint param_2);
void free_object_if_flag_set_105130aa(int param_1,uint param_2);
void store_vtable_and_free_if_flagged_105130cc(uint32_t *param_1,uint param_2);
uint32_t return_0_stub_105130ec(void);
uint32_t return_0_stub_105130f0(void);
uint32_t return_0_stub_105130f4(void);
uint32_t return_0_stub_105130f8(void);
uint32_t return_0_stub_105130fc(void);
uint32_t return_1_stub_10513100(void);
uint32_t return_1_stub_10513104(void);
uint32_t return_1_stub_10513108(void);
uint32_t return_1_stub_1051310c(void);
uint32_t return_2_stub_10513110(void);
uint32_t return_0_stub_10513114(void);
uint32_t return_0_stub_10513118(void);
uint32_t return_0_stub_1051311c(void);
uint32_t return_0_stub_10513120(void);
uint32_t return_0_stub_10513124(void);
uint32_t return_0_stub_10513128(void);
uint32_t return_0_stub_1051312c(void);
uint32_t return_0_stub_10513130(void);
uint32_t return_0_stub_10513134(void);
uint32_t return_0_stub_10513138(void);
uint32_t return_1_stub_1051313c(void);
uint32_t return_0_stub_10513140(void);
uint32_t return_0_stub_10513144(void);
uint32_t return_0_stub_10513148(void);
uint32_t return_0_stub_1051314c(void);
uint32_t return_0_stub_10513150(void);
uint32_t return_0_stub_10513154(void);
uint32_t return_0_stub_10513158(void);
uint32_t return_0_stub_1051315c(void);
uint32_t return_0_stub_10513160(void);
uint32_t return_0_stub_10513164(void);
uint32_t return_0_stub_10513168(void);
uint32_t return_0_stub_1051316c(void);
uint32_t return_0_stub_10513170(void);
uint32_t return_0_stub_10513174(void);
uint32_t return_0_stub_10513178(void);
uint32_t return_0_stub_1051317c(void);
uint32_t return_0_stub_10513180(void);
uint32_t return_1_stub_10513184(void);
uint32_t return_0_stub_10513188(void);
uint32_t return_1_stub_1051318c(void);
uint32_t return_0_stub_10513190(void);
uint32_t return_0_stub_10513194(void);
uint32_t return_1_stub_10513198(void);
uint32_t return_0_stub_1051319c(void);
uint32_t return_0_stub_105131a0(void);
uint32_t return_0_stub_105131a4(void);
uint32_t return_0_stub_105131a8(void);
uint32_t return_0_stub_105131ac(void);
uint32_t return_0_stub_105131b0(void);
uint32_t return_0_stub_105131b4(void);
uint32_t return_0_stub_105131b8(void);
uint32_t return_0_stub_105131bc(void);
uint32_t return_0_stub_105131c0(void);
uint32_t return_0_stub_105131c4(void);
uint32_t return_0_stub_105131c8(void);
uint32_t return_0_stub_105131cc(void);
uint32_t return_0_stub_105131d0(void);
uint32_t return_0_stub_105131d4(void);
uint32_t return_0_stub_105131d8(void);
uint32_t return_0_stub_105131dc(void);
uint32_t return_0_stub_105131e0(void);
uint32_t return_0_stub_105131e4(void);
uint32_t return_0_stub_105131e8(void);
uint32_t return_0_stub_105131ec(void);
uint32_t return_0_stub_105131f0(void);
uint32_t return_0_stub_105131f4(void);
uint32_t return_0_stub_105131f8(void);
uint32_t return_0_stub_105131fc(void);
uint32_t return_0_stub_10513200(void);
uint32_t return_1_stub_10513204(void);
uint32_t return_0_stub_10513208(void);
uint32_t return_0_stub_1051320c(void);
uint32_t return_0_stub_10513210(void);
uint32_t return_0_stub_10513214(void);
uint32_t return_0_stub_10513218(void);
uint32_t return_0_stub_1051321c(void);
uint32_t return_1_stub_10513220(void);
uint32_t return_0_stub_10513224(void);
uint32_t return_0_stub_10513228(void);
void init_0x142_byte_buffer(void *param_1);
void free_heap_if_flag_set_10513bb2(void *param_1,uint param_2);
void write_two_words_to_struct_10513bca(uint16_t *base,int idx,uint16_t lo_half,uint16_t hi_half);
void init_28_byte_struct(uint32_t *param_1);
void free_heap_if_flagged_10513c18(void *param_1,uint param_2);
uint32_t * cls_105d624c_new(uint32_t *param_1);
void cls_105d624c_delete(cls_105d624c *param_1,uint param_2);

#endif /* K10D_AE_METERING_SENSOR_OPS_H */
