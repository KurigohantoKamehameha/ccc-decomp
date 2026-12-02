/* 0x088DC3BC — matches SNC 1.2.7503.0 -O2. */
typedef struct Node { struct Obj *obj; struct Node *next; } Node;
typedef struct Obj { char pad[0xE8]; int id; unsigned int flags; char pad2[0x120 - 0xF0]; char name[1]; } Obj;
extern char *D_08B64958[1];
extern char D_089BDA4C[1];
int strcmp(const char *, const char *);
void func_088060A0(int, int);
void func_088DC3BC(int id, int on) {
    int i;
    for (i = 0; i < 4; i++) {
        Node *head = (Node *)(D_08B64958[i] + 0x230);
        Node *n;
        for (n = head->next; n != (Node *)(D_08B64958[i] + 0x230); n = n->next) {
            Obj *o = n->obj;
            if (strcmp(o->name, D_089BDA4C) == 0 && id == o->id) {
                if (on) { o->flags |= 0x20; func_088060A0(o->id, 1); }
                else { o->flags &= ~0x20; func_088060A0(o->id, 0); }
            }
        }
    }
}


