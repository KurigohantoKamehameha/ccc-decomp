#include "game/script.h"
#include "game/render_task.h"
extern "C" {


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
    Script *fFC;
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
extern void EffectSystem_Open(void);
extern int sprintf(char *, const char *, ...);
extern void Path_GetDir(const char *, char *);
extern void Path_GetFileName(const char *, char *);
extern int atoi(const char *);
extern void GameState_Set(int);
extern void ScreenFilter_Clear(void);
extern void PrimFilter_ClearFlags(int);
extern void Save_RecalcParams(int);
extern void Save_FillMasterMp(void);
extern void Save_FillServantHpMp(void);
extern void *__vec_new(void *, int, int, void *);
extern void *Mem_NewArray(int);
extern void *memset(void *, int, unsigned int);
extern void RenderTask_Clear(RenderTask *);
extern void BgField_Open(int);
extern void Field_LoadMapTextures(int);
extern int Area_GetStartFloor(int);
extern void Field_ResetSceneFlags(void);
extern void FieldStatus_Init(void);
extern void Hunting_LoadAssets(void);
extern void DungeonMenu_Open(void);
extern void DungeonDamage_Open(void);
extern void TexBank_Load(const char *, int, int);
extern void FieldTrigger_Init(void);
extern void ScreenFx_SaveOrRestore(int);
extern int Area_GetBattleArea(int);
void FieldScene_Load(Scene *s, int id) {
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    char buf3[0x10];
    int i;
    s->f48 = 0;
    s->f54 = 0;
    s->f58 = 0;
    EffectSystem_Open();
    sprintf(buf0, D_08A20388, id);
    Path_GetDir(buf0, buf2);
    Path_GetFileName(buf2, buf3);
    g_GameState.f1C = atoi(buf3);
    g_GameState.f20 = 0;
    g_GameState.f14 = id;
    g_Save.f64 = id;
    GameState_Set(0);
    g_GameState.f34 = 0;
    g_GameState.f38 = 0xA4;
    g_GameState.f3C = 1;
    ScreenFilter_Clear();
    PrimFilter_ClearFlags(4);
    g_GameState.f04 &= 0x30800;
    g_GameState.f04 |= 0x10;
    Path_GetDir(buf0, buf1);
    Save_RecalcParams(g_Save.fCC6);
    Save_FillMasterMp();
    Save_FillServantHpMp();
    Script_LoadFile((Script *)&s->f80, buf0);
    s->fF8 = 0x20;
    s->fFC = (Script *)__vec_new(0, s->fF8, 0xE0, (void *)Script_Init);
    for (int i = 0; i < s->fF8; i++) {
        s->fFC[i].owner = (Script *)&s->f80;
        s->fFC[i].base = (char *)s->fC4;
    }
    s->fC8 = 0x40;
    s->fCC = Mem_NewArray(s->f154->f48 * 4);
    memset(s->fCC, 0, s->fC8 * 4);
    s->f104 = 0x54;
    s->f108 = (RenderTask *)__vec_new(0, s->f104, 0x1E0, 0);
    for (int i = 0; i < s->f104; i++) {
        RenderTask_Clear(&s->f108[i]);
    }
    BgField_Open(id);
    s->f88 = (int)Script_RunAt((Script *)&s->f80, (int *)s->f88);
    Field_LoadMapTextures(id);
    if (g_GameState.f04 & 0x40) {
        if (!Area_GetStartFloor(g_GameState.f1C)) {
            s->f48 |= 0x100;
        }
        Field_ResetSceneFlags();
        FieldStatus_Init();
    }
    if (g_GameState.f04 & 0x40) {
        Hunting_LoadAssets();
        DungeonMenu_Open();
        DungeonDamage_Open();
        TexBank_Load(D_08A203A0, 0x109, 0);
    }
    FieldTrigger_Init();
    ScreenFx_SaveOrRestore(0);
    s->f1C8 = Area_GetBattleArea(g_GameState.f1C);
}

}
