#include "game/gfx_vertex.h"
#include "game/mem_funcs.h"
extern "C" {
extern void *sceGeEdramGetAddr(void);
extern unsigned int *Shadow_WriteAddress(unsigned int *, int, int, unsigned short, unsigned int);
extern void sceKernelDcacheWritebackRange(void *, unsigned int);

static inline int ilog2(int x)
{
    return 31 - __builtin_allegrex_clz(x);
}

void *Shadow_BuildCopyList(int arg0)
{
    unsigned int edram = (unsigned int)sceGeEdramGetAddr();
    unsigned int size = 0xA8;
    unsigned int *cmdBuf = (unsigned int *)Mem_NewArray(size);
    unsigned int *cursor = cmdBuf;
    TexColorVertex *vtx = (TexColorVertex *)((char *)cmdBuf + 0x48);
    *cursor++ = 0xD2000001;
    cursor = Shadow_WriteAddress(cursor, 0x9D, 0x9C, 0x40, 0xD4000);
    *cursor++ = 0x1D000000;
    *cursor++ = 0xC6000101;
    *cursor++ = 0xC9010000;
    *cursor++ = 0xC2000000;
    *cursor++ = 0xC3000001;
    *cursor++ = 0xCB000000;
    *cursor++ = 0x1E000001;
    int logWidth = ilog2(0x80);
    int logHeight = ilog2(0x40);
    cursor = Shadow_WriteAddress(cursor, 0xA8, 0xA0, 0x80, edram + 0xCC000);
    *cursor++ = 0xB8000000 | (logHeight << 8) | logWidth;
    *cursor++ = 0x1280019F;
    cursor = Shadow_WriteAddress(cursor, 0x10, 1, 0, (unsigned int)vtx);
    *cursor++ = 0x04040004;
    *cursor++ = 0x0B000000;
    vtx[0].x = 0.0f;
    vtx[0].y = 0.0f;
    vtx[0].z = 0.0f;
    vtx[1].x = 64.0f;
    vtx[1].y = 0.0f;
    vtx[1].z = 0.0f;
    vtx[2].x = 0.0f;
    vtx[2].y = 32.0f;
    vtx[2].z = 0.0f;
    vtx[3].x = 64.0f;
    vtx[3].y = 32.0f;
    vtx[3].z = 0.0f;
    for (int i = 0; i < 4; i++) {
        vtx[i].color = -1;
    }
    vtx[0].u = 0.0f;
    vtx[0].v = 0.0f;
    vtx[1].u = 128.0f;
    vtx[1].v = 0.0f;
    vtx[2].u = 0.0f;
    vtx[2].v = 64.0f;
    vtx[3].u = 128.0f;
    vtx[3].v = 64.0f;
    sceKernelDcacheWritebackRange(cmdBuf, size);
    return cmdBuf;
}
}
