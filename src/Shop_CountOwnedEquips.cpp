struct Shop;
extern "C" {
struct R {
    int a, b, c, d;
    int e[3];
};

struct G {
    char p[0xC];
    struct R *list;
    int n;
};
extern struct G g_ShopFiles;
int Shop_IsEntryAvailable(int, int);
void *Equip_Find(int, int);

int Shop_CountOwnedEquips(Shop *shop)
{
    struct R *list = g_ShopFiles.list;
    int n = g_ShopFiles.n;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable((int)shop, i) && Equip_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}
}
