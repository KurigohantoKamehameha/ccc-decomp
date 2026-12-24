#include "game/vec.h"
#include "game/layout.h"
#include "game/status_menu.h"
extern "C" {

extern const char StatusMenu_UpdateOpen_method[1], StatusMenu_UpdateMain_method[1], StatusMenu_UpdateClose_method[1];
extern const char *g_StatusMenuStaChaL00Part, *g_StatusMenuStaChaS00Part, *g_StatusMenuStaChaL02Part,
    *g_StatusMenuStaChaS02Part, *g_StatusMenuSharCsr00Part, *g_StatusMenuShar32x3201Part;
void StatusMenu_CallState(void *, StatusMenu *);
int StatusMenu_IsState(void *, const char *);
int CharaAssets_IsLoaded(void);
int CharaAssets_GetPlayerImage(void);
int CharaAssets_GetPartnerImage(void);
void CharaAssets_Update(void);
void Layout_SetPartNamed(Layout *, const char *, int);
void *Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, void *, Vec2WA *);
void Vfpu_Vec2Add(Vec2WA *, Vec2WA *, Vec2WA *);
void Layout_SetPartOffsetNamed(Layout *, const char *, Vec2WA *);
void Layout_Update(Layout *);
void StatusMenu_UpdatePlayerPanel(StatusMenu *);
void StatusMenu_UpdateServantPanel(StatusMenu *);
void StatusMenu_PositionSurfaces(StatusMenu *);
void StatusMenu_Close(void);

inline Vec2WA Add(Vec2WA &a, Vec2WA &b)
{
    Vec2WA r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

void StatusMenu_Update(StatusMenu *menu)
{
    StatusMenu_CallState(((char *)&menu->state), menu);
    if (StatusMenu_IsState(((char *)&menu->state), StatusMenu_UpdateOpen_method) ||
        StatusMenu_IsState(((char *)&menu->state), StatusMenu_UpdateMain_method) ||
        StatusMenu_IsState(((char *)&menu->state), StatusMenu_UpdateClose_method)) {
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
            Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_StatusMenuSharCsr00Part), &pos);
            Vec2WA off;
            float x = menu->column, y = menu->row;
            off.x = x * 217.0f;
            off.y = y * 21.0f;
            pos = Add(pos, off);
            Layout_SetPartOffsetNamed(&menu->layout, g_StatusMenuShar32x3201Part, &off);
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
