#include "game/layout.h"
#include "game/save.h"

extern "C" {
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int a, b; unsigned char c; Uc d; };
struct Menu { char p[0x48]; char *saveTask; };
struct S { char p[0x50]; char lay[0x60], indicator[0x60], fade[0x30]; char text[0xC]; char seq[0x10]; int state; Req req; char q[4]; char dialog[0x104]; int dialogChoice; char r[0x28]; int mode, f2A4, entryCount; void (*finishCallback)(void); int resumeArea, resumeEntry; unsigned char finished, f2B9; };
extern const char SaveMenu_UpdateClose_method[1], SaveMenu_Unload_method[1]; extern Menu *g_SystemDialog; extern void *g_Sound; extern int g_LayoutHidden;
void SaveMenu_SetParam(void *, const Req *); void SaveMenu_MoveCursorPart(S *); void SaveMenu_SetPhase(void *, int); int MenuInput_IsCirclePressed(int); int MenuInput_IsCrossPressed(int); int SaveMenu_CanSaveHere(S *); void SaveData_SetIsClearData(unsigned char); int SaveMenu_GetDecideMotion(S *); void Layout_PlayMotion(void *, int, int, int); void Save_SetResumePoint(int, int, int); void SaveDialogTask_Request(void *, int); void Se_Play(int); void SaveMenu_SetState(void *, const char *, int); int MenuInput_SelectUpDownWrap(int *, int, int); int SystemDialog_IsBusy(Menu *); int Layout_IsMotionStopAt(void *, int); int SaveDialog_GetMode(void *, int); void ScreenFx_StartFade(int, int, int, int); void Sound_FadeOutStreams(void *, int); int Layout_IsMotionStop(void *); int ScreenFx_IsFadeDone(void); void Sound_StopStream(void *); void MainMenu_ResetAndReleaseEquip(void); void Save_LoadFromDialog(void); void Field_RequestArea(int, int); int MainMenu_IsSaveFinished(void); void GameState_SetLoadFlag(void); void GameState_SetTitleFlag(void); const char *Chunk_Find(void *, int); void PopupDialog_SetText(void *, const char *, int); int PopupDialog_IsOpen(void *); int Layout_GetLayer(void *); void *GameFlow_Get(void); void GameFlow_RequestNext(void *); int OptionMenu_Open(int); void Layout_SetFlags(void *, int); void Layout_ClearFlags(void *, int); int OptionMenu_IsReady(void); void OptionMenu_Start(void); int OptionMenu_IsDone(void); void Layout_ResetParts(void *);
}
inline void Play(S *s, int m, int k) { Layout_PlayMotion(s->lay, m, 1, k); }
inline int Test(S *s, int m) { return Layout_IsMotionStopAt(s->lay, m); }
extern "C" void SaveMenu_UpdateMain(S *menu)
{
    switch (menu->state) {
    case 0: {
        Req r = menu->req;
        r.c = 1;
        SaveMenu_SetParam(menu->seq, &r);
        SaveMenu_MoveCursorPart(menu);
        SaveMenu_SetPhase(menu->seq, 1);
        break;
    }
    case 1: {
        Req r = menu->req;
        if (MenuInput_IsCirclePressed(-1)) {
            switch (r.a) {
            case 0:
                if (SaveMenu_CanSaveHere(menu)) {
                    SaveMenu_SetPhase(menu->seq, 2);
                    int m = 1;
                    if (menu->mode == 2) m = 0;
                    else if (menu->mode == 3) { m = 2; SaveData_SetIsClearData(1); }
                    Layout_PlayMotion(menu->lay, SaveMenu_GetDecideMotion(menu), 1, 0);
                    Save_SetResumePoint(m, menu->resumeArea, menu->resumeEntry);
                    SaveDialogTask_Request(g_SystemDialog->saveTask, 0);
                    SaveData_SetIsClearData(0);
                    Se_Play(3);
                } else {
                    Se_Play(7);
                }
                break;
            case 1:
                Play(menu, SaveMenu_GetDecideMotion(menu), 0);
                SaveMenu_SetPhase(menu->seq, 4);
                SaveDialogTask_Request(g_SystemDialog->saveTask, 1);
                Se_Play(3);
                break;
            case 2:
                Play(menu, SaveMenu_GetDecideMotion(menu), 0);
                SaveMenu_SetPhase(menu->seq, 8);
                SaveDialogTask_Request(g_SystemDialog->saveTask, 2);
                Se_Play(3);
                break;
            case 3:
                SaveMenu_SetPhase(menu->seq, 14);
                Se_Play(3);
                break;
            case 4:
                SaveMenu_SetPhase(menu->seq, 10);
                Se_Play(3);
                break;
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            r.c = 0;
            SaveMenu_SetState(menu->seq, SaveMenu_UpdateClose_method, 0);
            Se_Play(5);
        } else {
            int old = r.a;
            int k = MenuInput_SelectUpDownWrap(&r.a, menu->entryCount, 0);
            if (old != r.a) {
                if (k == 1) Layout_PlayMotion(menu->lay, 2, 1, 0);
                else if (k == 2) Layout_PlayMotion(menu->lay, 1, 1, 0);
            }
        }
        SaveMenu_SetParam(menu->seq, &r);
        SaveMenu_MoveCursorPart(menu);
        break;
    }
    case 2:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            Play(menu, SaveMenu_GetDecideMotion(menu), 1);
            SaveMenu_SetPhase(menu->seq, 3);
        }
        break;
    case 3:
        if (Test(menu, SaveMenu_GetDecideMotion(menu)) == 1) SaveMenu_SetPhase(menu->seq, 1);
        break;
    case 4:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            if (!SaveDialog_GetMode(g_SystemDialog->saveTask + 0x48, 0)) {
                ScreenFx_StartFade(0, 0xFF000000, 0x10, 0);
                Sound_FadeOutStreams(g_Sound, 0x10);
                SaveMenu_SetPhase(menu->seq, 6);
            } else {
                Play(menu, SaveMenu_GetDecideMotion(menu), 1);
                SaveMenu_SetPhase(menu->seq, 5);
            }
        }
        break;
    case 5:
        if (Layout_IsMotionStop(menu->lay)) SaveMenu_SetPhase(menu->seq, 1);
        break;
    case 6:
        if (ScreenFx_IsFadeDone()) {
            Sound_StopStream(g_Sound);
            MainMenu_ResetAndReleaseEquip();
            Save_LoadFromDialog();
            Field_RequestArea(g_GameState.nextArea, g_GameState.entryPoint);
            SaveMenu_SetPhase(menu->seq, 7);
        }
        break;
    case 7: {
        bool ok = false;
        if (menu->mode == 4) {
            ok = true;
            menu->f2B9 = 0;
        } else if (!MainMenu_IsSaveFinished()) {
            ok = true;
        }
        if (ok == true) {
            menu->finishCallback = GameState_SetLoadFlag;
            SaveMenu_SetState(menu->seq, SaveMenu_Unload_method, 0);
        }
        break;
    }
    case 8:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            Play(menu, SaveMenu_GetDecideMotion(menu), 1);
            SaveMenu_SetPhase(menu->seq, 9);
        }
        break;
    case 9:
        if (Layout_IsMotionStop(menu->lay)) SaveMenu_SetPhase(menu->seq, 1);
        break;
    case 10:
        PopupDialog_SetText(menu->dialog, Chunk_Find(menu->text, 11), 0);
        SaveMenu_SetPhase(menu->seq, 11);
        break;
    case 11:
        if (!PopupDialog_IsOpen(menu->dialog)) {
            if (menu->dialogChoice == 0) SaveMenu_SetPhase(menu->seq, 12);
            else if (menu->dialogChoice == 1) SaveMenu_SetPhase(menu->seq, 1);
        }
        break;
    case 12:
        menu->f2B9 = 0;
        ScreenFx_StartFade(0, 0xFF000000, 0x10, Layout_GetLayer(menu->lay));
        Sound_FadeOutStreams(g_Sound, 0x10);
        SaveMenu_SetPhase(menu->seq, 13);
        break;
    case 13:
        if (ScreenFx_IsFadeDone()) {
            Sound_StopStream(g_Sound);
            MainMenu_ResetAndReleaseEquip();
            GameFlow_RequestNext(GameFlow_Get());
            bool ok = false;
            if (menu->mode == 4) ok = true;
            else if (!MainMenu_IsSaveFinished()) ok = true;
            if (ok == true) {
                menu->finishCallback = GameState_SetTitleFlag;
                SaveMenu_SetState(menu->seq, SaveMenu_Unload_method, 0);
            }
        }
        break;
    case 14:
        if (OptionMenu_Open(Layout_GetLayer(menu->lay)) == 1) {
            Layout_SetFlags(menu->indicator, g_LayoutHidden);
            Layout_PlayMotion(menu->lay, 3, 1, 0);
            SaveMenu_SetPhase(menu->seq, 15);
        } else {
            SaveMenu_SetPhase(menu->seq, 1);
        }
        break;
    case 15:
        if (OptionMenu_IsReady() == 1 && Layout_IsMotionStop(menu->lay)) {
            OptionMenu_Start();
            SaveMenu_SetPhase(menu->seq, 16);
        }
        break;
    case 16:
        if (OptionMenu_IsDone() == 1) SaveMenu_SetPhase(menu->seq, 17);
        break;
    case 17:
        Layout_ResetParts(menu->lay);
        Layout_PlayMotion(menu->lay, 0, 1, 0);
        SaveMenu_SetPhase(menu->seq, 18);
        break;
    case 18:
        if (Layout_IsMotionStop(menu->lay)) {
            Layout_ClearFlags(menu->indicator, g_LayoutHidden);
            SaveMenu_SetPhase(menu->seq, 1);
        }
        break;
    case 19:
        if (Layout_IsMotionStop(menu->lay) == 1) SaveMenu_SetState(menu->seq, SaveMenu_Unload_method, 0);
        break;
    }
}
