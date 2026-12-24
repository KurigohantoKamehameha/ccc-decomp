struct ItemParam;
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
void *Item_Find(int, int);

int Shop_IsItemEntryKind2(Shop *shop, ItemParam *item)
{
    struct R *list = g_ShopFiles.list;
    int n = g_ShopFiles.n;
    int i;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable((int)shop, i)) {
            struct R *r = &list[i];
            if (Item_Find(r->a, r->b) == item)
                return r->d == 2;
        }
    }
    return 0;
}
}
