struct R { int a, b, c, d; int e[3]; };
struct G { char p[0xC]; struct R *list; int n; };
extern struct G D_08B65598;
int Shop_IsEntryAvailable(int, int); void *Equip_Find(int, int);
int Shop_CountOwnedEquips(int a)
{
    struct R *list = D_08B65598.list; int n = D_08B65598.n;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(a, i) && Equip_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}
