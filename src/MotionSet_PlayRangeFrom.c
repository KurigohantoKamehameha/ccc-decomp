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
void Model_SetRootMode(void *, int);
void func_088FDAB8(void *);
void Model_ClearMotions(void *);
void Model_AddMotion(void *, struct Item *);
void Model_PlayMotionRange(void *, int, int, unsigned char, unsigned char, float, float, float, float);
void UvAnimPak_Play(void *, void *, int, float);
int MotionSet_PlayRangeFrom(struct Obj *s, struct Table *tbl, int idx, int id, int unused4, int flag5, int flag6, float f12, float f13, float f14, float f15) {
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
        if (i == 2 || i == 3 || flag6) {
            func_088FDAAC(s->f10);
            Model_SetRootMode(s->f10, 0xD);
        } else {
            func_088FDAB8(s->f10);
            Model_SetRootMode(s->f10, -1);
        }
        Model_ClearMotions(s->f10);
        Model_AddMotion(s->f10, found);
        Model_PlayMotionRange(s->f10, 1, id, flag5 != 0, (s->flags & 4) != 0, f12, f13, f14, f15);
        if (s->fC) goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    UvAnimPak_Play(s->fC, s->f10, id, f12);
do_clear:
    s->flags &= ~2;
    return ret;
}
