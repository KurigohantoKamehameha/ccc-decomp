typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; unsigned int flags; char pad2[0x120 - 0xF0]; char name[1]; } Obj;
extern char *g_FieldObjLists[1];
extern char D_089BDA6C[1];
int strcmp(const char *, const char *);
void func_08806214(int, unsigned char);
void FieldObj_ToggleJinakoDoor(int n0, int zz22) {
    Node *head = 0;
    Obj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        head = (Node *)(g_FieldObjLists[i] + 0x230);
        for (head = head->next; head != (Node *)(g_FieldObjLists[i] + 0x230); head = head->next) {
            o = head->obj;
            if (strcmp(o->name, D_089BDA6C) == 0 && n0 == o->id) {
                if (zz22) {
                    o->flags |= 0x20;
                    func_08806214(n0, 1);
                } else {
                    o->flags &= ~0x20;
                    func_08806214(n0, 0);
                }
            }
        }
    }
}
