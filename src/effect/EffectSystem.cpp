#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/effect_name_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/heap_globals.h"
#include "game/random_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/slot_funcs.h"

extern "C" {
char *ParticlePool_Init(char *, int);
}

void EffectSystem_InitStub(void)
{
}

typedef struct Flags {
    unsigned int b0 : 1, b1 : 3, b4 : 1, rest : 27;
} Flags;

char *EffectSystem_Init(int arg0, int arg1)
{
    unsigned int limit = 0x80000;
    char *base = g_HeapsReady;
    char *p = EffectPackPool_Init(base, 0x20);
    p = (char *)EffectTrackPool_Init((int)p, 0x80);
    p = (char *)EmitterPool_Init((int)p, 0x80);
    p = ParticlePool_Init(p, 0x100);
    unsigned int used = p - base;
    char *end = p;
    unsigned int size = limit;
    if (used > limit)
        return 0;
    Random_Init();
    EffectContext_Init();
    ((Flags *)&g_EffectSystem)->b0 = 1;
    ((Flags *)&g_EffectSystem)->b4 = 1;
    EffectHeap_Init(end, size - used);
    EffectSystem_InitStub();
    EffectScreen_Init();
    return end;
}

void EffectSystem_Open(void)
{
    if (g_EffectSystem & 1) {
        EffectSystem_Close();
        g_EffectSystem |= 4;
        EffectLists_Create(0);
        Slot_StopById(0);
    }
    EffectSystem_InitStub();
}

int EffectSystem_IsOpen(void)
{
    if ((g_EffectSystem & 0x1) == 0) {
        return 0;
    }
    if ((g_EffectSystem & 0x4) == 0) {
        return 0;
    }
    return 0x1;
}

void EffectSystem_Close(void)
{
    if (g_EffectSystem & 4) {
        EffectLists_Destroy(0);
        Slot_StopById(0);
        g_EffectSystem &= ~4;
    }
    EffectSystem_InitStub();
}

void EffectSystem_OpenBattle(int arg0)
{
    if (g_EffectSystem & 1) {
        EffectSystem_CloseBattle();
        g_EffectSystem |= 8;
        EffectLists_Create(1);
        Slot_StopById(0);
        g_EffectSystem &= ~0x40;
    }
    EffectSystem_InitStub();
}

void EffectSystem_CloseBattle(void)
{
    if (g_EffectSystem & 8) {
        EffectLists_Destroy(1);
        Slot_StopById(0);
        g_EffectSystem &= ~8;
    }
    EffectSystem_InitStub();
}

int EffectPackPool_Contains(int p0);

int EffectSystem_AddPack(int p0, int p1, int p2)
{
    if ((g_EffectSystem & 1) && (p0 != 0)) {
        if (EffectPackPool_Contains(p0) != 0) {
            return 1;
        }
        return EffectPackPool_Load(p0, p1, p2);
    }
    return 0;
}

void EffectSystem_RemovePack(int p0)
{
    if ((g_EffectSystem & 0x1) == 0) {
        return;
    }
    if (p0 == 0) {
        return;
    }
    Slot_StopById(p0);
    return;
}

Effect *EffectSystem_Create(int p0, int p1)
{
    int r0 = (int)EffectName_FromId(p0);
    Effect *r1 = (Effect *)EffectSystem_CreateByName((void *)r0, p1);
    if (r1 != 0) {
        r1->key = p0;
        return r1;
    }
    return r1;
}

typedef int code(...);

void *EffectSystem_CreateWithCallback(unsigned int param_1, int param_2, unsigned char *param_3)
{
    char *pcVar1;
    void *pvVar2;

    pcVar1 = (char *)EffectName_FromId(param_1);
    pvVar2 = (void *)EffectSystem_CreateByName(pcVar1, param_2);
    if (pvVar2 != (void *)0x0) {
        *(unsigned int *)((int)pvVar2 + 0x160) = param_1;
    }
    if (param_3 != (unsigned char *)0x0) {
        (*(code *)param_3)(pvVar2);
    }
    return pvVar2;
}

typedef struct CreateByNameFlags {
    unsigned int b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28;
} CreateByNameFlags;

typedef struct Hdr {
    unsigned short off;
} Hdr;

int EffectSystem_CreateByName(void *p, int z)
{
    int n;

    union {
        Hdr *h;
        char *c;
    } u;

    if ((((CreateByNameFlags *)&g_EffectSystem)->b2 || ((CreateByNameFlags *)&g_EffectSystem)->b3) && p) {
        if (EffectPackPool_FindEffect((EffectPack **)&n, (int *)&u, (int)p)) {
            if (u.h->off)
                return (int)EffectLists_NewEffect((int)u.h, (int)(u.c + u.h->off), (EffectPack *)n, z);
        }
    }
    return 0;
}

void EffectSystem_ResetEffects(void)
{
    int r0 = EffectSystem_IsFieldOpen();
    if (r0 == 0) {
        return;
    }
    EffectLists_Destroy(0);
    EffectLists_Create(0);
    return;
}

int EffectSystem_IsAlive(int effect)
{
    return EffectLists_Contains(effect);
}

void EffectSystem_Update(float arg0)
{
    int temp_a0;
    int temp_a1;

    if (!(g_EffectSystem & 0x40) &&
        ((temp_a1 = g_EffectSystem & 4, temp_a0 = g_EffectSystem & 8, (temp_a1 != 0)) || (temp_a0 != 0)) &&
        (EffectLists_GetCount(temp_a0, temp_a1) != 0)) {
        EffectLists_Update(arg0);
    }
    ScreenBreak_Update();
}

void EffectSystem_SetPaused(int p0)
{
    g_EffectSystem = ((g_EffectSystem & -65) | ((p0 & 0x1) << 6));
}

int EffectSystem_IsPaused(void)
{
    return ((unsigned int)(g_EffectSystem & 0x40) >> 6);
}

void EffectSystem_DrawFront(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawFront(1);
    } else {
        EffectLists_DrawFront(0);
    }
    EffectRender_End();
}

void EffectSystem_DrawBack(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawBack(1);
    } else {
        EffectLists_DrawBack(0);
    }
    EffectRender_End();
}

void EffectSystem_DrawOverlay(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawOverlay(1);
    } else {
        EffectLists_DrawOverlay(0);
    }
    EffectRender_End();
}

void EffectSystem_SetFlag10(int p0)
{
    g_EffectSystem = ((g_EffectSystem & -17) | ((p0 & 0x1) << 4));
}

void EffectSystem_PrepareModels(void)
{
    EffectPackPool_PrepareModels();
}

int EffectSystem_IsBattle(void)
{
    return ((unsigned int)(g_EffectSystem & 0x8) >> 3);
}

int EffectSystem_IsFieldOpen(void)
{
    return ((unsigned int)(g_EffectSystem & 0x4) >> 2);
}

void EffectSystem_SetWorkBuffer(int arg0)
{
    if ((*(int *)((char *)(&g_EffectSystem) + 0)) & 1) {
        (*(int *)((char *)(&g_EffectSystem) + 4)) = arg0;
        EffectScreen_SetWorkBuffer(arg0);
    }
}
