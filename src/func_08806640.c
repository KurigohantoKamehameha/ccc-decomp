#include "game/save.h"
#include "game/actor.h"
typedef struct Node { void *data; struct Node *next, *prev; } Node;

typedef struct { char pad[0x910]; Node l1; Node l2; } Manager;
extern Manager g_ActorMgr;
Actor *Actor_FindByKind(int); Actor *Actor_FindByName(int); void func_08808D8C(Actor *); void DList_InsertAfter(Node *, Node *); void Mem_Free(void *);
void func_08806640(int name){ Actor *p = Actor_FindByKind(0); Actor *a = Actor_FindByName(name); if (p && a) { Actor *q; unsigned int f; if (p->partner) p->partner->leader = 0; func_08808D8C(a); DList_InsertAfter(&g_ActorMgr.l1, ((Node *)&a->node)); DList_InsertAfter(&g_ActorMgr.l2, ((Node *)&a->link)); a->owner = &g_ActorMgr; a->flags &= ~0x20; q = p->partner; if (q) { q->kind = a->kind; q->leader = 0; } p->partner = a; a->leader = p; a->kind = 1; f = a->flags | 0x11000; a->flags = f; if (f & 0x40000) { if (a->data) { Mem_Free(a->data); a->data = 0; } a->flags &= ~0x40000; } a->data = (char *)&g_Save + 0xEB0; } }
