typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; int flags; char pad2[0x120 - 0xF0]; char name[1]; } Obj;
extern char *g_FieldObjLists[1];
extern char D_089BDA78[1];
int strcmp(const char *, const char *);
void FieldObj_SetCheckpointActive(int id, int on) {
    Node *n = 0;
    Obj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = (Node *)(g_FieldObjLists[i] + 0x230);
        for (n = n->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            o = n->obj;
            if (strcmp(o->name, D_089BDA78) == 0) {
                if (on) o->flags |= 0x20;
                else o->flags &= ~0x20;
            }
        }
    }
}
