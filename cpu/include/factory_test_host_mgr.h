/* ---------------------------------------------------------------------------
 * factory_test_host_mgr.h — FactoryTestHostMgr (vtable 0x105aa2f4, 0x08 bytes, 7 methods)
 *
 * Singleton holder for FactoryTestHost (singleton at 0x80048784, guard 0x8004878c,
 * atexit node 0x8000fef0; Unit 166).
 * --------------------------------------------------------------------------- */
#ifndef FACTORY_TEST_HOST_MGR_H
#define FACTORY_TEST_HOST_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "factory_test_host.h"

typedef struct FactoryTestHostMgr {
  uint32_t         vtable;  /* +0x00: &DAT_105aa2f4 */
  FactoryTestHost *host;    /* +0x04: owned FactoryTestHost instance (0x64 bytes) */
} FactoryTestHostMgr;

_Static_assert(offsetof(FactoryTestHostMgr, vtable) == 0x00, "FactoryTestHostMgr.vtable");
_Static_assert(offsetof(FactoryTestHostMgr, host)   == 0x04, "FactoryTestHostMgr.host");
_Static_assert(sizeof(FactoryTestHostMgr)           == 0x08, "FactoryTestHostMgr size");

FactoryTestHostMgr *factory_test_host_mgr_get_instance(void);
void                factory_test_host_mgr_create_host(FactoryTestHostMgr *self);
uint32_t            factory_test_host_mgr_start(FactoryTestHostMgr *self);
void                factory_test_host_mgr_destroy_host(FactoryTestHostMgr *self);
void                factory_test_host_mgr_diag_taskstack(FactoryTestHostMgr *self);
FactoryTestHostMgr *factory_test_host_mgr_new(FactoryTestHostMgr *self);
void                factory_test_host_mgr_delete(FactoryTestHostMgr *self, uint flags);

#endif /* FACTORY_TEST_HOST_MGR_H */
