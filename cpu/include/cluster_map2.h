/* ---------------------------------------------------------------------------
 * cluster_map2.h — ClusterMap2 (vtable 0x105aae94, 0x18 bytes: ClusterMap + two u32 side arrays), 11 functions (Unit 170 FAT/MBR formatter)
 * --------------------------------------------------------------------------- */
#ifndef CLUSTER_MAP2_H
#define CLUSTER_MAP2_H

#include "frv_intrinsics.h"
#include "structs.h"

int cluster_map2_new(cls_105aae94 *param_1);
void cluster_map2_delete(cls_105aae94 *param_1,uint param_2);
uint32_t cluster_map2_alloc(cls_105aae94 *param_1,int param_2,int param_3);
uint32_t cluster_map2_release(cls_105aae94 *param_1);
bool cluster_map2_clear(cls_105aae94 *param_1);
void cluster_map2_set_a(int *param_1,int param_2,uint32_t param_3);
void cluster_map2_set_b(int *param_1,int param_2,uint32_t param_3);
uint32_t cluster_map2_get_a(int *param_1,int param_2);
uint32_t cluster_map2_get_b(int *param_1,int param_2);
void cluster_map2_fill_a(int *param_1,uint32_t param_2);
void cluster_map2_fill_b(int *param_1,uint32_t param_2);

#endif /* CLUSTER_MAP2_H */
