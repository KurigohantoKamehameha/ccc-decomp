#include "game/byte_order.h"
#include "game/ref.h"
#include "game/addr.h"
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
#include "game/particle_pool_funcs.h"
#include "game/random_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/slot_funcs.h"

void EffectSystem_InitStub(void)
{
}

typedef struct Flags {
    BITS4(unsigned int, b0 : 1, b1 : 3, b4 : 1, rest : 27);
} Flags;

char *EffectSystem_Init(int arg0, int arg1)
{
    unsigned int limit = 0x80000;
    char *base = g_EffectWorkMemory;
    char *cursor = EffectPackPool_Init(base, 0x20);
    cursor = (char *)EffectTrackPool_Init((Addr)cursor, 0x80);
    cursor = (char *)EmitterPool_Init((Addr)cursor, 0x80);
    cursor = ParticlePool_Init((Addr)cursor, 0x100);
    unsigned int used = cursor - base;
    char *end = cursor;
    unsigned int totalSize = limit;
    if (used > limit)
        return 0;
    Random_Init();
    EffectContext_Init();
    ((Flags *)&g_EffectSystem)->b0 = 1;
    ((Flags *)&g_EffectSystem)->b4 = 1;
    EffectHeap_Init(end, totalSize - used);
    EffectSystem_InitStub();
    EffectScreen_Init();
    return end;
}

void EffectSystem_Open(void)
{
    if (g_EffectSystem & EFFECT_SYSTEM_READY) {
        EffectSystem_Close();
        g_EffectSystem |= EFFECT_SYSTEM_FIELD_OPEN;
        EffectLists_Create(0);
        Slot_StopById(0);
    }
    EffectSystem_InitStub();
}

int EffectSystem_IsOpen(void)
{
    if ((g_EffectSystem & EFFECT_SYSTEM_READY) == 0) {
        return 0;
    }
    if ((g_EffectSystem & EFFECT_SYSTEM_FIELD_OPEN) == 0) {
        return 0;
    }
    return 0x1;
}

void EffectSystem_Close(void)
{
    if (g_EffectSystem & EFFECT_SYSTEM_FIELD_OPEN) {
        EffectLists_Destroy(0);
        Slot_StopById(0);
        g_EffectSystem &= ~EFFECT_SYSTEM_FIELD_OPEN;
    }
    EffectSystem_InitStub();
}

void EffectSystem_OpenBattle(Addr arg0)
{
    if (g_EffectSystem & EFFECT_SYSTEM_READY) {
        EffectSystem_CloseBattle();
        g_EffectSystem |= EFFECT_SYSTEM_BATTLE_OPEN;
        EffectLists_Create(1);
        Slot_StopById(0);
        g_EffectSystem &= ~EFFECT_SYSTEM_PAUSED;
    }
    EffectSystem_InitStub();
}

void EffectSystem_CloseBattle(void)
{
    if (g_EffectSystem & EFFECT_SYSTEM_BATTLE_OPEN) {
        EffectLists_Destroy(1);
        Slot_StopById(0);
        g_EffectSystem &= ~EFFECT_SYSTEM_BATTLE_OPEN;
    }
    EffectSystem_InitStub();
}

int EffectSystem_AddPack(Addr data, int b1, int tagged)
{
    if ((g_EffectSystem & EFFECT_SYSTEM_READY) && (data != 0)) {
        if (EffectPackPool_Contains(data) != 0) {
            return 1;
        }
        return EffectPackPool_Load(data, b1, tagged);
    }
    return 0;
}

void EffectSystem_RemovePack(Addr pack)
{
    if ((g_EffectSystem & EFFECT_SYSTEM_READY) == 0) {
        return;
    }
    if (pack == 0) {
        return;
    }
    Slot_StopById(pack);
}

Effect *EffectSystem_Create(Addr id, int tagged)
{
    Addr name = (Addr)EffectName_FromId(id);
    Effect *effect = (Effect *)EffectSystem_CreateByName((void *)name, tagged);
    if (effect != 0) {
        effect->key = id;
        return effect;
    }
    return effect;
}

typedef int code(void *);

void *EffectSystem_CreateWithCallback(unsigned int id, int tagged, unsigned char *callback)
{
    char *name;
    void *effect;

    name = (char *)EffectName_FromId(id);
    effect = (void *)EffectSystem_CreateByName(name, tagged);
    if (effect != 0) {
        ((Effect *)effect)->key = id;
    }
    if (callback != (unsigned char *)0x0) {
        (*(code *)callback)(effect);
    }
    return effect;
}

typedef struct CreateByNameFlags {
    BITS5(unsigned int, b0 : 1, b1 : 1, b2 : 1, b3 : 1, rest : 28);
} CreateByNameFlags;

typedef struct Hdr {
    unsigned short off;
} Hdr;

Addr EffectSystem_CreateByName(void *name, int tagged)
{
    Addr pack;

    union {
        REF(Hdr) h;
        REF(char) c;
    } data;

    if ((((CreateByNameFlags *)&g_EffectSystem)->b2 || ((CreateByNameFlags *)&g_EffectSystem)->b3) && name) {
        if (EffectPackPool_FindEffect((EffectPack **)&pack, (int *)&data, (Addr)name)) {
            if (data.h->off)
                return (Addr)EffectLists_NewEffect(
                    (Addr)data.h, (Addr)(data.c + data.h->off), (EffectPack *)pack, tagged);
        }
    }
    return 0;
}

void EffectSystem_ResetEffects(void)
{
    int isOpen = EffectSystem_IsFieldOpen();
    if (isOpen == 0) {
        return;
    }
    EffectLists_Destroy(0);
    EffectLists_Create(0);
}

int EffectSystem_IsAlive(Addr effect)
{
    return EffectLists_Contains(effect);
}

void EffectSystem_Update(float dt)
{
    int battleFlag;
    int fieldFlag;

    if (!(g_EffectSystem & EFFECT_SYSTEM_PAUSED) &&
        ((fieldFlag = g_EffectSystem & EFFECT_SYSTEM_FIELD_OPEN,
             battleFlag = g_EffectSystem & EFFECT_SYSTEM_BATTLE_OPEN, (fieldFlag != 0)) ||
            (battleFlag != 0)) &&
        (EffectLists_GetCount(battleFlag, fieldFlag) != 0)) {
        EffectLists_Update(dt);
    }
    ScreenBreak_Update();
}

void EffectSystem_SetPaused(int paused)
{
    g_EffectSystem = ((g_EffectSystem & ~EFFECT_SYSTEM_PAUSED) | ((paused & 0x1) << 6));
}

int EffectSystem_IsPaused(void)
{
    return ((unsigned int)(g_EffectSystem & EFFECT_SYSTEM_PAUSED) >> 6);
}

void EffectSystem_DrawFront(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & EFFECT_SYSTEM_BATTLE_OPEN) {
        EffectLists_DrawFront(1);
    } else {
        EffectLists_DrawFront(0);
    }
    EffectRender_End();
}

void EffectSystem_DrawBack(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & EFFECT_SYSTEM_BATTLE_OPEN) {
        EffectLists_DrawBack(1);
    } else {
        EffectLists_DrawBack(0);
    }
    EffectRender_End();
}

void EffectSystem_DrawOverlay(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & EFFECT_SYSTEM_BATTLE_OPEN) {
        EffectLists_DrawOverlay(1);
    } else {
        EffectLists_DrawOverlay(0);
    }
    EffectRender_End();
}

void EffectSystem_SetFlag10(int enabled)
{
    g_EffectSystem = ((g_EffectSystem & -17) | ((enabled & 0x1) << 4));
}

void EffectSystem_PrepareModels(void)
{
    EffectPackPool_PrepareModels();
}

int EffectSystem_IsBattle(void)
{
    return ((unsigned int)(g_EffectSystem & EFFECT_SYSTEM_BATTLE_OPEN) >> 3);
}

int EffectSystem_IsFieldOpen(void)
{
    return ((unsigned int)(g_EffectSystem & EFFECT_SYSTEM_FIELD_OPEN) >> 2);
}

void EffectSystem_SetWorkBuffer(Addr buffer)
{
    if (g_EffectSystem & EFFECT_SYSTEM_READY) {
        ((int *)&g_EffectSystem)[1] = buffer;
        EffectScreen_SetWorkBuffer(buffer);
    }
}
