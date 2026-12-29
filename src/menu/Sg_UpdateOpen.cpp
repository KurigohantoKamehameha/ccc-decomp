#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/sg_asset_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/sg_funcs.h"
#include "game/layout_globals.h"

extern "C" {
struct Info {
    int a, b, c, d, e;
    unsigned char f, g, h;
    ByteFlag i;
};

struct T {
    int w[0x40];
};

struct SgView {
    char p[0x50];
    char layout[0x60], layoutB0[0x60], layout110[0x60], profileLayout[0x60], profileBarLayout[0x60];
    char seq[0x10];
    int state;
    Info info;
    char f25C[4];
    Layout ind;
    char asset[0x32E0];
    T t;
    char q[0x44];
    int openMode, openChara, savedVoice;
    char profileReady;
};

extern const ScreenStateFunc Sg_UpdateMain_method;
extern const ScreenStateFunc Sg_Unload_method;
T SgList_Get(void);
void SgList_Dtor(T *, int);
void Layout_Setup(void *, int, int, int, unsigned char, unsigned char);
void Layout_SetLayer(void *, int);
void Layout_SetFlags(void *, int);
void Layout_ClearFlags(void *, int);
void Layout_OverridePartColor(void *, int, LayoutColor);
void Layout_SetAllPartOffsets(void *, Pos2 *);
void Layout_SetPriority(void *, int);
void Layout_PlayMotion(void *, int, unsigned char, unsigned char);
void Pak_Request(const char *, int, int, int, int);
void Layout_SkipToEnd(void *);
int Layout_IsMotionStop(void *);
int Pak_PendingCount(void);
}

inline void Tint3(SgView *s, Layout *layout, LayoutColor c)
{
    for (int i = 0; i < s->ind.partCount; i++)
        Layout_OverridePartColor(layout, i, c);
}

void Sg_UpdateOpen(SgView *menu)
{
    Info info = menu->info;
    if (!info.f)
        return;
    switch (menu->state) {
    case 0: {
        T t = SgList_Get();
        Pos2 p;
        menu->t = t;
        SgList_Dtor(&t, 2);
        Layout_Setup(menu->layout, 0x429, 0x429, 0x258, 0, 1);
        Layout_SetLayer(menu->layout, 2);
        Layout *layout = (Layout *)menu->layoutB0;
        Layout_Setup(layout, 0x42A, 0x42A, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        layout = (Layout *)menu->layout110;
        Layout_Setup(layout, 0x42B, 0x42B, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Sg_SetupListParts((Sg *)menu);
        Info c = menu->info;
        int v = menu->t.w[0x24 + c.a];
        SgAsset_Request(menu->asset, c.a, v);
        MenuIndicator_Init(&menu->ind);
        LayoutColor k;
        k.word = 0;
        Tint3(menu, &menu->ind, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&menu->ind, &p);
        Layout_SetLayer(&menu->ind, 2);
        Layout_SetPriority(&menu->ind, 14);
        if (menu->openMode == 0) {
            Layout_PlayMotion(menu->layout, 0, 0, 0);
            Sg_SetPhase((ScreenState *)menu->seq, 1);
        } else {
            int id = menu->openChara;
            const char *name = Sg_GetCharaPakName((Sg *)menu, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(menu->layout, 5, 1, 0);
                Layout_SkipToEnd(menu->layout);
                Info b = menu->info;
                b.a = id;
                Sg_SetParam(menu->seq, (const SgParams *)&b);
                Sg_SetPhase((ScreenState *)menu->seq, 2);
            } else {
                Sg_SetPhase((ScreenState *)menu->seq, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop(menu->layout))
            Sg_SetState((ScreenState *)menu->seq, Sg_UpdateMain_method, 0);
        break;
    case 2:
        if (Layout_IsMotionStop(menu->layout) && Pak_PendingCount() == 0) {
            if (Sg_LoadChara((Sg *)menu, menu->openChara)) {
                menu->profileReady = 0;
                Layout_SetFlags(menu->profileLayout, g_LayoutHidden);
                Sg_SetPhase((ScreenState *)menu->seq, 3);
            } else {
                Sg_SetPhase((ScreenState *)menu->seq, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(menu->profileLayout))
            Sg_SetPhase((ScreenState *)menu->seq, 4);
        break;
    case 4:
        menu->profileReady = 1;
        Layout_ClearFlags(menu->profileLayout, g_LayoutHidden);
        Sg_SetState((ScreenState *)menu->seq, Sg_UpdateMain_method, 0);
        break;
    case 10:
        Sg_SetState((ScreenState *)menu->seq, Sg_Unload_method, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
