/* ---------------------------------------------------------------------------
 * cluster_map.h — ClusterMap (vtable 0x105aaebc, 0x10 bytes: byte map, count, cursor), 16 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef CLUSTER_MAP_H
#define CLUSTER_MAP_H

#include "frv_intrinsics.h"
#include "structs.h"

void cluster_map_new(cls_105aaebc *param_1);
void cluster_map_delete(void *param_1,uint param_2);
uint32_t cluster_map_alloc(cls_105aaebc *param_1,int param_2,void *param_3);
uint32_t cluster_map_release(cls_105aaebc *param_1);
bool cluster_map_clear(cls_105aaebc *param_1);
void cluster_map_set_cursor(void *param_1,uint32_t param_2);
uint32_t cluster_map_get_cursor(int param_1);
uint32_t cluster_map_find_first(int *param_1);
uint32_t cluster_map_find_next(int *param_1,int param_2);
uint32_t cluster_map_find_prev(int *param_1,int param_2);
int cluster_map_rank_of(int *param_1,int param_2);
int cluster_map_count_set(int *param_1);
uint32_t cluster_map_set(int *param_1,int param_2,uint8_t param_3);
uint8_t cluster_map_get(int *param_1,int param_2);
int cluster_map_scan_fwd(int *param_1,int param_2);
int cluster_map_scan_back(int *param_1,int param_2);

#endif /* CLUSTER_MAP_H */
