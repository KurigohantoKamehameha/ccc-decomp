#ifdef __cplusplus
extern "C" {
#endif
typedef struct Obj { char pad[0xE8]; int id; int flags; int fF0; char pad2[0x120 - 0xF4]; char name[1]; } Obj;
typedef struct Node { Obj *obj; struct Node *next; } Node;
typedef struct Mgr { char pad[0x230]; Node head; } Mgr;
typedef struct Vec3 { float x, y, z; } Vec3;
extern Mgr *g_FieldObjLists[];
void func_088DC8BC(int id, int on) {
    Node *n = 0; Obj *o = 0; int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head; for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && id == o->id) { if (on) o->fF0 |= 1; else o->fF0 &= ~1; }
        }
    }
}
#ifdef __cplusplus
}
#endif
