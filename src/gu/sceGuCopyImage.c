#include "game/ref.h"
#include "game/addr.h"

typedef struct GuCtx {
    REF(unsigned int) start;
    REF(unsigned int) stall;
    REF(unsigned int) current;
} GuCtx;
typedef struct GuState {
    char pad0[0x48];
    REF(GuCtx) ctx;
} GuState;
extern GuState D_08AF2C84;

static inline void sendWord(GuCtx *ctx, UAddr word)
{
    *(ctx->current++) = word;
}

static inline void sendCommand(GuCtx *ctx, int cmd, Addr argument)
{
    *(ctx->current++) = (cmd << 24) | argument;
}

static inline void sendBuffer(GuCtx *ctx, int low, int high, UAddr address, int width)
{
    sendWord(ctx, (((address >> 24) & 0xF) << 16 | (high << 24)) | width);
    sendCommand(ctx, low, address & 0xFFFFFF);
}

void sceGuCopyImage(int psm, int sx, int sy, int width, int height, int srcw, void *src, int dx, int dy, int destw, void *dest)
{
    GuCtx *ctx = D_08AF2C84.ctx;

    if (((sx + width) | (dx + width)) & ~0x3FF)
        return;
    sendBuffer(ctx, 0xB2, 0xB3, (UAddr)src, srcw);
    sendCommand(ctx, 0xEB, sy << 10 | sx);
    sendBuffer(ctx, 0xB4, 0xB5, (UAddr)dest, destw);
    sendCommand(ctx, 0xEC, dy << 10 | dx);
    sendCommand(ctx, 0xEE, (height - 1) << 10 | (width - 1));
    sendCommand(ctx, 0xEA, psm == 3);
}
