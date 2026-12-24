#include "game/layout.h"
#include "game/panel_surface.h"
#include "game/surface_setup.h"
#include "game/info_mat_pop.h"
#include "game/part_id.h"

struct State {
    char p[0x10];
    int f10;
    char q[4];
};

struct Assets {
    int a, b;
};

struct GameState {
    int f0, f4;

    void On(int f) { f4 |= f; }

    void Off(int f) { f4 &= ~f; }
};

extern "C" {
extern const char s_pack_infomatrix_pop[1], s_font_00_2[1], s_shar_mtx_icon_00[1], s_shar_mtx_icon_01[1],
    s_mtx_lv_00[1], s_mtx_lv_01[1], s_pack_infomatrix_pop_pak[1];
extern const PartId D_089B7264[5];
extern Assets g_InfoMatPopText;
extern GameState g_GameState;
void Pak_Request(const char *, int, int, int, int);
void InfoMatPop_SetPhase(void *, int);
int Pak_PendingCount(void);
bool InfoMatPop_LoadAssets(void);
void Layout_Setup(Layout *, int, int, int, bool, bool);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_SetPart(Layout *, int, int);
void Layout_ShowPartImageNamed(Layout *, const char *, bool);
void Layout_ShowPartImage(Layout *, int, bool);
void Layout_PlayMotion(Layout *, int, int, int);
int InfoMatrix_GetFirstLevel(void);
void FileRef_Set(void *, int, int);
void GameState_Set(int);
int Layout_GetFrame(Layout *);
void Se_Play(int);
int Layout_IsMotionStop(Layout *);
void Layout_TryPlayMotion(Layout *, int, int, int);
bool MenuInput_IsCirclePressed(int);
void Layout_Release(Layout *);
void InfoMatPop_Unload(void);
void Pak_Release(const char *);
void InfoMatPop_Close(void);
}

inline void Init(Surface *f, int pri)
{
    f->priority = pri;
    f->enabled = 1;
    Surface_SetResource(f, -1);
}

inline int Cap(int n)
{
    if (n >= 5)
        n = 4;
    return n;
}

extern "C" void InfoMatPop_UpdateOpen(InfoMatPop *pop)
{
    switch (pop->state.phase) {
    case 0:
        Pak_Request(s_pack_infomatrix_pop, 0, -1, 0, 0);
        InfoMatPop_SetPhase(((State *)&pop->state), 1);
        break;
    case 1:
        if (Pak_PendingCount() == 0) {
            if (InfoMatPop_LoadAssets())
                InfoMatPop_SetPhase(((State *)&pop->state), 2);
            else {
                InfoMatPop_SetPhase(((State *)&pop->state), 6);
            }
        }
        break;
    case 2: {
        Layout_Setup(&pop->layout, 0x412, 0x412, 0x139, false, true);
        for (unsigned int i = 0; i < 5; i++)
            Layout_SetPartNamed(&pop->layout, D_089B7264[i].name, D_089B7264[i].id);
        if (pop->kind == 0)
            Layout_SetPart(&pop->layout, 9, 0x1390010);
        else
            Layout_SetPart(&pop->layout, 9, 0x139000E);
        Layout_ShowPartImageNamed(&pop->layout, s_font_00_2, false);
        Layout_ShowPartImage(&pop->layout, 13, false);
        Layout_ShowPartImageNamed(&pop->layout, s_shar_mtx_icon_00, false);
        Layout_ShowPartImageNamed(&pop->layout, s_shar_mtx_icon_01, false);
        Layout_PlayMotion(&pop->layout, 0, 1, 0);
        int k = 0;
        int n;
        n = pop->kind == 1 ? pop->level : InfoMatrix_GetFirstLevel();
        switch (n) {
        case 1:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390001);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390002);
            break;
        case 2:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390002);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390003);
            break;
        case 3:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390003);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390004);
            break;
        case 4:
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_00, 0x1390004);
            Layout_SetPartNamed(&pop->layout, s_mtx_lv_01, 0x1390005);
            break;
        }
        for (int i = 0; i < 4; i++)
            Init(&pop->icons[i], 14);
        n = Cap(n);
        {
            k = n;
            for (int i = 0; i < k; i++) {
                if (n == 4)
                    Surface_SetResource(&pop->icons[i], 0x1340015);
                else
                    Surface_SetResource(&pop->icons[i], 0x1340014);
            }
            pop->iconCount = k;
        }
        FileRef_Set(((char *)&pop->text), g_InfoMatPopText.a, g_InfoMatPopText.b);
        GameState_Set(1);
        g_GameState.On(0x20000000);
        InfoMatPop_SetPhase(((State *)&pop->state), 3);
        break;
    }
    case 3:
        if (Layout_GetFrame(&pop->layout) == 0x24)
            Se_Play(0x19);
        if (Layout_IsMotionStop(&pop->layout) == 1) {
            Layout_TryPlayMotion(&pop->layout, 1, 1, 0);
            InfoMatPop_SetPhase(((State *)&pop->state), 4);
        }
    case 4:
        if (pop->delay > 0) {
            pop->delay--;
            if (pop->delay <= 0)
                Layout_ShowPartImage(&pop->layout, 13, true);
        }
        if (MenuInput_IsCirclePressed(-1)) {
            if (pop->delay <= 0) {
                Layout_PlayMotion(&pop->layout, 2, 1, 0);
                InfoMatPop_SetPhase(((State *)&pop->state), 5);
                Se_Play(3);
            }
        }
        break;
    case 5:
        if (Layout_IsMotionStop(&pop->layout) == 1) {
            g_GameState.Off(0x20000000);
            GameState_Set(0);
            Layout_Release(&pop->layout);
            InfoMatPop_SetPhase(((State *)&pop->state), 6);
        }
        break;
    case 6:
        InfoMatPop_Unload();
        Pak_Release(s_pack_infomatrix_pop_pak);
        InfoMatPop_SetPhase(((State *)&pop->state), 7);
        break;
    case 7:
        InfoMatPop_Close();
        break;
    }
}
