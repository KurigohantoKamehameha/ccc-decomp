typedef struct Obj { char pad[0x44]; int kind; } Obj;
typedef struct Node { Obj *obj; struct Node *next; } Node;
extern Node D_08B6C460;
void func_088E4210(Obj *o, char *buf);
int strcmp(const char *a, const char *b);
Obj *func_0890DAC8(const char *name)
{
    Node *n;
    for (n = D_08B6C460.next; n != &D_08B6C460; n = n->next) {
        Obj *o = n->obj;
        if (o->kind != 0x32 && o->kind != 0x33) {
            char buf[0x100];
            func_088E4210(o, buf);
            if (strcmp(buf, name) == 0)
                return o;
        }
    }
    return 0;
}
