#include "game/script.h"
#include "game/render_task.h"
#include "game/script_state.h"
#include "game/game_flags.h"
extern "C" {

typedef struct Scene
{
    char pad00[0x48];
    unsigned int flags;
    int state;
    int areaId;
    int pointTable;
    int pointNames;
    char pad5C[0x24];
    int script;
    int speed;
    int pc;
    char pad8C[0x38];
    void *base;
    int varCount;
    void *vars;
    char padD0[0x28];
    int subCount;
    Script *subs;
    int f100;
    int taskCount;
    RenderTask *tasks;
    char pad10C[0x48];
    Script *parentScript;
    char pad158[0x70];
    int battleArea;
} Scene;

typedef struct GameState
{
    int pauseMode;
    unsigned int flags;
    int nextArea;
    int f0C;
    int entryPoint;
    int fieldId;
    int startArea;
    int area;
    int f20;
    char pad24[0x10];
    int screenParams[3];
} GameState;

typedef struct Save
{
    char pad00[0x64];
    int checkpointArea;
    char pad68[0xC5E];
    short servantLevel;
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

void FieldScene_Load(Scene *s, int id)
{
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    char buf3[0x10];
    int i;
    s->flags = 0;
    s->pointTable = 0;
    s->pointNames = 0;
    EffectSystem_Open();
    sprintf(buf0, D_08A20388, id);
    Path_GetDir(buf0, buf2);
    Path_GetFileName(buf2, buf3);
    g_GameState.area = atoi(buf3);
    g_GameState.f20 = 0;
    g_GameState.fieldId = id;
    g_Save.checkpointArea = id;
    GameState_Set(0);
    g_GameState.screenParams[0] = 0;
    g_GameState.screenParams[1] = 0xA4;
    g_GameState.screenParams[2] = 1;
    ScreenFilter_Clear();
    PrimFilter_ClearFlags(4);
    g_GameState.flags &= 0x30800;
    g_GameState.flags |= GAME_FIELD_ACTIVE;
    Path_GetDir(buf0, buf1);
    Save_RecalcParams(g_Save.servantLevel);
    Save_FillMasterMp();
    Save_FillServantHpMp();
    Script_LoadFile((Script *)&s->script, buf0);
    s->subCount = 0x20;
    s->subs = (Script *)__vec_new(0, s->subCount, 0xE0, (void *)Script_Init);
    for (int i = 0; i < s->subCount; i++) {
        s->subs[i].owner = (Script *)&s->script;
        s->subs[i].base = (char *)s->base;
    }
    s->varCount = 0x40;
    s->vars = Mem_NewArray(s->parentScript->varCount * 4);
    memset(s->vars, 0, s->varCount * 4);
    s->taskCount = 0x54;
    s->tasks = (RenderTask *)__vec_new(0, s->taskCount, 0x1E0, 0);
    for (int i = 0; i < s->taskCount; i++) {
        RenderTask_Clear(&s->tasks[i]);
    }
    BgField_Open(id);
    s->pc = (int)Script_RunAt((Script *)&s->script, (int *)s->pc);
    Field_LoadMapTextures(id);
    if (g_GameState.flags & GAME_DUNGEON) {
        if (!Area_GetStartFloor(g_GameState.area)) {
            s->flags |= 0x100;
        }
        Field_ResetSceneFlags();
        FieldStatus_Init();
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        Hunting_LoadAssets();
        DungeonMenu_Open();
        DungeonDamage_Open();
        TexBank_Load(D_08A203A0, 0x109, 0);
    }
    FieldTrigger_Init();
    ScreenFx_SaveOrRestore(0);
    s->battleArea = Area_GetBattleArea(g_GameState.area);
}
}
