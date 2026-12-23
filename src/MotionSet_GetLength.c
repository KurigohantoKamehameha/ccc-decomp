typedef struct Item { int pad; int id; } Item;
typedef struct Grp { int pad; Item *items; int n; } Grp;
typedef struct Obj { int pad; int n; Grp **grp; } Obj;
float Motion_GetLength(Item *);
float MotionSet_GetLength(Obj *o, int idx, int id)
{
    Item *found = 0;
    int i, j, end;
    if (idx == -1) {
        i = 0;
        end = o->n;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        Grp *g = o->grp[i];
        if (g == 0) continue;
        for (j = 0; j < g->n; j++) {
            Item *it = &g->items[j];
            if (it->id == id) {
                found = it;
                break;
            }
        }
    }
    if (found == 0) goto none;
    return Motion_GetLength(found);
none:
    return 0.0f;
}
