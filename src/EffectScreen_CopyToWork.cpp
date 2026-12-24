#include "game/effect_screen_funcs.h"
#include "game/psp_funcs.h"
#include "game/effect_globals.h"
#include "game/frame_globals.h"

extern "C" {
typedef struct Vtx
{
    short u;
    short v;
    short x;
    short y;
    short z;
} Vtx;

void EffectScreen_CopyToWork(int a0)
{
    void *tex = EffectScreen_GetShownBuffer();
    int state = (int)sceGuGetAllStatus();
    void *fb = (*(void * *)g_EffectWorkBuffer);
    if (fb) {
        Vtx *v;
        sceGuDrawBufferList((void *)1, (int *)fb, 0x100);
        sceGuDisable(5);
        sceGuTexFilter(1, 1);
        sceGuTexFunc(0, 0);
        sceGuScissor(0, 0, 0x100, 0x80);
        sceGuDisable(6);
        sceGuTexMode(1, 0, 0, 0);
        sceGuDisable(4);
        sceGuDisable(1);
        sceGuClear(1);
        sceGuSetStatus(0x15, 0);
        sceGuTexImage(0, 0x200, 0x200, 0x200, tex);
        v = (Vtx *)sceGuGetMemory(0xA0);
        v[0].u = 0;
        v[0].v = 0;
        v[0].x = 0;
        v[0].y = 0;
        v[0].z = 0;
        v[1].u = 0x3C;
        v[1].v = 0x110;
        v[1].x = 0x20;
        v[1].y = 0x80;
        v[1].z = 0;
        v[2].u = 0x3C;
        v[2].v = 0;
        v[2].x = 0x20;
        v[2].y = 0;
        v[2].z = 0;
        v[3].u = 0x78;
        v[3].v = 0x110;
        v[3].x = 0x40;
        v[3].y = 0x80;
        v[3].z = 0;
        v[4].u = 0x78;
        v[4].v = 0;
        v[4].x = 0x40;
        v[4].y = 0;
        v[4].z = 0;
        v[5].u = 0xB4;
        v[5].v = 0x110;
        v[5].x = 0x60;
        v[5].y = 0x80;
        v[5].z = 0;
        v[6].u = 0xB4;
        v[6].v = 0;
        v[6].x = 0x60;
        v[6].y = 0;
        v[6].z = 0;
        v[7].u = 0xF0;
        v[7].v = 0x110;
        v[7].x = 0x80;
        v[7].y = 0x80;
        v[7].z = 0;
        v[8].u = 0xF0;
        v[8].v = 0;
        v[8].x = 0x80;
        v[8].y = 0;
        v[8].z = 0;
        v[9].u = 0x12C;
        v[9].v = 0x110;
        v[9].x = 0xA0;
        v[9].y = 0x80;
        v[9].z = 0;
        v[10].u = 0x12C;
        v[10].v = 0;
        v[10].x = 0xA0;
        v[10].y = 0;
        v[10].z = 0;
        v[11].u = 0x168;
        v[11].v = 0x110;
        v[11].x = 0xC4;
        v[11].y = 0x80;
        v[11].z = 0;
        v[12].u = 0x168;
        v[12].v = 0;
        v[12].x = 0xC0;
        v[12].y = 0;
        v[12].z = 0;
        v[13].u = 0x1A4;
        v[13].v = 0x110;
        v[13].x = 0xE0;
        v[13].y = 0x80;
        v[13].z = 0;
        v[14].u = 0x1A4;
        v[14].v = 0;
        v[14].x = 0xE0;
        v[14].y = 0;
        v[14].z = 0;
        v[15].u = 0x1E0;
        v[15].v = 0x110;
        v[15].x = 0x100;
        v[15].y = 0x80;
        v[15].z = 0;
        sceGuEnable(9);
        sceGuColor(a0);
        sceGuDrawArray(6, (void *)0x800102, 0x10, 0, v);
    }
    sceGuSetAllStatus((void *)state);
    sceGuDrawBufferList((void *)1, (int *)((g_FrameIndex & 1) ? (void *)0x44000 : (void *)0), 0x200);
    sceGuScissor(0, 0, 0x1E0, 0x110);
}
}
