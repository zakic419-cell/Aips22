#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <debug.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ps2ip.h>
#include <netman.h>
#include <wolfssl/ssl.h>

extern unsigned char ps2dev9_irx[];
extern unsigned int size_ps2dev9_irx;

extern unsigned char netman_irx[];
extern unsigned int size_netman_irx;

extern unsigned char smap_irx[];
extern unsigned int size_smap_irx;

static int load_irx_from_mem(const char *name, void *buf, int size) {
    int ret = SifExecModuleBuffer(buf, size, 0, NULL, NULL);
    if (ret < 0) {
        scr_printf("Failed to load IRX %s: %d\n", name, ret);
        return -1;
    }
    return 0;
}

static int init_network(void) {
    if (load_irx_from_mem("ps2dev9", ps2dev9_irx, size_ps2dev9_irx) < 0) {
        return -1;
    }
    if (load_irx_from_mem("netman", netman_irx, size_netman_irx) < 0) {
        return -1;
    }
    if (load_irx_from_mem("smap", smap_irx, size_smap_irx) < 0) {
        return -1;
    }

    ps2ipInit(NULL, NULL, NULL);
    return 0;
}

static int init_wolfssl(void) {
    int ret = wolfSSL_Init();
    if (ret != WOLFSSL_SUCCESS) {
        scr_printf("wolfSSL_Init failed: %d\n", ret);
        return -1;
    }

    WOLFSSL_CTX *ctx = wolfSSL_CTX_new(wolfTLSv1_2_client_method());
    if (ctx == NULL) {
        scr_printf("wolfSSL_CTX_new failed\n");
        wolfSSL_Cleanup();
        return -1;
    }

    wolfSSL_CTX_set_verify(ctx, WOLFSSL_VERIFY_NONE, NULL);

    /* أضف هنا منطق الاتصال والمقبس (socket) عند تحديد العنوان والمنفذ */

    wolfSSL_CTX_free(ctx);
    wolfSSL_Cleanup();
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    SifInitRpc(0);
    init_scr();

    scr_printf("Starting PS2 network + wolfSSL test...\n");

    if (init_network() < 0) {
        scr_printf("Network init failed.\n");
        SleepThread();
        return 1;
    }

    scr_printf("Network initialized.\n");

    if (init_wolfssl() < 0) {
        scr_printf("wolfSSL init failed.\n");
        SleepThread();
        return 1;
    }

    scr_printf("wolfSSL initialized successfully.\n");
    SleepThread();
    return 0;
}
