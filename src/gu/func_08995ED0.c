#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx
{
    int f0;
    REF(unsigned) start;
    REF(unsigned) current;
    int size;
    int finished;
    char pad[0xE4];
    int parent;
} GuCtx;
typedef struct GuState
{
    int inited;
    int started;
    int f8;
    int index;
    int callMode;
    char pad[0x34];
    REF(GuCtx) ctx;
    GuCtx contexts[5];
} GuState;
extern GuState D_08AF2C84;
int guCheckStall(void);
int sceKernelCpuSuspendIntr(void);
void sceKernelCpuResumeIntr(int);
static inline void sendCommandi(int cmd, int argument)
{
    *(D_08AF2C84.ctx->current++) = (cmd << 24) | argument;
}

Addr func_08995ED0(unsigned short id)
{
    Addr result;
    Addr size;
    int intr;
    int parent;
    result = 0x80000021;
    if (D_08AF2C84.ctx->finished != 0)
        goto out;
    result = 0x80000107;
    switch (D_08AF2C84.index)
    {
    case 0:
        sendCommandi(0x0F, id);
        sendCommandi(0x0C, 0);
        size = guCheckStall();
        if (size < 0)
        {
            result = size;
            goto out;
        }
        break;
    case 2:
    case 4:
        sendCommandi(0x0F, id);
        sendCommandi(0x0C, 0);
        break;
    case 1:
    case 3:
        if (D_08AF2C84.callMode == 1)
        {
            sendCommandi(0x0E, 0x120000);
            sendCommandi(0x0C, 0);
        }
        else
        {
            sendCommandi(0x0B, 0);
        }
        break;
    default:
        goto out;
    }
    size = (Addr)D_08AF2C84.ctx->current - (Addr)D_08AF2C84.ctx->start;
    intr = sceKernelCpuSuspendIntr();
    parent = D_08AF2C84.contexts[D_08AF2C84.index].parent;
    D_08AF2C84.contexts[D_08AF2C84.index].parent = -1;
    D_08AF2C84.index = parent;
    if (parent < 0)
        D_08AF2C84.ctx = 0;
    else
        D_08AF2C84.ctx = &D_08AF2C84.contexts[parent];
    sceKernelCpuResumeIntr(intr);
    result = size;
out:
    return result;
}
