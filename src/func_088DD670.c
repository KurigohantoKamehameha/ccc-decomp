struct Slot {
    char pad00[0x14];
    int f14;
    char pad18[0x38];
    int f50;
    char pad54[0x2C];
    void *f80;
    char pad84[0x5C];
};
struct FieldObj {
    char pad00[0xEC];
    unsigned int fEC;
    unsigned int fF0;
};
struct Node {
    struct FieldObj *obj;
    struct Node *next;
};
struct GameState {
    int f00;
    unsigned int flags;
};
extern struct GameState g_GameState;
extern struct Slot D_08B65670[0x20];
extern char *g_FieldObjLists[4];
int func_08968354(int);
void Script_RunAt(struct Slot *, int);
void func_088DF550(struct FieldObj *);
void func_088DD670(void) {
    int i, j, k;
    if (func_08968354(0x1100)) {
        return;
    }
    if ((g_GameState.flags & 0x10) == 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        struct Slot *s = &D_08B65670[i];
        if (s->f80) {
            D_08B65670[i].f50 = 0;
            Script_RunAt(&D_08B65670[i], D_08B65670[i].f14);
        }
    }
    for (j = 0; j < 4; j++) {
        struct Node *head = (struct Node *)(g_FieldObjLists[j] + 0x230);
        struct Node *n;
        for (n = head->next; n != (struct Node *)(g_FieldObjLists[j] + 0x230); n = n->next) {
            struct FieldObj *o = n->obj;
            if ((o->fEC & 0x10000) == 0) {
                if ((o->fF0 & 1) == 0 && (o->fF0 & 4) == 0 && (o->fF0 & 8) == 0) {
                    func_088DF550(o);
                }
            }
        }
    }
    for (k = 0; k < 0x20; k++) {
        struct Slot *s = &D_08B65670[k];
        if (s->f80) {
            D_08B65670[k].f50 = 1;
            Script_RunAt(&D_08B65670[k], D_08B65670[k].f14);
        }
    }
}
