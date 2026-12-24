#include "game/layout.h"

struct O { char p[0x44]; void *vt; char q[0x50 - 0x48]; char l[7][0x60]; char f2F0[0xC]; char f2FC[0x20]; int f31C; int f320; int f324; char r[0x330 - 0x328]; float f330; float f334; char s[0x340 - 0x338]; int f340; int f344; int f348; int f34C; char f350[0x5D0]; int f920; int f924; int f928; int f92C; unsigned char f930; };
extern char Osioki_vtable[1], Osioki_LoadPack_method[1], OsiokiPaths_Ctor[]; extern void *g_TaskList; extern int g_OsiokiHp;
void List_Init(struct O *, int); void Layout_Init(Layout *); void __vec_new(void *, int, int, void *); void FileBuf_Ctor(void *); void OsiokiState_Ctor(void *); void List_PushBack(void *, struct O *); void Task_SetPriority(struct O *, int); void Osioki_SetState(void *, char *, void *);
struct O *Osioki_Ctor(struct O *o, int k)
{
    int i;
    List_Init(o, 0);
    o->vt = Osioki_vtable;
    Layout_Init(o->l[0]);
    Layout_Init(o->l[1]);
    Layout_Init(o->l[2]);
    Layout_Init(o->l[3]);
    Layout_Init(o->l[4]);
    Layout_Init(o->l[5]);
    Layout_Init(o->l[6]);
    FileBuf_Ctor(o->f2F0);
    OsiokiState_Ctor(o->f2FC);
    o->f31C = -1;
    o->f320 = 0;
    o->f324 = k;
    o->f330 = 0.0f;
    o->f334 = 0.0f;
    o->f340 = 0;
    o->f344 = -1;
    o->f348 = 3;
    o->f34C = 0;
    __vec_new(o->f350, 3, 0x1F0, OsiokiPaths_Ctor);
    o->f920 = 0;
    o->f924 = 6;
    o->f928 = 6;
    o->f92C = 0;
    o->f930 = 0;
    List_PushBack(g_TaskList, o);
    Task_SetPriority(o, 7);
    Osioki_SetState(o->f2FC, Osioki_LoadPack_method, 0);
    g_OsiokiHp = o->f348;
    return o;
}
