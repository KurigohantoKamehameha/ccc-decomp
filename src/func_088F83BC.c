struct Item {
    int f0;
    int id;
};
struct Group {
    int f0;
    struct Item *items;
    int count;
};
struct Table {
    int f0;
    int count;
    struct Group **groups;
};
struct Obj {
    int flags;
    int f4;
    int f8;
    void *fC;
    void *f10;
};
void func_088FDAAC(void *);
void func_088FDE40(void *, int);
void func_088FDAB8(void *);
void func_088FB404(void *);
void func_088FB4EC(void *, struct Item *);
void func_088FB654(void *, int, int, int, unsigned char, float);
void func_088F8C98(void *, void *, int, float);
int func_088F83BC(struct Obj *s, struct Table *tbl, int idx, int id, int unused4, int flag5, float f12) {
    struct Item *found = 0;
    int ret;
    int i, end;
    if (!s || !tbl) return 0;
    ret = 1;
    if (idx == -1) {
        i = 0;
        end = tbl->count;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        struct Group *g = tbl->groups[i];
        if (g) {
            int j;
            for (j = 0; j < g->count; j++) {
                struct Item *p = &g->items[j];
                if (p->id == id) {
                    found = p;
                    i = end;
                    break;
                }
            }
        }
    }
    if (found) {
        if (i == 2 || i == 3 || flag5) {
            func_088FDAAC(s->f10);
            func_088FDE40(s->f10, 0xD);
        } else {
            func_088FDAB8(s->f10);
            func_088FDE40(s->f10, -1);
        }
        func_088FB404(s->f10);
        func_088FB4EC(s->f10, found);
        func_088FB654(s->f10, 0, 0, s->flags & 1, (s->flags & 4) != 0, f12);
        if (s->fC) goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    func_088F8C98(s->fC, s->f10, id, f12);
do_clear:
    s->flags &= ~2;
    return ret;
}
