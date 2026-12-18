typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xEC]; unsigned int flags; } Obj;
struct A { char p0[0xC]; int c; char p1[0x18 - 0x10]; int x18; int x1C; char p2[0x40 - 0x20]; int x40; char p3[0x70 - 0x44]; int x70; };
struct ANode { struct A *a; struct ANode *next; };
struct L { struct ANode head; char p[0x1C10 - 8]; };
struct M { char p[0x910]; struct L l[4]; };
struct GS { int x0; int flags; };
extern struct M g_ActorMgr;
extern struct GS g_GameState;
extern char *g_FieldObjLists[1];
int func_08805724(void);
int func_088E043C(Obj *, struct A *);
void func_088E0800(Obj *, struct A *);
void func_088DCFEC(void) {
    int i, j;
    if (g_GameState.flags & 2) return;
    for (i = 0; i < 4; i++) {
        struct ANode *h = &g_ActorMgr.l[i].head;
        struct ANode *an;
        for (an = h->next; an != h; an = an->next) {
            struct A *a = an->a;
            if (a->x40 & 0x4000) continue;
            if (!(a->x1C & 0x1000) && a->x70 == 5) continue;
            for (j = 0; j < 4; j++) {
                Node *n;
                if (i == j) continue;
                for (n = ((Node *)(g_FieldObjLists[j] + 0x230))->next; n != (Node *)(g_FieldObjLists[j] + 0x230); n = n->next) {
                    Obj *o = n->obj;
                    if (o->flags & 0x10200) continue;
                    if (o->flags & 0x80000000) {
                        if (a->c) continue;
                    } else if (func_08805724()) continue;
                    if ((o->flags & 0x400000) && !(a->x1C & 0x4000)) continue;
                    if (!(o->flags & 0x140)) continue;
                    if (!func_088E043C(o, a)) continue;
                    if (!a->x18) o->flags |= 0x400; else o->flags |= 0x800;
                    if (o->flags & 0x40) o->flags |= 0x80;
                    if (o->flags & 0x100) func_088E0800(o, a);
                }
            }
        }
    }
}
