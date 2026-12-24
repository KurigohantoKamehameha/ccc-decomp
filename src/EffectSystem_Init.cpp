#include "game/effect_context_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_pack_pool_funcs.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_track_pool_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/random_funcs.h"
#include "game/heap_globals.h"
#include "game/effect_system_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Flags {
    unsigned int b0 : 1, b1 : 3, b4 : 1, rest : 27;
} Flags;

char *ParticlePool_Init(char *, int);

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
#ifdef __cplusplus
}
#endif
