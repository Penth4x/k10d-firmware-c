#ifndef K10D_IMG_PIPELINE_SUBSYS_MGR_H
#define K10D_IMG_PIPELINE_SUBSYS_MGR_H

#include <stdint.h>

/*
 * ImgPipelineSubsysMgr (cls_105d6450, 0x10 bytes, SDRAM singleton 0x8005a118).
 * Derives from SubsystemBase (cls_1059e380) and owns the image pipeline controller
 * (cls_105d624c, 0x358 B), 7-entry buffer pool (0x161d4 B), and capture controller
 * singleton (get_or_create_singleton_object_1050b118).
 */
typedef struct ImgPipelineSubsysMgr {
    uint32_t vtable;        /* +0x00: ROM vtable (0x105d6450) */
    void    *pipeline_ctrl; /* +0x04: owned cls_105d624c (0x358 B) */
    void    *buf_pool;      /* +0x08: owned 7-entry buffer pool (0x161d4 B) */
    void    *capture_ctrl;  /* +0x0c: capture controller singleton */
} ImgPipelineSubsysMgr;
_Static_assert(sizeof(ImgPipelineSubsysMgr) == 0x10, "ImgPipelineSubsysMgr size");

ImgPipelineSubsysMgr *img_pipeline_subsys_mgr_get_instance(void);
void img_pipeline_subsys_mgr_init(ImgPipelineSubsysMgr *self);
uint32_t img_pipeline_subsys_mgr_start(ImgPipelineSubsysMgr *self);
void img_pipeline_subsys_mgr_stop(ImgPipelineSubsysMgr *self);
void img_pipeline_subsys_mgr_launch_tasks(ImgPipelineSubsysMgr *self);
ImgPipelineSubsysMgr *img_pipeline_subsys_mgr_new(ImgPipelineSubsysMgr *self);
void img_pipeline_subsys_mgr_delete(ImgPipelineSubsysMgr *self, uint32_t flags);

#endif /* K10D_IMG_PIPELINE_SUBSYS_MGR_H */
