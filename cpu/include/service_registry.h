/* service_registry.h - Unit 104 ServiceRegistry (typed consolidation)
 * Auto-generated from 8 .c files in cpu/src/104_settings_context_manager/.
 * Do not edit manually.
 */

#ifndef __SERVICE_REGISTRY__
#define __SERVICE_REGISTRY__

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>

/* ServiceRegistryEntry: 0x0c bytes per entry (256 entries = 0xc00 total) */
typedef struct ServiceRegistryEntry {
  uint8_t in_use;       /* +0x00 */
  uint8_t _pad[3];      /* +0x01..+0x03 */
  int32_t service_id;   /* +0x04 */
  void   *service;      /* +0x08 */
} ServiceRegistryEntry;

/* ServiceRegistry: 0xc00 bytes (256 entries) */
typedef struct ServiceRegistry {
  ServiceRegistryEntry entries[256]; /* +0x00..+0xbff */
} ServiceRegistry;

_Static_assert(sizeof(ServiceRegistryEntry) == 0x0c, "ServiceRegistryEntry must be 0x0c bytes");
_Static_assert(offsetof(ServiceRegistryEntry, in_use) == 0x00, "in_use at +0x00");
_Static_assert(offsetof(ServiceRegistryEntry, service_id) == 0x04, "service_id at +0x04");
_Static_assert(offsetof(ServiceRegistryEntry, service) == 0x08, "service at +0x08");
_Static_assert(sizeof(ServiceRegistry) == 0xc00, "ServiceRegistry must be 0xc00 bytes");

/* Prototypes */
ServiceRegistry * service_registry_get_instance(void);
uint32_t service_registry_register(ServiceRegistry *self, int index, void *service);
uint32_t service_registry_lookup(ServiceRegistry *self, int index);
int service_registry_new(int param_1);
void service_registry_delete(int self, uint flags);
void service_registry_entry_set_service(ServiceRegistryEntry *entry, int service_ptr);
void service_registry_entry_new(uint8_t *param_1);
void service_registry_entry_delete(int param_1, uint flags);

#endif /* __SERVICE_REGISTRY__ */
