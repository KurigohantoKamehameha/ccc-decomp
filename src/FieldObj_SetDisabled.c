typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; unsigned int flags; unsigned int flags2; char pad2[0x120 - 0xF4]; char name[1]; } Obj;
extern char *g_FieldObjLists[1];
int strcmp(const char *, const char *);
void FieldObj_Update(Obj *);
void FieldObj_SetDisabled(const char *name, int id, int on) {
    int i;
    for (i = 0; i < 4; i++) {
        Node *head = (Node *)(g_FieldObjLists[i] + 0x230);
        Node *n;
        for (n = head->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if (strcmp(o->name, name) == 0 && id == o->id) {
                if (on == 1) o->flags |= 0x10000; else o->flags &= ~0x10000;
                FieldObj_Update(o);
                return;
            }
        }
    }
}
