#include "game/sg_list.h"
#include "game/sg_list_funcs.h"
#include "game/sg.h"
#include "game/pak_funcs.h"
#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/sg_asset_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/sg_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_funcs.h"

extern "C" {

extern const ScreenStateFunc Sg_UpdateMain_method;
extern const ScreenStateFunc Sg_Unload_method;
}

inline void Tint3(Sg *sg, Layout *layout, LayoutColor c)
{
    for (int i = 0; i < sg->indicator.partCount; i++)
        Layout_OverridePartColor(layout, i, c);
}

void Sg_UpdateOpen(Sg *menu)
{
    SgParams info = menu->params;
    if (!info.started)
        return;
    switch (menu->state.phase) {
    case 0: {
        GalleryList t = SgList_Get();
        Pos2 p;
        menu->list = t;
        SgList_Dtor(&t, 2);
        Layout_Setup((Layout *)&menu->layout, 0x429, 0x429, 0x258, 0, 1);
        Layout_SetLayer((Layout *)&menu->layout, 2);
        Layout *layout = (Layout *)&menu->layoutB0;
        Layout_Setup(layout, 0x42A, 0x42A, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        layout = (Layout *)&menu->layout110;
        Layout_Setup(layout, 0x42B, 0x42B, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Sg_SetupListParts((Sg *)menu);
        SgParams c = menu->params;
        int v = menu->list.ids[c.entry];
        SgAsset_Request(&menu->asset, c.entry, v);
        MenuIndicator_Init(&menu->indicator);
        LayoutColor k;
        k.word = 0;
        Tint3(menu, &menu->indicator, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&menu->indicator, (const Vec2 *)&p);
        Layout_SetLayer(&menu->indicator, 2);
        Layout_SetPriority(&menu->indicator, 14);
        if (menu->openMode == 0) {
            Layout_PlayMotion((Layout *)&menu->layout, 0, 0, 0);
            Sg_SetPhase((ScreenState *)&menu->state, 1);
        } else {
            int id = menu->openChara;
            const char *name = Sg_GetCharaPakName((Sg *)menu, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion((Layout *)&menu->layout, 5, 1, 0);
                Layout_SkipToEnd((Layout *)&menu->layout);
                SgParams b = menu->params;
                b.entry = id;
                Sg_SetParam(&menu->state, (const SgParams *)&b);
                Sg_SetPhase((ScreenState *)&menu->state, 2);
            } else {
                Sg_SetPhase((ScreenState *)&menu->state, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop((Layout *)&menu->layout))
            Sg_SetState((ScreenState *)&menu->state, Sg_UpdateMain_method, 0);
        break;
    case 2:
        if (Layout_IsMotionStop((Layout *)&menu->layout) && Pak_PendingCount() == 0) {
            if (Sg_LoadChara((Sg *)menu, menu->openChara)) {
                menu->profileReady = 0;
                Layout_SetFlags((Layout *)&menu->profileLayout, g_LayoutHidden);
                Sg_SetPhase((ScreenState *)&menu->state, 3);
            } else {
                Sg_SetPhase((ScreenState *)&menu->state, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop((Layout *)&menu->profileLayout))
            Sg_SetPhase((ScreenState *)&menu->state, 4);
        break;
    case 4:
        menu->profileReady = 1;
        Layout_ClearFlags((Layout *)&menu->profileLayout, g_LayoutHidden);
        Sg_SetState((ScreenState *)&menu->state, Sg_UpdateMain_method, 0);
        break;
    case 10:
        Sg_SetState((ScreenState *)&menu->state, Sg_Unload_method, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
