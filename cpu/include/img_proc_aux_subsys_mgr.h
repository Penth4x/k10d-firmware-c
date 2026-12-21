#ifndef K10D_IMG_PROC_AUX_SUBSYS_MGR_H
#define K10D_IMG_PROC_AUX_SUBSYS_MGR_H

#include <stdint.h>

/*
 * ImgProcAuxSubsysMgr (cls_105c2b94, 0x0c bytes, SDRAM singleton 0x80059ffc).
 * Derives from SubsystemBase (cls_1059e380) and owns two image-processing helper
 * objects (cls_105c2b6c 0x3100 B and cls_105c2de4 0x3140 B).
 */
typedef struct ImgProcAuxSubsysMgr {
    uint32_t vtable; /* +0x00: ROM vtable (0x105c2b94) */
    void    *proc_a; /* +0x04: owned cls_105c2b6c (0x3100 B) */
    void    *proc_b; /* +0x08: owned cls_105c2de4 (0x3140 B) */
} ImgProcAuxSubsysMgr;
_Static_assert(sizeof(ImgProcAuxSubsysMgr) == 0x0c, "ImgProcAuxSubsysMgr size");

ImgProcAuxSubsysMgr *img_proc_aux_subsys_mgr_get_instance(void);
void img_proc_aux_subsys_mgr_init(ImgProcAuxSubsysMgr *self);
uint32_t img_proc_aux_subsys_mgr_start(ImgProcAuxSubsysMgr *self);
void img_proc_aux_subsys_mgr_stop(ImgProcAuxSubsysMgr *self);
uint32_t img_proc_aux_subsys_mgr_launch_noop(uint32_t self);
ImgProcAuxSubsysMgr *img_proc_aux_subsys_mgr_new(ImgProcAuxSubsysMgr *self);
void img_proc_aux_subsys_mgr_delete(ImgProcAuxSubsysMgr *self, uint32_t flags);

#endif /* K10D_IMG_PROC_AUX_SUBSYS_MGR_H */
