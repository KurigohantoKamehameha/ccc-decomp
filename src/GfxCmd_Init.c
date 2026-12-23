#include "game/funcs.h"
typedef struct {
    void *f00;
    void *f04;
} Pair;
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
} Entry10;
typedef struct {
    int f00;
    char pad04[0x14];
} Sub18;
typedef struct {
    int f00;
    int f04;
    Sub18 *f08;
} Obj08;
extern void *g_GfxCmdBuffer;
extern int g_GfxLayerCount;
extern int g_GfxPriorityCount;
extern int g_GfxCmdBufferUsed;
extern int g_GfxCmdBufferSize;
extern Pair *g_GfxLists;
extern Pair *g_GfxBackLists;
extern int g_TexBankSlots[0x400];
extern Entry10 g_TexBankEntries[0x80];
extern void *memset(void *, int, unsigned int);
extern void PrimFilter_InitBuffer(void);
extern Obj08 *TexBank_New(int, int);
int GfxCmd_Init(int a0, int a1, int a2) {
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
    g_GfxLists = (Pair *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        g_GfxLists[i].f00 = Mem_NewArray(a2 * 8);
        g_GfxLists[i].f04 = Mem_NewArray(a2 * 4);
        memset(g_GfxLists[i].f00, 0, a2 * 8);
        memset(g_GfxLists[i].f04, 0, a2 * 4);
    }
    g_GfxBackLists = (Pair *)Mem_NewArray(a1 * 8);
    for (i = 0; i < a1; i++) {
        g_GfxBackLists[i].f00 = Mem_NewArray(a2 * 8);
        g_GfxBackLists[i].f04 = Mem_NewArray(a2 * 4);
        memset(g_GfxBackLists[i].f00, 0, a2 * 8);
        memset(g_GfxBackLists[i].f04, 0, a2 * 4);
    }
    for (i = 0; i < 0x400; i++) {
        g_TexBankSlots[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        g_TexBankEntries[i].f00 = -1;
        g_TexBankEntries[i].f08 = 0;
    }
    PrimFilter_InitBuffer();
    o = TexBank_New(1, 4);
    o->f08[0].f00 = 2;
    o->f08[1].f00 = 2;
    o->f08[2].f00 = 2;
    o->f08[3].f00 = 0x20;
    return 1;
}
