extern "C" {
typedef struct {
    int kind, id;
    char p[0x14];
} E;

typedef struct {
    char p[0xC];
    E *list;
    int count;
} L;

extern L g_ShopFiles;
extern int Shop_IsEntryAvailable(int, int);
extern void *Equip_Find(int, int);

void *Shop_GetEquipAt(int cat, int n)
{
    int count = g_ShopFiles.count;
    E *e = g_ShopFiles.list;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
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
}
