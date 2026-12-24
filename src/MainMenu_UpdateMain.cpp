#include "game/layout.h"
#include "game/state_prop.h"

struct Pair {
    int a;
    float b;
};

struct St {
    char p[0x10];
    int phase;
    Pair params;
    bool saveFinished, f1D;
};

struct S {
    char p[0x120];
    char l120[0x60];
    char l180[0x30C];
    int selection, f490, moveDir, f498;
    bool equipRequested;

    bool Is(int k) const { return selection == k; }

    char q[0x17];
    St st;
};

extern "C" {
void MainMenu_DisableFieldUi(void);
void MainMenu_ResetSelection(void *);
void Layout_ResetParts(void *);
void Layout_PlayMotion(void *, int, int, int);
extern const char *g_MainMenuTriggerParts[4];
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_ClearFade(void *);
int MainMenu_CountRoundTriggers(S *);
void MainMenu_SetParam(void *, const Pair *);
void MainMenu_SetPhase(void *, int);
void Se_Play(int);
void MainMenu_ResetAndReleaseEquip(void);
int Layout_IsMotionStop(void *);
bool MenuInput_IsCirclePressed(int);
bool Flag_Get(int);
void MainMenu_SetState(void *, const MethodValue &, bool);
extern const MethodValue MainMenu_UpdateStatus_method, MainMenu_UpdateSg_method, MainMenu_UpdateEquip_method,
    MainMenu_UpdateItem_method, MainMenu_UpdateSave_method;
bool MenuInput_IsCrossPressed(int);
void Layout_StartFadeOut(void *, float, float);
int MenuInput_SelectUpDownWrap(int *, int, int);
int Layout_IsFadedOut(void *);
void MainMenu_CloseStub(void *);
void MainMenu_EnableFieldUi(void);
void GameState_Set(int);
void SgPack_Release(void);
void MainMenuPacks_Release(void);
void Equip_ReleasePack(void);
void MainMenu_UpdateLayout(void *);
}

extern "C" void MainMenu_UpdateMain(S *menu)
{
    switch (menu->st.phase) {
    case 0:
        int one = 1;
        if (menu->equipRequested == one) {
            MainMenu_DisableFieldUi();
            Pair t = menu->st.params;
            if (t.a == -1) {
                MainMenu_ResetSelection(menu->l120);
                Layout_ResetParts(menu->l120);
                Layout_PlayMotion(menu->l120, 0, 1, 0);
                for (unsigned int i = 0; i < 4; i++)
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[i], true);
                Layout_PlayMotion(menu->l180, 0, 1, 0);
                Layout_ClearFade(menu->l180);
                switch (MainMenu_CountRoundTriggers(menu)) {
                case 0:
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[1], true);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[3], true);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[0], false);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[2], false);
                    break;
                case 1:
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[0], true);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[3], true);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[1], false);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[2], false);
                    break;
                case 2:
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[0], true);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[2], true);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[1], false);
                    Layout_ShowPartNamed(menu->l180, g_MainMenuTriggerParts[3], false);
                    break;
                }
                t.a = 0;
                MainMenu_SetParam(&menu->st, &t);
                MainMenu_SetPhase(&menu->st, 1);
                Se_Play(0);
            } else if (menu->st.saveFinished == one)
                MainMenu_ResetAndReleaseEquip();
            else {
                t.a = 0;
                MainMenu_SetParam(&menu->st, &t);
                MainMenu_SetPhase(&menu->st, 3);
            }
        }
        break;
    case 1:
        if (Layout_IsMotionStop(menu->l120) == 1) {
            menu->st.f1D = 1;
            Layout_PlayMotion(menu->l120, 2, 1, 0);
            MainMenu_SetPhase(&menu->st, 2);
        }
        break;
    case 2:
        if (Layout_IsMotionStop(menu->l120) == 1)
            MainMenu_SetPhase(&menu->st, 3);
        break;
    case 3:
        bool ok = MenuInput_IsCirclePressed(-1);
        if (ok) {
            int unit = 1;
            if (menu->selection == unit && Flag_Get(0x43))
                ok = false;
            if (ok)
                Se_Play(3);
            else
                Se_Play(7);
        }
        if (ok) {
            switch (menu->selection) {
            case 0:
                MainMenu_SetState(&menu->st, MainMenu_UpdateStatus_method, false);
                break;
            case 1:
                MainMenu_SetState(&menu->st, MainMenu_UpdateSg_method, false);
                break;
            case 2:
                MainMenu_SetState(&menu->st, MainMenu_UpdateEquip_method, false);
                break;
            case 3:
                MainMenu_SetState(&menu->st, MainMenu_UpdateItem_method, false);
                break;
            case 4:
                MainMenu_SetState(&menu->st, MainMenu_UpdateSave_method, false);
                break;
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            menu->st.f1D = 0;
            Layout_StartFadeOut(menu->l120, 1.0f, 0.25f);
            Layout_StartFadeOut(menu->l180, 1.0f, 0.25f);
            MainMenu_SetPhase(&menu->st, 4);
            Se_Play(5);
        } else {
            int sel = menu->selection;
            int r = MenuInput_SelectUpDownWrap(&sel, 4, 0);
            if (sel != menu->selection) {
                unsigned int limit = 1;
                int dir = -1, m = -1;
                if (r == limit)
                    dir = 0;
                else if (r == 2)
                    dir = 1;
                int now = sel;
                switch (now) {
                case 0:
                    m = 2;
                    break;
                case 1:
                    m = 3;
                    break;
                case 2:
                    m = 4;
                    break;
                case 3:
                    m = 5;
                    break;
                case 4:
                    m = 6;
                    break;
                }
                menu->selection = now;
                Layout_PlayMotion(menu->l120, m, 1, 0);
                menu->moveDir = dir;
            }
        }
        break;
    case 4:
        if (Layout_IsFadedOut(menu->l120) == 1) {
            menu->equipRequested = false;
            MainMenu_SetPhase(&menu->st, 0);
            Layout_ClearFade(menu->l120);
            Layout_ClearFade(menu->l180);
            Pair t = menu->st.params;
            t.a = -1;
            MainMenu_SetParam(&menu->st, &t);
            MainMenu_CloseStub(menu->l120);
            MainMenu_EnableFieldUi();
            GameState_Set(0);
            SgPack_Release();
            MainMenuPacks_Release();
            Equip_ReleasePack();
        }
        break;
    }
    MainMenu_UpdateLayout(menu->l120);
}
