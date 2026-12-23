#include "game/actor_flag_groups.h"

int func_0882171C(Actor *, int);
int func_08821684(void){ ActorLink *n; int c = 0; for (n = g_ActorMgr[1].node.next; n != &g_ActorMgr[1].node; n = n->next) { Actor *a = n->actor; if (a->kind == 2) continue; if (a->kind == 3) continue; if (func_0882171C(a, 0)) c++; } return c; }
