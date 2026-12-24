#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct S { char p[0x50]; Layout lay; char padB0[0xEDC]; char seq[0x24]; int fFB0, fFB4; unsigned char bFB8; };
extern const char StatusMenu_UpdateOpen_method[1], StatusMenu_UpdateMain_method[1], StatusMenu_UpdateClose_method[1];
extern const char *g_StatusMenuStaChaL00Part, *g_StatusMenuStaChaS00Part, *g_StatusMenuStaChaL02Part, *g_StatusMenuStaChaS02Part, *g_StatusMenuSharCsr00Part, *g_StatusMenuShar32x3201Part;
void StatusMenu_CallState(void *, S *);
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
void StatusMenu_UpdatePlayerPanel(S *);
void StatusMenu_UpdateServantPanel(S *);
void StatusMenu_PositionSurfaces(S *);
void StatusMenu_Close(void);
inline Vec2WA Add(Vec2WA &a, Vec2WA &b) { Vec2WA r; func_089986A8(&r, &a, &b); return r; }
void StatusMenu_Update(S *s)
{
    StatusMenu_CallState(s->seq, s);
    if (StatusMenu_IsState(s->seq, StatusMenu_UpdateOpen_method) || StatusMenu_IsState(s->seq, StatusMenu_UpdateMain_method) || StatusMenu_IsState(s->seq, StatusMenu_UpdateClose_method)) {
        bool hide;
        if (CharaAssets_IsLoaded()) {
            int a = CharaAssets_GetPlayerImage();
            Layout_SetPartNamed(&s->lay, g_StatusMenuStaChaL00Part, a);
            Layout_SetPartNamed(&s->lay, g_StatusMenuStaChaS00Part, a);
            int c = CharaAssets_GetPartnerImage();
            Layout_SetPartNamed(&s->lay, g_StatusMenuStaChaL02Part, c);
            Layout_SetPartNamed(&s->lay, g_StatusMenuStaChaS02Part, c);
            hide = s->fFB4 == 5;
        } else {
            CharaAssets_Update();
            hide = s->fFB4 == 5;
        }
        if (!hide) {
            Vec2WA pos;
            pos.x = 0;
            pos.y = 0;
            Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, g_StatusMenuSharCsr00Part), &pos);
            Vec2WA off;
            float x = s->fFB0, y = s->fFB4;
            off.x = x * 217.0f;
            off.y = y * 21.0f;
            pos = Add(pos, off);
            Layout_SetPartOffsetNamed(&s->lay, g_StatusMenuShar32x3201Part, &off);
        }
        Layout_Update(&s->lay);
        StatusMenu_UpdatePlayerPanel(s);
        StatusMenu_UpdateServantPanel(s);
        StatusMenu_PositionSurfaces(s);
    }
    if (s->bFB8 == 1)
        StatusMenu_Close();
}
}
