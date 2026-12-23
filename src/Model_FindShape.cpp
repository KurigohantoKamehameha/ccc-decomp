extern "C" {
typedef struct Ent { char name[0x3C]; } Ent;
typedef struct Tbl { char p[0x10]; int n; Ent *e; } Tbl;
typedef struct O { int f0; Tbl *t; } O;
extern int strcmp(const char *, const char *);
int Model_FindShape(O *o, const char *name)
{
    int r = -1;
    int i;
    if (o->t && o->t->e) {
        for (i = 0; i < o->t->n; i++) {
            if (strcmp(o->t->e[i].name, name) == 0) {
                r = i;
                break;
            }
        }
    }
    return r;
}

}
