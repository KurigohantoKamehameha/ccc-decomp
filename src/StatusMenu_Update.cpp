#include "game/vec.h"
#include "game/layout.h"
#include "game/status_menu.h"
extern "C" {

extern const char StatusMenu_UpdateOpen_method[1], StatusMenu_UpdateMain_method[1], StatusMenu_UpdateClose_method[1];
extern const char *g_StatusMenuStaChaL00Part, *g_StatusMenuStaChaS00Part, *g_StatusMenuStaChaL02Part, *g_StatusMenuStaChaS02Part, *g_StatusMenuSharCsr00Part, *g_StatusMenuShar32x3201Part;
void StatusMenu_CallState(void *, StatusMenu *);
int StatusMenu_IsState(void *, const char *);
int CharaAssets_IsLoaded(void);
int CharaAssets_GetPlayerImage(void);
int CharaAssets_GetPartnerImage(void);
void CharaAssets_Update(void);
void Layout_SetPartNamed(Layout *, const char *, int);
void *Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, void *, Vec2WA *);
void func_089986A8(Vec2WA *, Vec2WA *, Vec2WA *);
void Layout_SetPartOffsetNamed(Layout *, const char *, Vec2WA *);
void Layout_Update(Layout *);
void StatusMenu_UpdatePlayerPanel(StatusMenu *);
void StatusMenu_UpdateServantPanel(StatusMenu *);
void StatusMenu_PositionSurfaces(StatusMenu *);
void StatusMenu_Close(void);
inline Vec2WA Add(Vec2WA &a, Vec2WA &b) { Vec2WA r; func_089986A8(&r, &a, &b); return r; }
void StatusMenu_Update(StatusMenu *s)
{
    StatusMenu_CallState(((char *)&s->state), s);
    if (StatusMenu_IsState(((char *)&s->state), StatusMenu_UpdateOpen_method) || StatusMenu_IsState(((char *)&s->state), StatusMenu_UpdateMain_method) || StatusMenu_IsState(((char *)&s->state), StatusMenu_UpdateClose_method)) {
        bool hide;
        if (CharaAssets_IsLoaded()) {
            int a = CharaAssets_GetPlayerImage();
            Layout_SetPartNamed(&s->layout, g_StatusMenuStaChaL00Part, a);
            Layout_SetPartNamed(&s->layout, g_StatusMenuStaChaS00Part, a);
            int c = CharaAssets_GetPartnerImage();
            Layout_SetPartNamed(&s->layout, g_StatusMenuStaChaL02Part, c);
            Layout_SetPartNamed(&s->layout, g_StatusMenuStaChaS02Part, c);
            hide = s->row == 5;
        } else {
            CharaAssets_Update();
            hide = s->row == 5;
        }
        if (!hide) {
            Vec2WA pos;
            pos.x = 0;
            pos.y = 0;
            Layout_GetPartPos(&s->layout, Layout_FindPart(&s->layout, g_StatusMenuSharCsr00Part), &pos);
            Vec2WA off;
            float x = s->column, y = s->row;
            off.x = x * 217.0f;
            off.y = y * 21.0f;
            pos = Add(pos, off);
            Layout_SetPartOffsetNamed(&s->layout, g_StatusMenuShar32x3201Part, &off);
        }
        Layout_Update(&s->layout);
        StatusMenu_UpdatePlayerPanel(s);
        StatusMenu_UpdateServantPanel(s);
        StatusMenu_PositionSurfaces(s);
    }
    if (s->finished == 1)
        StatusMenu_Close();
}
}
