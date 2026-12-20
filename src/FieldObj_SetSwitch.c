typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; unsigned int flags; char pad2[0x120 - 0xF0]; char name[1]; } Obj;
extern char *g_FieldObjLists[1];
extern char D_089BDA90[1];
extern char D_089BDA98[1];
extern char D_089BDAA4[1];
extern char D_089BDAB0[1];
int strcmp(const char *, const char *);
void func_088063FC(int, int);
void FieldObj_SetSwitch(int id, int on) {
    int i;
    for (i = 0; i < 4; i++) {
        Node *head = (Node *)(g_FieldObjLists[i] + 0x230);
        Node *n;
        for (n = head->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if ((strcmp(o->name, D_089BDA90) == 0 || strcmp(o->name, D_089BDA98) == 0 || strcmp(o->name, D_089BDAA4) == 0 || strcmp(o->name, D_089BDAB0) == 0) && id == o->id) {
                if (on) { o->flags |= 0x20; func_088063FC(o->id, 1); }
                else { o->flags &= ~0x20; func_088063FC(o->id, 0); }
            }
        }
    }
}
