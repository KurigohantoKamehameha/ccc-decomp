struct Obj { char pad[0xE8]; int id; int flags; int fF0; char pad2[0x120 - 0xF4]; char name[1]; };
struct Node { Obj *obj; Node *next; };
struct Mgr { char pad[0x230]; Node head; };
struct __attribute__((aligned(16))) Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(const Vec3 &v) { x = v.x; y = v.y; z = v.z; }
};
extern "C" {
extern Mgr *g_FieldObjLists[];
int strcmp(const char *, const char *);
void FieldObj_StartMove(Obj *, Vec3, int);
}
extern "C" void FieldObj_MoveByName(const char *name, int id, Vec3 pos, int arg) {
    Node *n = 0;
    Obj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = &g_FieldObjLists[i]->head;
        for (n = n->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            o = n->obj;
            if (o && strcmp(o->name, name) == 0 && o->id == id) {
                FieldObj_StartMove(o, pos, arg);
                break;
            }
        }
    }
}
