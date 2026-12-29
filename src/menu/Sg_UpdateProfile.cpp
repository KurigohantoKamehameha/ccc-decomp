#include "game/atrac.h"
#include "game/sg_files.h"
#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/text_field_funcs.h"
#include "game/flag_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/sound_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/pak_funcs.h"
#include "game/libc_funcs.h"
#include "game/se_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/file_funcs.h"
#include "game/sg_funcs.h"
#include "game/layout_globals.h"
#include "game/sg_globals.h"
#include "game/sound_globals.h"
#include "game/text_globals.h"
#include "game/se_ids.h"
#include "game/story_flags.h"

extern "C" {
enum E4 {
    E40,
    E41
};

struct Q {
    int a, b, c, d, e;
    unsigned char f, g, h;
    ByteFlag i;
};

struct Fl {
    unsigned char d, e;
};

struct G {
    int a, b, c;
    Fl f;
};

struct Sg {
    char p[0x50];
    Layout layout, layoutB0, layout110, profileLayout, profileBarLayout;
    char seq[0x10];
    int state;
    Q q;
    char r[0x84];
    char fade[0x30];
    char scrollBar[0xAC0];
    char text0[0x800], text1[0x800], text2[0x800], text3[0x1060];
    int entryIds[27];
    int entryCount;
    char t[0x40];
    int mode;
    unsigned int openMode;
    int f36E8, savedVoice;
};

extern const char s_sg01_b[1], s_sg02_b[1], s_sg03_b[1], s_sg04_a[1], s_sg04_b[1], s_point4[1], s_help[1],
    s_fmt_s_s_3[1], s_pak_2[1];
extern const ScreenStateFunc Sg_UpdateClose_method;
extern unsigned int g_SgPage1TextSizeReady, g_SgPage2TextSizeReady, g_SgPage3TextSizeReady, g_SgPage4TextSizeReady;
extern Pos2W g_SgPage1TextSize, g_SgPage2TextSize, g_SgPage3TextSize, g_SgPage4TextSize;
G SgEntry_Get(int);
int SgEntry_IsUnlockedByFlag71(int);
void Layout_ShowPartNamed(Layout *, const char *, int);
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);
int Layout_IsMotionStop(Layout *);
int Layout_Release(Layout *);
void Layout_SetFlags(Layout *, const char *);
void Layout_ClearFlags(Layout *, const char *);
void SgEntry_Dtor(G *, int);
}

inline int Current(Sg *sg)
{
    int r = 9;
    Q *q = &sg->q;
    int i = q->a;
    if (i >= 0 && i < sg->entryCount)
        r = sg->entryIds[i];
    return r;
}

inline void FreePool(SgFiles *pool)
{
    for (int i = 4; i >= 0; i--) {
        File_Free((void *)pool->text[i]);
        pool->text[i] = 0;
        pool->size[i] = 0;
    }
    if (pool->lines.data) {
        File_Free((void *)pool->lines.data);
        pool->lines.data = 0;
        pool->lines.size = 0;
    }
}

inline void Voice(Sound *sound, int v, int a, bool b, int c, int d)
{
    Sound_PlayVoice(sound, v, a, b, c, d);
}

inline void Help(Q &q, signed char n)
{
    q.e = n;
}

void Sg_UpdateProfile(Sg *sg, int arg1)
{
    Q q = sg->q;
    G g = SgEntry_Get(Sg_GetSelectedEntry(sg));
    if (Flag_Get(FLAG_GAME_CLEARED) && SgEntry_IsUnlockedByFlag71(Current(sg))) {
        g.f.d = 1;
        g.b = 3;
        g.f.e = 1;
    }
    Layout_ShowPartNamed(&sg->profileLayout, s_sg01_b, 1);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg02_b, 1);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg03_b, 1);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg04_a, 0);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg04_b, 0);
    Layout_ShowPartNamed(&sg->profileLayout, s_point4, 0);
    if (g.f.d) {
        int lv = g.b;
        if (lv >= 3) {
            Layout_ShowPartNamed(&sg->profileLayout, s_sg04_a, 1);
            Layout_ShowPartNamed(&sg->profileLayout, s_sg04_b, 1);
            Layout_ShowPartNamed(&sg->profileLayout, s_point4, 1);
            Layout_ShowPartNamed(&sg->profileLayout, s_sg03_b, 0);
            if (Sg_GetSelectedUnlockedIndex(sg) == 7)
                Layout_ShowPartNamed(&sg->profileLayout, s_help, 0);
        }
        if (lv >= 2)
            Layout_ShowPartNamed(&sg->profileLayout, s_sg02_b, 0);
        if (lv > 0)
            Layout_ShowPartNamed(&sg->profileLayout, s_sg01_b, 0);
    }
    Layout *layout;
    switch (sg->state) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Layout_PlayMotion(&sg->profileLayout, 1, 1, 0);
            Sg_SetPhase((ScreenState *)sg->seq, 1);
        } else if (MenuInput_IsCirclePressed(-1)) {
            Se_Play(SE_CONFIRM);
            switch (q.b) {
            case 0:
                Sg_SetPhase((ScreenState *)sg->seq, 3);
                break;
            case 1: {
                if (!g_SgPage1TextSizeReady) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    g_SgPage1TextSizeReady = 1;
                    g_SgPage1TextSize.x = w;
                    g_SgPage1TextSize.y = h;
                }
                int n = TextField_CalcHeight((int)sg->text0, 0x1C);
                ScrollBar_SetupEx(
                    (ScrollBar *)sg->scrollBar, 177.0f, n * g_SgPage1TextSize.y, 0xFFBEB450, n - 7, 0xFF323232, 1, 8);
                Pos2W o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos((ScrollBar *)sg->scrollBar, &o);
                ScrollBar_SetAdditive((ScrollBar *)sg->scrollBar);
                q.d = 0;
                Sg_SetPhase((ScreenState *)sg->seq, 8);
                break;
            }
            case 2: {
                if (!g_SgPage2TextSizeReady) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    g_SgPage2TextSizeReady = 1;
                    g_SgPage2TextSize.x = w;
                    g_SgPage2TextSize.y = h;
                }
                int n = TextField_CalcHeight((int)sg->text1, 0x1C);
                ScrollBar_SetupEx(
                    (ScrollBar *)sg->scrollBar, 177.0f, n * g_SgPage2TextSize.y, 0xFFBEB450, n - 7, 0xFF323232, 1, 8);
                Pos2W o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos((ScrollBar *)sg->scrollBar, &o);
                ScrollBar_SetAdditive((ScrollBar *)sg->scrollBar);
                Sg_SetPhase((ScreenState *)sg->seq, 13);
                q.d = 0;
                break;
            }
            case 3: {
                if (!g_SgPage3TextSizeReady) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    g_SgPage3TextSizeReady = 1;
                    g_SgPage3TextSize.x = w;
                    g_SgPage3TextSize.y = h;
                }
                int n = TextField_CalcHeight((int)sg->text2, 0x1C);
                ScrollBar_SetupEx(
                    (ScrollBar *)sg->scrollBar, 177.0f, n * g_SgPage3TextSize.y, 0xFFBEB450, n - 7, 0xFF323232, 1, 8);
                Pos2W o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos((ScrollBar *)sg->scrollBar, &o);
                ScrollBar_SetAdditive((ScrollBar *)sg->scrollBar);
                Sg_SetPhase((ScreenState *)sg->seq, 18);
                q.d = 0;
                break;
            }
            case 4: {
                if (!g_SgPage4TextSizeReady) {
                    float w = g_DefaultTextSize;
                    float h = w + 12.0f;
                    g_SgPage4TextSizeReady = 1;
                    g_SgPage4TextSize.x = w;
                    g_SgPage4TextSize.y = h;
                }
                int n = TextField_CalcHeight((int)sg->text3, 0x1C);
                ScrollBar_SetupEx(
                    (ScrollBar *)sg->scrollBar, 177.0f, n * g_SgPage4TextSize.y, 0xFFBEB450, n - 7, 0xFF323232, 1, 8);
                Pos2W o;
                o.x = 452.0f;
                o.y = 58.0f;
                ScrollBar_SetPos((ScrollBar *)sg->scrollBar, &o);
                ScrollBar_SetAdditive((ScrollBar *)sg->scrollBar);
                Sg_SetPhase((ScreenState *)sg->seq, 23);
                q.d = 0;
                break;
            }
            }
        } else {
            int n = g.b;
            if (n > 0) {
                int u = Sg_GetSelectedUnlockedIndex(sg);
                if (n == 3 && u == 8)
                    n = 4;
                MenuInput_SelectUpDownWrap((Selection *)&q.b, n, 0);
            }
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&sg->profileLayout)) {
            if (sg->openMode == 1) {
                Sg_SetState((ScreenState *)sg->seq, Sg_UpdateClose_method, 0);
            } else {
                Layout_PlayMotion(&sg->layout, 0, 1, 0);
                Sg_SetPhase((ScreenState *)sg->seq, 2);
            }
            Layout_Release(&sg->profileBarLayout);
            Layout_Release(&sg->profileLayout);
            FreePool(&g_SgFiles);
            TexBank_Free(0x265);
            ResTable_Remove(0x42C);
            LayoutRes_Unload(0x42C);
            const char *name = Sg_GetCharaPakName(sg, Sg_GetSelectedUnlockedIndex(sg));
            char buf[0x80];
            memset(buf, 0, 0x80);
            sprintf(buf, s_fmt_s_s_3, name, s_pak_2);
            Pak_Release((int)buf);
        }
        break;
    case 2:
        if (Layout_IsMotionStop(&sg->layout)) {
            sg->mode = 0;
            Layout_SetFlags(&sg->profileBarLayout, (const char *)g_LayoutHidden);
            Sg_SetPhase((ScreenState *)sg->seq, 0);
        }
        break;
    case 3:
        q.b = 0;
        q.c = 0;
        q.d = 0;
        q.e = -1;
        Layout_PlayMotion(&sg->layoutB0, 0, 1, 0);
        Layout_ClearFlags(&sg->layoutB0, (const char *)g_LayoutHidden);
        FadeRect_FadeIn((FadeRect *)sg->fade);
        Sg_SetPhase((ScreenState *)sg->seq, 4);
        {
            Atrac *atrac = &(*(Atrac *)&g_Sound->channels);
            sg->savedVoice = atrac->voiceId;
        }
        Sound_StopVoice(g_Sound, 0, 0x1E);
        break;
    case 4:
        if (Layout_IsMotionStop(&sg->layoutB0))
            Sg_SetPhase((ScreenState *)sg->seq, 5);
        break;
    case 5:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetPhase((ScreenState *)sg->seq, 6);
        } else if (MenuInput_IsCirclePressed(-1)) {
            int n = q.c;
            if (Sg_GetEntryText((int)sg, n, 0))
                Sg_PlayVoice(sg, n);
            else
                Se_Play(SE_REFUSED);
        } else {
            MenuInput_SelectUpDownWrap((Selection *)&q.c, 10, 0);
        }
        break;
    case 6:
        Layout_PlayMotion(&sg->layoutB0, 1, 1, 0);
        FadeRect_FadeOut((FadeRect *)sg->fade);
        Sg_SetPhase((ScreenState *)sg->seq, 7);
        break;
    case 7: {
        {
            Layout *layout = &sg->layoutB0;
            int e = Layout_IsMotionStop(layout);
            if (e) {
                Layout_SetFlags(layout, (const char *)g_LayoutHidden);
                Sg_SetPhase((ScreenState *)sg->seq, 0);
                int v = sg->savedVoice;
                if (v >= 0)
                    Voice(g_Sound, v, 0, 1, 0x1E, 0x7F);
            }
        }
        break;
    }
    case 8:
        Layout_PlayMotion(&sg->layout110, 0, 1, 0);
        Layout_ClearFlags(&sg->layout110, (const char *)g_LayoutHidden);
        FadeRect_FadeIn((FadeRect *)sg->fade);
        q.e = 0;
        Sg_SetPhase((ScreenState *)sg->seq, 9);
        break;
    case 9:
        if (Layout_IsMotionStop(&sg->layout110))
            Sg_SetPhase((ScreenState *)sg->seq, 10);
        break;
    case 10:
        if (MenuInput_IsCrossPressed(1))
            Sg_SetPhase((ScreenState *)sg->seq, 11);
        break;
    case 11:
        Layout_PlayMotion(&sg->layout110, 1, 1, 0);
        FadeRect_FadeOut((FadeRect *)sg->fade);
        Sg_SetPhase((ScreenState *)sg->seq, 12);
        break;
    case 12:
        if (Layout_IsMotionStop(&sg->layout110)) {
            Layout_SetFlags(&sg->layout110, (const char *)g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase((ScreenState *)sg->seq, 0);
        }
        break;
    case 13:
        Layout_PlayMotion(&sg->layout110, 0, 1, 0);
        Layout_ClearFlags(&sg->layout110, (const char *)g_LayoutHidden);
        FadeRect_FadeIn((FadeRect *)sg->fade);
        Help(q, 1);
        Sg_SetPhase((ScreenState *)sg->seq, 14);
        break;
    case 14:
        if (Layout_IsMotionStop(&sg->layout110))
            Sg_SetPhase((ScreenState *)sg->seq, 15);
        break;
    case 15:
        if (MenuInput_IsCrossPressed(1))
            Sg_SetPhase((ScreenState *)sg->seq, 16);
        break;
    case 16:
        Layout_PlayMotion(&sg->layout110, 1, 1, 0);
        FadeRect_FadeOut((FadeRect *)sg->fade);
        Sg_SetPhase((ScreenState *)sg->seq, 17);
        break;
    case 17:
        if (Layout_IsMotionStop(&sg->layout110)) {
            Layout_SetFlags(&sg->layout110, (const char *)g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase((ScreenState *)sg->seq, 0);
        }
        break;
    case 18:
        Layout_PlayMotion(&sg->layout110, 0, 1, 0);
        Layout_ClearFlags(&sg->layout110, (const char *)g_LayoutHidden);
        FadeRect_FadeIn((FadeRect *)sg->fade);
        Help(q, 2);
        Sg_SetPhase((ScreenState *)sg->seq, 19);
        break;
    case 19:
        if (Layout_IsMotionStop(&sg->layout110))
            Sg_SetPhase((ScreenState *)sg->seq, 20);
        break;
    case 20:
        if (MenuInput_IsCrossPressed(1))
            Sg_SetPhase((ScreenState *)sg->seq, 21);
        break;
    case 21:
        Layout_PlayMotion(&sg->layout110, 1, 1, 0);
        FadeRect_FadeOut((FadeRect *)sg->fade);
        Sg_SetPhase((ScreenState *)sg->seq, 22);
        break;
    case 22:
        if (Layout_IsMotionStop(&sg->layout110)) {
            Layout_SetFlags(&sg->layout110, (const char *)g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase((ScreenState *)sg->seq, 0);
        }
        break;
    case 23:
        Layout_PlayMotion(&sg->layout110, 0, 1, 0);
        Layout_ClearFlags(&sg->layout110, (const char *)g_LayoutHidden);
        FadeRect_FadeIn((FadeRect *)sg->fade);
        Help(q, 3);
        Sg_SetPhase((ScreenState *)sg->seq, 24);
        break;
    case 24:
        if (Layout_IsMotionStop(&sg->layout110))
            Sg_SetPhase((ScreenState *)sg->seq, 25);
        break;
    case 25:
        if (MenuInput_IsCrossPressed(1))
            Sg_SetPhase((ScreenState *)sg->seq, 26);
        break;
    case 26:
        Layout_PlayMotion(&sg->layout110, 1, 1, 0);
        FadeRect_FadeOut((FadeRect *)sg->fade);
        Sg_SetPhase((ScreenState *)sg->seq, 27);
        break;
    case 27:
        if (Layout_IsMotionStop(&sg->layout110)) {
            Layout_SetFlags(&sg->layout110, (const char *)g_LayoutHidden);
            q.e = -1;
            Sg_SetPhase((ScreenState *)sg->seq, 0);
        }
        break;
    }
    Sg_SetParam(sg->seq, (const SgParams *)&q);
    SgEntry_Dtor(&g, 2);
}
