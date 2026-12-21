/* ---------------------------------------------------------------------------
 * img_proc_subsys_mgr.h — ImgProcSubsysMgr (cls_105d436c, 0x80 B, 7 methods)
 *
 * Main K10D Stage-2 image-processing subsystem manager (SDRAM singleton at
 * 0x8005a00c). Owns 31 sub-objects (members[0..30] at +0x04..+0x7c), wires
 * cross-references to ImgProcAuxSubsysMgr/CpucomMgr/MediaRootMgr, and
 * starts 14 image-processing RTOS tasks.
 * --------------------------------------------------------------------------- */
#ifndef K10D_IMG_PROC_SUBSYS_MGR_H
#define K10D_IMG_PROC_SUBSYS_MGR_H

#include <stddef.h>
#include <stdint.h>

typedef struct ImgProcSubsysMgr {
    uint32_t vtable;      /* +0x00: vtable pointer (DAT_105d436c) */
    void    *members[31]; /* +0x04..+0x7c: 31 image-processing sub-objects */
} ImgProcSubsysMgr;
_Static_assert(sizeof(ImgProcSubsysMgr) == 0x80, "ImgProcSubsysMgr size");
_Static_assert(offsetof(ImgProcSubsysMgr, members) == 0x04, "ImgProcSubsysMgr.members");

ImgProcSubsysMgr *img_proc_subsys_mgr_get_instance(void);
void              img_proc_subsys_mgr_init(ImgProcSubsysMgr *self, uint32_t mode_arg);
uint32_t          img_proc_subsys_mgr_start(ImgProcSubsysMgr *self, uint32_t mode_arg);
void              img_proc_subsys_mgr_stop(ImgProcSubsysMgr *self);
void              img_proc_subsys_mgr_launch_tasks(ImgProcSubsysMgr *self);
ImgProcSubsysMgr *img_proc_subsys_mgr_new(ImgProcSubsysMgr *self);
void              img_proc_subsys_mgr_delete(ImgProcSubsysMgr *self, uint32_t flags);

#endif /* K10D_IMG_PROC_SUBSYS_MGR_H */
