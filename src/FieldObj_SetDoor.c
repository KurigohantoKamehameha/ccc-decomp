typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; unsigned int flags; char pad2[0x120 - 0xF0]; char name[1]; } Obj;
struct Actor { char p[0x4C]; unsigned int flags; };
extern char *g_FieldObjLists[1];
extern char D_089BD998[1];
extern char D_089BD9A0[1];
extern char D_089BD9B0[1];
extern char D_089BD9C0[1];
extern char D_089BD9D0[1];
extern char D_089BD9E0[1];
extern char D_089BD9E8[1];
extern char D_089BD9F8[1];
extern char D_089BDA08[1];
extern char D_089BDA18[1];
int strcmp(const char *, const char *);
void func_08805E58(int, int);
struct Actor *Actor_FindByKind(int);
void FieldObj_SetDoor(int id, int on) {
    int i;
    for (i = 0; i < 4; i++) {
        Node *n;
        for (n = ((Node *)(g_FieldObjLists[i] + 0x230))->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if ((strcmp(o->name, D_089BD998) == 0 || strcmp(o->name, D_089BD9A0) == 0 || strcmp(o->name, D_089BD9B0) == 0 || strcmp(o->name, D_089BD9C0) == 0 || strcmp(o->name, D_089BD9D0) == 0) && id == o->id) {
                if (on) {
                    struct Actor *a = Actor_FindByKind(1);
                    if (a) a->flags |= 0x2000;
                    o->flags |= 0x20; func_08805E58(o->id, 1);
                } else { o->flags &= ~0x20; func_08805E58(o->id, 0); }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        Node *n;
        for (n = ((Node *)(g_FieldObjLists[i] + 0x230))->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if ((strcmp(o->name, D_089BD9E0) == 0 || strcmp(o->name, D_089BD9E8) == 0 || strcmp(o->name, D_089BD9F8) == 0 || strcmp(o->name, D_089BDA08) == 0 || strcmp(o->name, D_089BDA18) == 0) && id == o->id) {
                if (on) o->flags |= 0x20; else o->flags &= ~0x20;
            }
        }
    }
}
