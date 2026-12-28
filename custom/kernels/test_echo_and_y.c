/* Minimal Strict-QEMU certification kernel for Slice #71 RAM Kernel Loader.
 * Verifies ABI version, struct size, out_regs[0..15], uptime_ms, and live Y-plane access. */
#include "k10d_ram_kernel.h"

__attribute__((section(".text.entry"), used))
int32_t kernel_entry(const k10d_kernel_api_t *api, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
    if (!api || api->api_version != K10D_RAM_KERNEL_API_VER) return -1;
    api->out_regs[0] = (int32_t)api->api_version;
    api->out_regs[1] = (int32_t)api->struct_size;
    api->out_regs[2] = (int32_t)api->img_w;
    api->out_regs[3] = (int32_t)api->img_h;
    api->out_regs[4] = (int32_t)api->uptime_ms();
    api->out_regs[5] = a0 + a1 * 2 + a2 * 3 + a3 * 4;
    if (api->py && api->img_w >= 16U && api->img_h >= 16U && a0 == 1) {
        /* Safe deterministic test: sum first 64 Y pixels & add +1 to pixel[0] */
        int32_t sum = 0;
        for (uint32_t i = 0U; i < 64U; i++) sum += (int32_t)api->py[i];
        api->out_regs[6] = sum;
        api->py[0] = (uint8_t)((api->py[0] + 1U) & 0xffU);
    }
    return 0x10d71;
}
