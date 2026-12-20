/* ---------------------------------------------------------------------------
 * cluster_map.h — ClusterMap (vtable 0x105aaebc, 0x10 bytes: byte map, count, cursor), 16 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef CLUSTER_MAP_H
#define CLUSTER_MAP_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct ClusterMap {
  uint8_t *map;     /* +0x00: one byte per cluster (1 = set) */
  int      count;   /* +0x04: number of entries */
  uint32_t cursor;  /* +0x08 */
  uint32_t vtable;  /* +0x0c: &DAT_105aaebc */
} ClusterMap;

_Static_assert(offsetof(ClusterMap, count)  == 0x04, "ClusterMap.count");
_Static_assert(offsetof(ClusterMap, cursor) == 0x08, "ClusterMap.cursor");
_Static_assert(offsetof(ClusterMap, vtable) == 0x0c, "ClusterMap.vtable");
_Static_assert(sizeof(ClusterMap)           == 0x10, "ClusterMap size");

void cluster_map_new(ClusterMap *self);
void cluster_map_delete(ClusterMap *self, uint flags);
uint32_t cluster_map_alloc(ClusterMap *self,int pool_flags,void *size);
uint32_t cluster_map_release(ClusterMap *self);
bool cluster_map_clear(ClusterMap *self);
void cluster_map_set_cursor(ClusterMap *self,uint32_t cursor);
uint32_t cluster_map_get_cursor(ClusterMap *self);
uint32_t cluster_map_find_first(ClusterMap *self);
uint32_t cluster_map_find_next(ClusterMap *self,int param_2);
uint32_t cluster_map_find_prev(ClusterMap *self,int param_2);
int cluster_map_rank_of(ClusterMap *self,int param_2);
int cluster_map_count_set(ClusterMap *self);
uint32_t cluster_map_set(ClusterMap *self,int param_2,uint8_t param_3);
uint8_t cluster_map_get(ClusterMap *self,int param_2);
int cluster_map_scan_fwd(ClusterMap *self,int param_2);
int cluster_map_scan_back(ClusterMap *self,int param_2);

#endif /* CLUSTER_MAP_H */
