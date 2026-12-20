extern "C" {

typedef struct {
    char pad00[0x44];
    void *f44;
    char pad48[0x8C];
    void *fD4;
    char padD8[0x8];
} ScriptSlot;
typedef struct {
    char pad00[0x1E0];
} RenderTask;
typedef struct {
    char pad00[0x48];
    int f48;
} Sub154;
typedef struct {
    char pad00[0x48];
    unsigned int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    char pad5C[0x24];
    int f80;
    int f84;
    int f88;
    char pad8C[0x38];
    void *fC4;
    int fC8;
    void *fCC;
    char padD0[0x28];
    int fF8;
    ScriptSlot *fFC;
    int f100;
    int f104;
    RenderTask *f108;
    char pad10C[0x48];
    Sub154 *f154;
    char pad158[0x70];
    int f1C8;
} Scene;
typedef struct {
    int f00;
    unsigned int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    char pad24[0x10];
    int f34;
    int f38;
    int f3C;
} GameState;
typedef struct {
    char pad00[0x64];
    int f64;
    char pad68[0xC5E];
    short fCC6;
} Save;
extern GameState g_GameState;
extern Save g_Save;
extern char D_08A20388[1];
extern char D_08A203A0[1];
extern void func_0895644C(void);
extern int sprintf(char *, const char *, ...);
extern void func_088E4284(const char *, char *);
extern void func_088E430C(const char *, char *);
extern int atoi(const char *);
extern void GameState_Set(int);
extern void func_0893CB6C(void);
extern void func_088EDE0C(int);
extern void func_088240A4(int);
extern void func_08824074(void);
extern void func_08824088(void);
extern void Script_LoadFile(void *, const char *);
extern void Script_Init(void);
extern void *__vec_new(void *, int, int, void *);
extern void *Mem_NewArray(int);
extern void *memset(void *, int, unsigned int);
extern void RenderTask_Clear(RenderTask *);
extern void func_08961414(int);
extern int Script_RunAt(void *, int);
extern void Field_LoadMapTextures(int);
extern int func_0896AEDC(int);
extern void func_08806A20(void);
extern void func_08966C7C(void);
extern void Hunting_LoadAssets(void);
extern void DungeonMenu_Open(void);
extern void DungeonDamage_Open(void);
extern void TexBank_Load(const char *, int, int);
extern void func_0895BA58(void);
extern void func_0895C1AC(int);
extern int func_0896A8E8(int);
void FieldScene_Load(Scene *s, int id) {
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    char buf3[0x10];
    int i;
    s->f48 = 0;
    s->f54 = 0;
    s->f58 = 0;
    func_0895644C();
    sprintf(buf0, D_08A20388, id);
    func_088E4284(buf0, buf2);
    func_088E430C(buf2, buf3);
    g_GameState.f1C = atoi(buf3);
    g_GameState.f20 = 0;
    g_GameState.f14 = id;
    g_Save.f64 = id;
    GameState_Set(0);
    g_GameState.f34 = 0;
    g_GameState.f38 = 0xA4;
    g_GameState.f3C = 1;
    func_0893CB6C();
    func_088EDE0C(4);
    g_GameState.f04 &= 0x30800;
    g_GameState.f04 |= 0x10;
    func_088E4284(buf0, buf1);
    func_088240A4(g_Save.fCC6);
    func_08824074();
    func_08824088();
    Script_LoadFile(&s->f80, buf0);
    s->fF8 = 0x20;
    s->fFC = (ScriptSlot *)__vec_new(0, s->fF8, 0xE0, (void *)Script_Init);
    for (int i = 0; i < s->fF8; i++) {
        s->fFC[i].fD4 = &s->f80;
        s->fFC[i].f44 = s->fC4;
    }
    s->fC8 = 0x40;
    s->fCC = Mem_NewArray(s->f154->f48 * 4);
    memset(s->fCC, 0, s->fC8 * 4);
    s->f104 = 0x54;
    s->f108 = (RenderTask *)__vec_new(0, s->f104, 0x1E0, 0);
    for (int i = 0; i < s->f104; i++) {
        RenderTask_Clear(&s->f108[i]);
    }
    func_08961414(id);
    s->f88 = Script_RunAt(&s->f80, s->f88);
    Field_LoadMapTextures(id);
    if (g_GameState.f04 & 0x40) {
        if (!func_0896AEDC(g_GameState.f1C)) {
            s->f48 |= 0x100;
        }
        func_08806A20();
        func_08966C7C();
    }
    if (g_GameState.f04 & 0x40) {
        Hunting_LoadAssets();
        DungeonMenu_Open();
        DungeonDamage_Open();
        TexBank_Load(D_08A203A0, 0x109, 0);
    }
    func_0895BA58();
    func_0895C1AC(0);
    s->f1C8 = func_0896A8E8(g_GameState.f1C);
}

}
