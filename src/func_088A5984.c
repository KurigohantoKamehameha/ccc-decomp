typedef struct G2 { int a; unsigned int f; } G2;
typedef struct M { char p[0x34]; unsigned char b; } M;
extern G2 g_GameState;
extern M *D_08A28F48;
extern void func_089686DC(int);
void func_088A5984(void)
{
    if (D_08A28F48) {
        D_08A28F48->b = 1;
        D_08A28F48 = 0;
    }
    func_089686DC(0);
    g_GameState.f &= ~0x100000;
}
