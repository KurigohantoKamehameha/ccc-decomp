typedef struct G2 { int a; unsigned int f; } G2;
extern G2 g_GameState;
extern int func_08805724(void);
extern int Field_HasFlag(unsigned int);
extern int func_08821E98(void);
extern void func_089682AC(unsigned int);
int func_08806D18(void)
{
    int r = 0;
    if (func_08805724()) return 0;
    if (g_GameState.a) return 0;
    if (Field_HasFlag(0x400) || Field_HasFlag(0x40000)) r = 1;
    if (func_08821E98()) {
        func_089682AC(0x4000);
        r = 1;
    }
    return r;
}
