#include "game/screen_state.h"
#include "game/layout.h"
#include "game/state_prop.h"
#include "game/equip_funcs.h"
#include "game/se_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/selection_parts.h"
#include "game/layout_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/se_ids.h"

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
extern const char *g_MainMenuTriggerParts[4];
bool MenuInput_IsCirclePressed(int);
extern const ScreenStateFunc MainMenu_UpdateStatus_method;
extern const ScreenStateFunc MainMenu_UpdateSg_method;
extern const ScreenStateFunc MainMenu_UpdateEquip_method;
extern const ScreenStateFunc MainMenu_UpdateItem_method;
extern const ScreenStateFunc MainMenu_UpdateSave_method;
bool MenuInput_IsCrossPressed(int);
int MenuInput_SelectUpDownWrap(int *, int, int);
}

void MainMenu_UpdateMain(void *menu)
{
    switch (((S *)menu)->st.phase) {
    case 0:
        int one = 1;
        if (((S *)menu)->equipRequested == one) {
            MainMenu_DisableFieldUi();
            Pair t = ((S *)menu)->st.params;
            if (t.a == -1) {
                MainMenu_ResetSelection(((S *)menu)->l120);
                Layout_ResetParts((Layout *)(((S *)menu)->l120));
                Layout_PlayMotion((Layout *)(((S *)menu)->l120), 0, 1, 0);
                for (unsigned int i = 0; i < 4; i++)
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[i], true);
                Layout_PlayMotion((Layout *)(((S *)menu)->l180), 0, 1, 0);
                Layout_ClearFade((Layout *)(((S *)menu)->l180));
                switch (MainMenu_CountRoundTriggers((S *)menu)) {
                case 0:
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[1], true);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[3], true);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[0], false);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[2], false);
                    break;
                case 1:
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[0], true);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[3], true);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[1], false);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[2], false);
                    break;
                case 2:
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[0], true);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[2], true);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[1], false);
                    Layout_ShowPartNamed((Layout *)(((S *)menu)->l180), g_MainMenuTriggerParts[3], false);
                    break;
                }
                t.a = 0;
                MainMenu_SetParam(&((S *)menu)->st, (const MainMenuParams *)&t);
                MainMenu_SetPhase((ScreenState *)(&((S *)menu)->st), 1);
                Se_Play(0);
            } else if (((S *)menu)->st.saveFinished == one)
                MainMenu_ResetAndReleaseEquip();
            else {
                t.a = 0;
                MainMenu_SetParam(&((S *)menu)->st, (const MainMenuParams *)&t);
                MainMenu_SetPhase((ScreenState *)(&((S *)menu)->st), 3);
            }
        }
        break;
    case 1:
        if (Layout_IsMotionStop((Layout *)(((S *)menu)->l120)) == 1) {
            ((S *)menu)->st.f1D = 1;
            Layout_PlayMotion((Layout *)(((S *)menu)->l120), 2, 1, 0);
            MainMenu_SetPhase((ScreenState *)(&((S *)menu)->st), 2);
        }
        break;
    case 2:
        if (Layout_IsMotionStop((Layout *)(((S *)menu)->l120)) == 1)
            MainMenu_SetPhase((ScreenState *)(&((S *)menu)->st), 3);
        break;
    case 3:
        bool ok = MenuInput_IsCirclePressed(-1);
        if (ok) {
            int unit = 1;
            if (((S *)menu)->selection == unit && Flag_Get(0x43))
                ok = false;
            if (ok)
                Se_Play(SE_CONFIRM);
            else
                Se_Play(SE_REFUSED);
        }
        if (ok) {
            switch (((S *)menu)->selection) {
            case 0:
                MainMenu_SetState((ScreenState *)(&((S *)menu)->st), MainMenu_UpdateStatus_method, false);
                break;
            case 1:
                MainMenu_SetState((ScreenState *)(&((S *)menu)->st), MainMenu_UpdateSg_method, false);
                break;
            case 2:
                MainMenu_SetState((ScreenState *)(&((S *)menu)->st), MainMenu_UpdateEquip_method, false);
                break;
            case 3:
                MainMenu_SetState((ScreenState *)(&((S *)menu)->st), MainMenu_UpdateItem_method, false);
                break;
            case 4:
                MainMenu_SetState((ScreenState *)(&((S *)menu)->st), MainMenu_UpdateSave_method, false);
                break;
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            ((S *)menu)->st.f1D = 0;
            Layout_StartFadeOut((Layout *)(((S *)menu)->l120), 1.0f, 0.25f);
            Layout_StartFadeOut((Layout *)(((S *)menu)->l180), 1.0f, 0.25f);
            MainMenu_SetPhase((ScreenState *)(&((S *)menu)->st), 4);
            Se_Play(SE_CANCEL);
        } else {
            int sel = ((S *)menu)->selection;
            int r = MenuInput_SelectUpDownWrap(&sel, 4, 0);
            if (sel != ((S *)menu)->selection) {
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
                ((S *)menu)->selection = now;
                Layout_PlayMotion((Layout *)(((S *)menu)->l120), m, 1, 0);
                ((S *)menu)->moveDir = dir;
            }
        }
        break;
    case 4:
        if (Layout_IsFadedOut((Layout *)(((S *)menu)->l120)) == 1) {
            ((S *)menu)->equipRequested = false;
            MainMenu_SetPhase((ScreenState *)(&((S *)menu)->st), 0);
            Layout_ClearFade((Layout *)(((S *)menu)->l120));
            Layout_ClearFade((Layout *)(((S *)menu)->l180));
            Pair t = ((S *)menu)->st.params;
            t.a = -1;
            MainMenu_SetParam(&((S *)menu)->st, (const MainMenuParams *)&t);
            MainMenu_CloseStub(((S *)menu)->l120);
            MainMenu_EnableFieldUi();
            GameState_Set(0);
            SgPack_Release();
            MainMenuPacks_Release();
            Equip_ReleasePack();
        }
        break;
    }
    MainMenu_UpdateLayout((Layout *)(((S *)menu)->l120));
}
