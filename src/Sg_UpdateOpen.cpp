#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/vec_copy.h"

extern "C" {
struct Info {
    int a, b, c, d, e;
    unsigned char f, g, h;
    ByteFlag i;
};

struct T {
    int w[0x40];
};

union Color {
    int word;
    unsigned char rgba[4];
};

struct S {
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

extern int g_LayoutHidden;
extern const char Sg_UpdateMain_method[1], Sg_Unload_method[1];
T SgList_Get(void);
void SgList_Dtor(T *, int);
void Layout_Setup(void *, int, int, int, unsigned char, unsigned char);
void Layout_SetLayer(void *, int);
void Layout_SetFlags(void *, int);
void Layout_ClearFlags(void *, int);
void Sg_SetupListParts(S *);
void SgAsset_Request(void *, int, int);
void MenuIndicator_Init(Layout *);
void Layout_OverridePartColor(void *, int, Color);
void Layout_SetAllPartOffsets(void *, Pos2 *);
void Layout_SetPriority(void *, int);
void Layout_PlayMotion(void *, int, unsigned char, unsigned char);
void Sg_SetPhase(void *, int);
const char *Sg_GetCharaPakName(S *, int);
void Pak_Request(const char *, int, int, int, int);
void Layout_SkipToEnd(void *);
void Sg_SetParam(void *, Info *);
int Layout_IsMotionStop(void *);
void Sg_SetState(void *, const char *, int);
int Pak_PendingCount(void);
bool Sg_LoadChara(S *, int);
}

inline void Tint3(S *s, Layout *d, Color c)
{
    for (int i = 0; i < s->ind.partCount; i++)
        Layout_OverridePartColor(d, i, c);
}

extern "C" void Sg_UpdateOpen(S *menu)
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
        Layout *m = (Layout *)menu->layoutB0;
        Layout_Setup(m, 0x42A, 0x42A, 0x258, 0, 1);
        Layout_SetLayer(m, 1);
        Layout_SetFlags(m, g_LayoutHidden);
        m = (Layout *)menu->layout110;
        Layout_Setup(m, 0x42B, 0x42B, 0x258, 0, 1);
        Layout_SetLayer(m, 1);
        Layout_SetFlags(m, g_LayoutHidden);
        Sg_SetupListParts(menu);
        Info c = menu->info;
        int v = menu->t.w[0x24 + c.a];
        SgAsset_Request(menu->asset, c.a, v);
        MenuIndicator_Init(&menu->ind);
        Color k;
        k.word = 0;
        Tint3(menu, &menu->ind, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&menu->ind, &p);
        Layout_SetLayer(&menu->ind, 2);
        Layout_SetPriority(&menu->ind, 14);
        if (menu->openMode == 0) {
            Layout_PlayMotion(menu->layout, 0, 0, 0);
            Sg_SetPhase(menu->seq, 1);
        } else {
            int id = menu->openChara;
            const char *name = Sg_GetCharaPakName(menu, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(menu->layout, 5, 1, 0);
                Layout_SkipToEnd(menu->layout);
                Info b = menu->info;
                b.a = id;
                Sg_SetParam(menu->seq, &b);
                Sg_SetPhase(menu->seq, 2);
            } else {
                Sg_SetPhase(menu->seq, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop(menu->layout))
            Sg_SetState(menu->seq, Sg_UpdateMain_method, 0);
        break;
    case 2:
        if (Layout_IsMotionStop(menu->layout) && Pak_PendingCount() == 0) {
            if (Sg_LoadChara(menu, menu->openChara)) {
                menu->profileReady = 0;
                Layout_SetFlags(menu->profileLayout, g_LayoutHidden);
                Sg_SetPhase(menu->seq, 3);
            } else {
                Sg_SetPhase(menu->seq, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(menu->profileLayout))
            Sg_SetPhase(menu->seq, 4);
        break;
    case 4:
        menu->profileReady = 1;
        Layout_ClearFlags(menu->profileLayout, g_LayoutHidden);
        Sg_SetState(menu->seq, Sg_UpdateMain_method, 0);
        break;
    case 10:
        Sg_SetState(menu->seq, Sg_Unload_method, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
