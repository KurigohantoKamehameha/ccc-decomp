#include "game/screen_state.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/status_menu.h"
#include "game/status_menu_funcs.h"
#include "game/chara_assets_funcs.h"
#include "game/selection_parts.h"
#include "game/layout_funcs.h"
extern "C" {
extern const ScreenStateFunc StatusMenu_UpdateOpen_method;
extern const ScreenStateFunc StatusMenu_UpdateMain_method;
extern const ScreenStateFunc StatusMenu_UpdateClose_method;
extern const char *g_StatusMenuStaChaL00Part, *g_StatusMenuStaChaS00Part, *g_StatusMenuStaChaL02Part,
    *g_StatusMenuStaChaS02Part, *g_StatusMenuSharCsr00Part, *g_StatusMenuShar32x3201Part;
void Vfpu_Vec2Add(Vec2WA *, Vec2WA *, Vec2WA *);

inline Vec2WA Add(Vec2WA &a, Vec2WA &b)
{
    Vec2WA r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

void StatusMenu_Update(StatusMenu *menu)
{
    StatusMenu_CallState(((char *)&menu->state), menu);
    if (StatusMenu_IsState(&menu->state, StatusMenu_UpdateOpen_method) ||
        StatusMenu_IsState(&menu->state, StatusMenu_UpdateMain_method) ||
        StatusMenu_IsState(&menu->state, StatusMenu_UpdateClose_method)) {
        bool hide;
        if (CharaAssets_IsLoaded()) {
            int a = CharaAssets_GetPlayerImage();
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaL00Part, a);
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaS00Part, a);
            int c = CharaAssets_GetPartnerImage();
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaL02Part, c);
            Layout_SetPartNamed(&menu->layout, g_StatusMenuStaChaS02Part, c);
            hide = menu->row == 5;
        } else {
            CharaAssets_Update();
            hide = menu->row == 5;
        }
        if (!hide) {
            Vec2WA pos;
            pos.x = 0;
            pos.y = 0;
            Layout_GetPartPos(
                &menu->layout, (int)(void *)Layout_FindPart(&menu->layout, g_StatusMenuSharCsr00Part), (Vec2 *)&pos);
            Vec2WA off;
            float x = menu->column, y = menu->row;
            off.x = x * 217.0f;
            off.y = y * 21.0f;
            pos = Add(pos, off);
            Layout_SetPartOffsetNamed(&menu->layout, g_StatusMenuShar32x3201Part, (const Vec2 *)&off);
        }
        Layout_Update(&menu->layout);
        StatusMenu_UpdatePlayerPanel(menu);
        StatusMenu_UpdateServantPanel(menu);
        StatusMenu_PositionSurfaces(menu);
    }
    if (menu->finished == 1)
        StatusMenu_Close();
}
}
