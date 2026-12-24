#include "game/tex_bank.h"
#include "game/gfx_cmd.h"
#include "game/gfx_cmd_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/prim_filter_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct Sub18
{
    int flags;
    char pad04[0x14];
} Sub18;

typedef struct Obj08
{
    int id;
    int count;
    Sub18 *textures;
} Obj08;

extern void *g_GfxCmdBuffer;
extern int g_GfxLayerCount;
extern int g_GfxPriorityCount;
extern int g_GfxCmdBufferUsed;
extern int g_GfxCmdBufferSize;
extern GfxCmdList *g_GfxLists;
extern GfxCmdList *g_GfxBackLists;
extern int g_TexBankSlots[0x400];
extern TexBankEntry g_TexBankEntries[0x80];

int GfxCmd_Init(int a0, int a1, int a2)
{
    int i;
    Obj08 *o;
    if (g_GfxCmdBuffer != 0) {
        return 0;
    }
    g_GfxCmdBuffer = Mem_NewArray(a0);
    memset(g_GfxCmdBuffer, 0, a0);
    g_GfxCmdBufferSize = a0;
    g_GfxLayerCount = a1;
    g_GfxPriorityCount = a2;
    g_GfxCmdBufferUsed = 0;
    g_GfxLists = (GfxCmdList *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        g_GfxLists[i].heads = (GfxCmd *)Mem_NewArray(a2 * 8);
        g_GfxLists[i].tails = (GfxCmd **)Mem_NewArray(a2 * 4);
        memset(g_GfxLists[i].heads, 0, a2 * 8);
        memset(g_GfxLists[i].tails, 0, a2 * 4);
    }
    g_GfxBackLists = (GfxCmdList *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        g_GfxBackLists[i].heads = (GfxCmd *)Mem_NewArray(a2 * 8);
        g_GfxBackLists[i].tails = (GfxCmd **)Mem_NewArray(a2 * 4);
        memset(g_GfxBackLists[i].heads, 0, a2 * 8);
        memset(g_GfxBackLists[i].tails, 0, a2 * 4);
    }
    for (i = 0; i < 0x400; i++) {
        g_TexBankSlots[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        g_TexBankEntries[i].id = -1;
        g_TexBankEntries[i].textures = (void *)0;
    }
    PrimFilter_InitBuffer();
    o = (Obj08 *)TexBank_New(1, 4);
    o->textures[0].flags = 2;
    o->textures[1].flags = 2;
    o->textures[2].flags = 2;
    o->textures[3].flags = 0x20;
    return 1;
}
}
