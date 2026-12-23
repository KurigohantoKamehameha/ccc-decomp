typedef struct O { char p[0xE8]; int id; char pEC[0x34]; char name[1]; } O;
typedef struct N { O *obj; struct N *next; } N;
extern char *g_FieldObjLists[4];
int strcmp(const char *, const char *);
O *FieldObj_FindByName(const char *name, int id)
{
    char **w;
    int i;
    N *n;
    O *o;

    i = 0;
    w = g_FieldObjLists;
    do {
        n = ((N *)(*w + 0x230))->next;
        if (n != (N *)(*w + 0x230)) {
            do {
                o = n->obj;
                n = n->next;
                if (strcmp(o->name, name) == 0 && o->id == id)
                    return o;
            } while (n != (N *)(*w + 0x230));
        }
        i++;
        w++;
    } while (i < 4);
    return 0;
}
