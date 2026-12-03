extern "C" {
typedef struct Rec { unsigned int flat[0xA0 * 2]; char p[0xC80 - 0x500]; } Rec;
typedef struct Save { char p[0xF1C]; Rec rec[1]; } Save;
typedef struct G2 { int a; unsigned int f; char p8[0x1C - 8]; int area; } G2;
extern G2 g_GameState;
extern int func_0896AF14(int);
extern int Flag_Get(int);

int func_08805EC8(int id)
{
    if (g_GameState.area != 0x6E) id = func_0896AF14(g_GameState.area) * 10 + id + 0x12D6;
    else id += 0x13EA;
    return Flag_Get(id);
}

}
