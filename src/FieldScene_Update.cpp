#include "game/script.h"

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

struct Gs {
    int mode;
    unsigned int flags;
};

struct Actor {
    char p0[0x40];
    int f40;
};

struct Field {
    char p0[0x48];
    int f48;
    int state;
    int level;
    char p54[0x14];
    int f68;
    char p6C[0x14];
    char script[0xE0];
    char f160[0x94];
    int f1F4;
    bool Is80() const { return (f48 & 0x80) != 0; }
};

extern Pad g_Pad;
extern Gs g_GameState;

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
Actor *Actor_FindByKind(int);
int Flag_Get(int);
void Field_HideObjective(void);
void func_0889AB20(int, int, int);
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
void *func_088939A8(void);
void func_08893A0C(void *);
void func_0884C75C(void *);
void FieldScene_SetEnabled(Field *, int, int);
void func_08967CB0(Field *);
void RenderTask_UpdateAll(void *);
void FieldStatus_Update(void);
void FieldScene_Unload(Field *);
void Field_ReleaseSubMapPak(void);
void BgField_ReleaseMapPak(void);
void Field_ReleaseLevelIfChanged(void);
void Field_ReleaseResidentIfChanged(void);

void FieldScene_Update(Field *s) {
    switch (s->state) {
    case 0:
        break;
    case 1: {
        int n = 3;
        if (Field_RequestResidentPak(s->level)) n = 2;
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
        if (Field_RequestLevelPak(s->level)) n = 4;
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
        BgField_RequestMapPak(s->level);
        Field_RequestSubMapPak(s->level, -1, -1);
        s->state = 6;
        break;
    case 6:
        if (Field_IsMapPakReady() && Field_IsSubMapPakReady()) {
            FieldScene_Load(s, s->level);
            s->state = 7;
        }
        break;
    case 7:
        BgField_UpdateCurrent();
        FieldEffect_RemoveFinished();
        if (!Event_IsActive()) {
            if (ScreenFx_IsFadeDone() && ScreenFx_IsFieldFadeDone() && g_GameState.mode == 0 && !Event_Get()) {
                Field_UpdateObjectiveTimer();
                if (!(g_GameState.flags & 2) && g_Pad.A()) {
                    if (!(s->f48 & 1)) return;
                    if (!(g_GameState.flags & 0x4000)) {
                        Actor *a = Actor_FindByKind(0);
                        if (a && !(a->f40 & 2)) {
                            if (Flag_Get(0x1E)) {
                                Field_HideObjective();
                                func_0889AB20(4, -1, -1);
                            } else if (!Flag_Get(0x3A)) {
                                Field_HideObjective();
                                MainMenu_RequestEquip(MainMenu_GetInstance());
                                GameState_Set(1);
                            }
                        }
                    }
                } else if (!(g_GameState.flags & 2) && g_Pad.B()) {
                    if (!(s->f48 & 1)) return;
                    if (g_GameState.flags & 0x40) {
                        if (!Flag_Get(0x44)) {
                            Field_HideObjective();
                            if (!(g_GameState.flags & 0x8000)) {
                                Actor *a = Actor_FindByKind(0);
                                if (a && !(a->f40 & 2) && DungeonMenu_Show()) GameState_Set(1);
                            }
                        }
                    } else if (!Flag_Get(0x40)) {
                        Field_HideObjective();
                        if (Select_Show()) GameState_Set(1);
                    }
                } else if (!(g_GameState.flags & 2) && g_Pad.C()) {
                    if (!(s->f48 & 1)) return;
                    Field_ShowObjective();
                }
            }
        } else {
            if (g_GameState.mode) return;
            if (g_Pad.B() & !s->Is80()) {
                unsigned int f = g_GameState.flags;
                if (!(f & 0x100000) && !(f & 0x40200)) Backlog_OpenCurrent();
            }
        }
        {
            unsigned int f = g_GameState.flags;
            if (f & 4) {
                int v;
                g_GameState.mode = 0;
                g_GameState.flags = f & ~4;
                v = 0;
                if (s->f68 == 2 || s->f68 == 3) v = 0x20000000;
                FieldObj_DeleteByFlags(v);
                DungeonHud_ClearLog();
                func_08893A0C(func_088939A8());
                func_0884C75C(s->f160);
                FieldScene_SetEnabled(s, 0, 1);
                return;
            }
            if (!(s->f48 & 0x80) && !(f & 0x20000000)) {
                func_08967CB0(s);
                if (!Event_Get()) {
                    if (g_GameState.mode == 0) Script_Update((Script *)s->script, 0);
                    RenderTask_UpdateAll(s->script);
                }
            }
        }
        MainMenu_UpdateDigits(MainMenu_GetInstance());
        if (g_GameState.mode == 0 && !Event_IsActive()) FieldStatus_Update();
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
            s->f1F4 = 0;
        }
        break;
    }
    if (Event_Get()) Event_Update(Event_Get());
}
}
