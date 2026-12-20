#include "game/save.h"
typedef struct Node { void *data; struct Node *next, *prev; } Node;
typedef struct Actor { char p[0xC]; int fC; char q[0xC]; unsigned int flags; char r[0x910 - 0x20]; Node n1; Node n2; void *owner; char t[4]; struct Actor *f930; struct Actor *f934; char u[0x1B8C - 0x938]; void *f1B8C; } Actor;
typedef struct { char pad[0x910]; Node l1; Node l2; } Manager;
extern Manager g_ActorMgr;
Actor *Actor_FindByKind(int); Actor *Actor_FindByName(int); void func_08808D8C(Actor *); void DList_InsertAfter(Node *, Node *); void Mem_Free(void *);
void func_08806640(int name){ Actor *p = Actor_FindByKind(0); Actor *a = Actor_FindByName(name); if (p && a) { Actor *q; unsigned int f; if (p->f934) p->f934->f930 = 0; func_08808D8C(a); DList_InsertAfter(&g_ActorMgr.l1, &a->n1); DList_InsertAfter(&g_ActorMgr.l2, &a->n2); a->owner = &g_ActorMgr; a->flags &= ~0x20; q = p->f934; if (q) { q->fC = a->fC; q->f930 = 0; } p->f934 = a; a->f930 = p; a->fC = 1; f = a->flags | 0x11000; a->flags = f; if (f & 0x40000) { if (a->f1B8C) { Mem_Free(a->f1B8C); a->f1B8C = 0; } a->flags &= ~0x40000; } a->f1B8C = (char *)&g_Save + 0xEB0; } }
