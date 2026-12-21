typedef struct { int kind, id; char p[0x14]; } E;
typedef struct { char p[0xC]; E *list; int count; } L;
extern L D_08B65598;
extern int func_088A6CDC(int, int);
extern void *Equip_Find(int, int);
void *func_088A6C00(int cat, int n)
{
    int count = D_08B65598.count;
    E *e = D_08B65598.list;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (func_088A6CDC(cat, i)) {
            void *r = Equip_Find(e[i].kind, e[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}
