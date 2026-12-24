struct S1 {
    char pad0[0x7C];
    int f7C;
};

struct S2 {
    char pad0[0x4];
    int f4;
    int f8;
};

extern "C" S1 g_Save;
extern "C" S2 g_GameState;

extern "C" void func_08806800(int p0)
{
    g_Save.f7C = p0;
    g_GameState.f8 = -1;
    g_GameState.f4 = (g_GameState.f4 | 0x200);
}
