#include "game/save.h"
typedef struct Actor { char p[0x1C]; int flags; char q[0x20]; int f40; char r[0x20]; int f64; } Actor;
typedef struct Node { Actor *actor; struct Node *next; } Node;
typedef struct { char p[0x910]; Node head; char q[0x12F8]; } Group;
extern Group g_ActorMgr[4];
extern void *D_08A27468;
extern int CharaRes_AllReady(void);
extern void func_0882C5B8(void *);
extern int func_08805724(void);
extern void func_0880DAB8(Actor *), func_08808F34(Actor *), func_0880A8AC(Actor *), func_0880B27C(Actor *), func_0880E028(Actor *), func_0880BAEC(Actor *), func_088233BC(Actor *);
void Proc_UpdatePositions(void)
{
    int i;
    Node *n;
    if (CharaRes_AllReady()) {
        func_0882C5B8(D_08A27468);
        for (i = 0; i < 4; i++) {
            Node *head = &g_ActorMgr[i].head;
            for (n = head->next; n != head; n = n->next) {
                Actor *a = n->actor;
                if (a->f40 & 0x4000)
                    continue;
                if (a->f64)
                    continue;
                if (!(g_GameState.flags & 0x40)) {
                    if (!(a->flags & 0x1000) && (a->flags & 4) && !func_08805724())
                        continue;
                } else {
                    if (!(a->flags & 0x1000) && (a->flags & 4))
                        continue;
                }
                func_0880DAB8(a);
                func_08808F34(a);
                func_0880A8AC(a);
                func_0880B27C(a);
                func_0880E028(a);
                func_0880BAEC(a);
                if (!(a->flags & 8))
                    func_088233BC(a);
            }
        }
    }
}
