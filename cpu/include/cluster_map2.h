/* ---------------------------------------------------------------------------
 * cluster_map2.h — ClusterMap2 (vtable 0x105aae94, 0x18 bytes: ClusterMap + two u32 side arrays), 11 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef CLUSTER_MAP2_H
#define CLUSTER_MAP2_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "cluster_map.h"

typedef struct ClusterMap2 {
  ClusterMap base;   /* +0x00..+0x0f (vtable @+0x0c = &DAT_105aae94) */
  uint32_t  *arr_a;  /* +0x10: per-cluster u32 side array A */
  uint32_t  *arr_b;  /* +0x14: per-cluster u32 side array B */
} ClusterMap2;

_Static_assert(offsetof(ClusterMap2, arr_a) == 0x10, "ClusterMap2.arr_a");
_Static_assert(offsetof(ClusterMap2, arr_b) == 0x14, "ClusterMap2.arr_b");
_Static_assert(sizeof(ClusterMap2)          == 0x18, "ClusterMap2 size");

ClusterMap2 *cluster_map2_new(ClusterMap2 *self);
void cluster_map2_delete(ClusterMap2 *self, uint flags);
uint32_t cluster_map2_alloc(ClusterMap2 *self,int pool_flags,int count);
uint32_t cluster_map2_release(ClusterMap2 *self);
bool cluster_map2_clear(ClusterMap2 *self);
void cluster_map2_set_a(ClusterMap2 *self,int param_2,uint32_t param_3);
void cluster_map2_set_b(ClusterMap2 *self,int param_2,uint32_t param_3);
uint32_t cluster_map2_get_a(ClusterMap2 *self,int param_2);
uint32_t cluster_map2_get_b(ClusterMap2 *self,int param_2);
void cluster_map2_fill_a(ClusterMap2 *self,uint32_t param_2);
void cluster_map2_fill_b(ClusterMap2 *self,uint32_t param_2);

#endif /* CLUSTER_MAP2_H */
