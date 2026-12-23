typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; char pad2[0x120 - 0xEC]; char name[1]; } Obj;
extern char *g_FieldObjLists[1];
extern char D_089BDABC[1];
char *strstr(const char *, const char *);
int FieldObj_IsReliefId(int id) {
    int i;
    for (i = 0; i < 4; i++) {
        Node *head = (Node *)(g_FieldObjLists[i] + 0x230);
        Node *n;
        for (n = head->next; n != (Node *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if (id == o->id && strstr(o->name, D_089BDABC)) return 1;

        }
    }
    return 0;
}
