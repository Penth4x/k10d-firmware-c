/* sdfs.h — SD filesystem vtable wrappers (shared by fw_updater.h + service_ctrl.h)
 *
 * The sd_fs_obj has a vtable with:
 *   slot 5 = open(path, mode, handle_out) -> int (0 on failure)
 *   slot 6 = close(handle)                -> void
 *   slot 7 = read(handle, buf, size)      -> int (0 on failure)
 *   slot 8 = write(handle, buf, len)      -> void
 */

#ifndef SDFS_H
#define SDFS_H

#include <stddef.h>
#include "frv_intrinsics.h"
#include "media_root_mgr.h"

static inline int sdfs_open(void *sd_fs, const void *path, int mode, uint32_t *handle_out)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  return vt[5].fn((uint8_t *)sd_fs + vt[5].adj, path, mode, handle_out);
}

static inline void sdfs_close(void *sd_fs, uint32_t handle)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  vt[6].fn((uint8_t *)sd_fs + vt[6].adj, handle);
}

static inline int sdfs_read(void *sd_fs, uint32_t handle, void *buf, uint32_t size)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  return vt[7].fn((uint8_t *)sd_fs + vt[7].adj, handle, buf, size);
}

static inline int sdfs_write(void *sd_fs, uint32_t handle, const void *buf, uint32_t len)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)sd_fs;
  return vt[8].fn((uint8_t *)sd_fs + vt[8].adj, handle, buf, len);
}

/* Get the SD filesystem object from the camera singleton */
static inline void *sdfs_from_camera(void)
{
  return *(void **)((uint8_t *)media_root_mgr_get_instance() + 0xc);
}

#include "sd_file_info.h"

#endif /* SDFS_H */
