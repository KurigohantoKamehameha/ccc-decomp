typedef struct ShopSt { int a, b, c, d, e; } ShopSt;
extern ShopSt D_08B65598;
extern char D_089BA4E0[1];
extern void Pak_Request(const char *, int, int, int, int);
int Shop_RequestPack(void)
{
    D_08B65598.a = 0;
    D_08B65598.b = 0;
    D_08B65598.c = 0;
    D_08B65598.d = 0;
    D_08B65598.e = 0;
    Pak_Request(D_089BA4E0, 0, -1, 0, 0);
    return 1;
}
