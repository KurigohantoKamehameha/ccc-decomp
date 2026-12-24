#include "game/save.h"
#include "game/script.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
extern "C" {
struct Pad {
    char p0[0x14];
    int f14;
    char p18[0x34];
    int f4C;
    char p50[0x14];
    int f64;

    bool A() const { return f4C == 0; }

    bool B() const { return f64 == 0; }

    bool C() const { return f14 == 0; }
};

struct Field {
    char p0[0x48];
    int flags;
    int state;
    int areaId;
    char p54[0x14];
    int enemyKind;
    char p6C[0x14];
    char script[0xE0];
    char battleParam[0x94];
    int fadeOutFrames;

    bool Is80() const { return (flags & 0x80) != 0; }
};

extern Pad g_Pad;
extern GameState g_GameState;

int Field_RequestResidentPak(int);
int Field_IsResidentPakReady(void);
void Field_LoadResident(void);
int Field_RequestLevelPak(int);
int Field_IsLevelPakReady(void);
void Field_LoadLevelData(void);
void BgField_RequestMapPak(int);
void Field_RequestSubMapPak(int, int, int);
int Field_IsMapPakReady(void);
int Field_IsSubMapPakReady(void);
void FieldScene_Load(Field *, int);
void BgField_UpdateCurrent(void);
void FieldEffect_RemoveFinished(void);
int Event_IsActive(void);
int ScreenFx_IsFadeDone(void);
int ScreenFx_IsFieldFadeDone(void);
void *Event_Get(void);
void Event_Update(void *);
void Field_UpdateObjectiveTimer(void);
int Flag_Get(int);
void Field_HideObjective(void);
void SaveMenu_Open(int, int, int);
void *MainMenu_GetInstance(void);
void MainMenu_RequestEquip(void *);
void MainMenu_UpdateDigits(void *);
void GameState_Set(int);
int DungeonMenu_Show(void);
int Select_Show(void);
void Field_ShowObjective(void);
void Backlog_OpenCurrent(void);
void FieldObj_DeleteByFlags(int);
void DungeonHud_ClearLog(void);
void *DungeonNext_Get(void);
void DungeonNext_Hide(void *);
void Battle_New(void *);
void FieldScene_SetEnabled(Field *, int, int);
void FieldScene_UpdatePadToggle(Field *);
void RenderTask_UpdateAll(void *);
void FieldStatus_Update(void);
void FieldScene_Unload(Field *);
void Field_ReleaseSubMapPak(void);
void BgField_ReleaseMapPak(void);
void Field_ReleaseLevelIfChanged(void);
void Field_ReleaseResidentIfChanged(void);

void FieldScene_Update(Field *s)
{
    switch (s->state) {
    case 0:
        break;
    case 1: {
        int n = 3;
        if (Field_RequestResidentPak(s->areaId))
            n = 2;
        s->state = n;
        break;
    }
    case 2:
        if (Field_IsResidentPakReady()) {
            Field_LoadResident();
            s->state = 3;
        }
        break;
    case 3: {
        int n = 5;
        if (Field_RequestLevelPak(s->areaId))
            n = 4;
        s->state = n;
        break;
    }
    case 4:
        if (Field_IsLevelPakReady()) {
            Field_LoadLevelData();
            s->state = 5;
        }
        break;
    case 5:
        BgField_RequestMapPak(s->areaId);
        Field_RequestSubMapPak(s->areaId, -1, -1);
        s->state = 6;
        break;
    case 6:
        if (Field_IsMapPakReady() && Field_IsSubMapPakReady()) {
            FieldScene_Load(s, s->areaId);
            s->state = 7;
        }
        break;
    case 7:
        BgField_UpdateCurrent();
        FieldEffect_RemoveFinished();
        if (!Event_IsActive()) {
            if (ScreenFx_IsFadeDone() && ScreenFx_IsFieldFadeDone() && g_GameState.pauseMode == 0 && !Event_Get()) {
                Field_UpdateObjectiveTimer();
                if (!(g_GameState.flags & GAME_BATTLE_PENDING) && g_Pad.A()) {
                    if (!(s->flags & 1))
                        return;
                    if (!(g_GameState.flags & 0x4000)) {
                        Actor *a = Actor_FindByKind(0);
                        if (a && !(a->stateFlags & 2)) {
                            if (Flag_Get(0x1E)) {
                                Field_HideObjective();
                                SaveMenu_Open(4, -1, -1);
                            } else if (!Flag_Get(0x3A)) {
                                Field_HideObjective();
                                MainMenu_RequestEquip(MainMenu_GetInstance());
                                GameState_Set(1);
                            }
                        }
                    }
                } else if (!(g_GameState.flags & GAME_BATTLE_PENDING) && g_Pad.B()) {
                    if (!(s->flags & 1))
                        return;
                    if (g_GameState.flags & GAME_DUNGEON) {
                        if (!Flag_Get(0x44)) {
                            Field_HideObjective();
                            if (!(g_GameState.flags & 0x8000)) {
                                Actor *a = Actor_FindByKind(0);
                                if (a && !(a->stateFlags & 2) && DungeonMenu_Show())
                                    GameState_Set(1);
                            }
                        }
                    } else if (!Flag_Get(0x40)) {
                        Field_HideObjective();
                        if (Select_Show())
                            GameState_Set(1);
                    }
                } else if (!(g_GameState.flags & GAME_BATTLE_PENDING) && g_Pad.C()) {
                    if (!(s->flags & 1))
                        return;
                    Field_ShowObjective();
                }
            }
        } else {
            if (g_GameState.pauseMode)
                return;
            if (g_Pad.B() & !s->Is80()) {
                unsigned int f = g_GameState.flags;
                if (!(f & 0x100000) && !(f & 0x40200))
                    Backlog_OpenCurrent();
            }
        }
        {
            unsigned int f = g_GameState.flags;
            if (f & 4) {
                int v;
                g_GameState.pauseMode = 0;
                g_GameState.flags = f & ~4;
                v = 0;
                if (s->enemyKind == 2 || s->enemyKind == 3)
                    v = 0x20000000;
                FieldObj_DeleteByFlags(v);
                DungeonHud_ClearLog();
                DungeonNext_Hide(DungeonNext_Get());
                Battle_New(s->battleParam);
                FieldScene_SetEnabled(s, 0, 1);
                return;
            }
            if (!(s->flags & 0x80) && !(f & 0x20000000)) {
                FieldScene_UpdatePadToggle(s);
                if (!Event_Get()) {
                    if (g_GameState.pauseMode == 0)
                        Script_Update((Script *)s->script, 0);
                    RenderTask_UpdateAll(s->script);
                }
            }
        }
        MainMenu_UpdateDigits(MainMenu_GetInstance());
        if (g_GameState.pauseMode == 0 && !Event_IsActive())
            FieldStatus_Update();
        break;
    case 8:
        if (!Event_Get()) {
            FieldScene_Unload(s);
            Field_ReleaseSubMapPak();
            BgField_ReleaseMapPak();
            s->state = 9;
        }
        break;
    case 9:
        Field_ReleaseLevelIfChanged();
        s->state = 10;
        break;
    case 10:
        Field_ReleaseResidentIfChanged();
        s->state = 1;
        break;
    case 11:
    case 12:
        break;
    case 13:
        BgField_UpdateCurrent();
        if (ScreenFx_IsFieldFadeDone()) {
            s->state = 8;
            s->fadeOutFrames = 0;
        }
        break;
    }
    if (Event_Get())
        Event_Update(Event_Get());
}
}
