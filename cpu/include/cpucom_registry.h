/* ---------------------------------------------------------------------------
 * cpucom_registry.h — CpucomRegistry singleton (0x80048318, 0x404 B, 9 methods)
 *
 * Companion CPUCOM command-byte dispatch table and TX transport forwarder (Unit 142).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_REGISTRY_H
#define CPUCOM_REGISTRY_H

#include "cpucom_msg.h"

struct CpucomTask6;

typedef struct CpucomRegistry {
  void               *handlers[256]; /* +0x000..+0x3ff: cmd byte -> CpucomChannelBase * */
  struct CpucomTask6 *transport;     /* +0x400: Task 6 SPI transport/reposter */
} CpucomRegistry;

typedef char _cpucom_reg_size_check[(sizeof(CpucomRegistry) == 0x404) ? 1 : -1];
typedef char _cpucom_reg_off_xport_check[(offsetof(CpucomRegistry, transport) == 0x400) ? 1 : -1];

CpucomRegistry *cpucom_registry_get_instance(void);
uint32_t        cpucom_registry_add(CpucomRegistry *self, int cmd_byte, void *channel);
uint32_t        cpucom_registry_dispatch_rx(CpucomRegistry *self, CpucomMsg *msg);
uint32_t        cpucom_registry_submit_tx(CpucomRegistry *self, CpucomMsg *msg);
void           *cpucom_registry_lookup(CpucomRegistry *self, int cmd_byte);
void            cpucom_registry_dump_cmd05(CpucomRegistry *self, CpucomMsg *msg, void *arg2, void *arg3);
void            cpucom_registry_dump_lens_pkt(CpucomRegistry *self, CpucomMsg *msg, void *arg2, void *arg3);
void            cpucom_registry_new(CpucomRegistry *self);
void            cpucom_registry_delete(CpucomRegistry *self, uint flags);

uint32_t cpucom_static_init(uint32_t arg);

#endif /* CPUCOM_REGISTRY_H */
