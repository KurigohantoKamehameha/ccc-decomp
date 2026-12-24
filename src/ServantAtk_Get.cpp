extern "C" {
typedef struct AtkEnt {
    char b[0x3A];
} AtkEnt;

extern AtkEnt *g_ServantAtkTbl;
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);

int ServantAtk_Get(void *out, int id)
{
    if (id < 0x28 || id >= 0x96) {
        memset(out, 0, sizeof(AtkEnt));
        return 0;
    }
    id -= 0x28;
    memcpy(out, &g_ServantAtkTbl[id], sizeof(AtkEnt));
    return 1;
}
}
