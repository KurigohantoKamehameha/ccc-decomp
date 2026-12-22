typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; unsigned int flags; char pad2[0x120 - 0xF0]; char name[1]; } Obj;
extern char *g_FieldObjLists[1];
extern char D_089BDA60[1];
int strcmp(const char *, const char *);
int Flag_SetFloorObject(int, unsigned char);
void FieldObj_ToggleRaniDoor(int id, int on) {
    Node *n = 0;
    Obj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = (Node *)(g_FieldObjLists[i] + 0x230);
        for (n = n->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            o = n->obj;
            if (strcmp(o->name, D_089BDA60) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetFloorObject(id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetFloorObject(id, 0);
                }
            }
        }
    }
}
