extern "C" {
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern Save g_Save;
extern G2 g_GameState;
extern char D_089A7AE8[1], D_089A7AF0[1], D_089A7AF8[1];
extern void func_0880701C(void);
extern void func_088064D0(int);
extern void *func_08823EF8(void);
extern void ServantParam_Copy(void *, void *, int);
extern int sprintf(char *, const char *, ...);

void Save_InitNew(void)
{
    func_0880701C();
    func_088064D0(-1);
    g_Save.f8 = 1;
    g_Save.fC = 0;
    g_Save.f24 = 0x11;
    g_Save.f28 = 0;
    {
        void *p = func_08823EF8();
        ServantParam_Copy(g_Save.servant, p, -1);
    }
    sprintf(g_Save.family, D_089A7AE8);
    sprintf(g_Save.given, D_089A7AF0);
    sprintf(g_Save.nick, D_089A7AF8);
    g_GameState.f = 0;
    g_GameState.f8 = -1;
    g_GameState.fC = -1;
}

}
