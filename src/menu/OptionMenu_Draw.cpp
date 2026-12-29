#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/chunk_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/option_menu_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
union Color {
    int word;
    unsigned char rgba[4];
};

struct Surf {
    Pos2W pos;
    char p[0x10];
    Color color;
    char q[0x10];
    int flags;
    char r[0xC];
    virtual ~Surf();
    virtual void Draw();
};

struct OptionMenu {
    char p[0x50];
    char lay[0x60], layB[0x60];
    Surf s110[10], s430[10], s750[2];
    char ind[0x60];
    char text[0xC];
    char state[0x18];
    int messageSpeed, voiceEnabled, bgmVolume, voiceVolume;
    char q[0xC];
    int cursor, helpChars, rates[2];
};

extern int g_OptionDigitImages[1];
extern const char s_font_00_5[1], s_opt_help_00[1];
extern const ScreenStateFunc OptionMenu_UpdateOpen_method;
extern const ScreenStateFunc OptionMenu_UpdateMain_method;
extern const ScreenStateFunc OptionMenu_UpdateClose_method;
extern const char *g_OptionMenuSharNo0101Part, *g_OptionMenuSharNo0100Part, *g_OptionMenuSharNo0103Part,
    *g_OptionMenuSharNo0102Part, *g_OptionMenuOptCgr00Part, *g_OptionMenuOptStg00Part, *g_OptionMenuOptCgr01Part,
    *g_OptionMenuOptStg03Part, *g_OptionMenuOptCgr02Part, *g_OptionMenuOptStg01Part, *g_OptionMenuOptCgr03Part,
    *g_OptionMenuOptStg02Part, *g_OptionMenuOptCgr04Part, *g_OptionMenuOptStg05Part, *g_OptionMenuOptCgr05Part,
    *g_OptionMenuOptStg06Part, *g_OptionMenuOptCgr07Part, *g_OptionMenuOptStg07Part, *g_OptionMenuOptCgr06Part;
int Number_CountDigits(int);
void Layout_GetPartPos(void *, int, Pos2W *);
Color Layout_GetPartColorNamed(void *, const char *);
void Layout_SetPartColorNamed(void *, const char *, Color);
Pos2W Vfpu_Vec2Add(const Pos2W *, const Pos2W *);
Pos2W Vfpu_Vec2Scale(const Pos2W *, float);
void Number_DrawEx(int *, Pos2W *, Pos2W *, int, int, int, int, int, int, bool, int);
void Layout_DrawWrappedText(void *, Pos2W *, Pos2W *, const char *, int, int, int, int, int, int, int);
void Layout_ShowPartNamed(void *, const char *, unsigned char);
void Layout_Draw(void *);
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = Add(a, b);
    return a;
}

inline Pos2W Scale(const Pos2W &a, float k)
{
    Pos2W r = Vfpu_Vec2Scale(&a, k);
    return r;
}

inline int Alpha(int k)
{
    return (k >> 24) & 0xFF;
}

inline void SetFade(Surf &s, int k)
{
    int a = Alpha(k);
    s.color.word =
        a << 24 | ((s.color.word >> 16) & 0xFF) << 16 | ((s.color.word >> 8) & 0xFF) << 8 | (s.color.word & 0xFF);
}

inline void SetRgb(Color &c, unsigned char r, unsigned char g, unsigned char b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Pc(Surf &a, const Color &c)
{
    a.color.word = c.word;
}

inline void PaintA(OptionMenu *optionMenu, const Color &c)
{
    Pc(optionMenu->s750[0], c);
    for (int i = 0; i < 10; i++)
        Pc(optionMenu->s430[i], c);
}

inline void PaintB(OptionMenu *optionMenu, const Color &c)
{
    Pc(optionMenu->s750[1], c);
    for (int i = 0; i < 10; i++)
        Pc(optionMenu->s110[i], c);
}

inline void Dark(Color &c)
{
    c.rgba[0] = 13;
    c.rgba[1] = 48;
    c.rgba[2] = 72;
}

void OptionMenu_Draw(OptionMenu *optionMenu)
{
    if (OptionMenu_IsState((ScreenState *)optionMenu->state, OptionMenu_UpdateOpen_method) ||
        OptionMenu_IsState((ScreenState *)optionMenu->state, OptionMenu_UpdateMain_method) ||
        OptionMenu_IsState((ScreenState *)optionMenu->state, OptionMenu_UpdateClose_method)) {
        {
            int v1 = optionMenu->bgmVolume;
            Pos2W p1(0.0f, 0.0f);
            int d1 = Number_CountDigits(v1);
            if (d1 == 2) {
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0101Part), &p1);
            } else if (d1 == 1) {
                Pos2W t;
                Pos2W a(0.0f, 0.0f);
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0100Part), &a);
                Pos2W b(0.0f, 0.0f);
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0101Part), &b);
                p1 = Scale(t = Add(a, b), 0.5f);
            }
            Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuSharNo0101Part);
            if (v1 > 0) {
                Pos2W z;
                p1.x += g_SmallDigitWidth * 2.0f;
                p1.x -= 3.0f;
                p1.y -= 2.0f;
                Color k;
                k.word = c1.word;
                if (optionMenu->cursor == 2)
                    SetRgb(k, 13, 48, 72);
                Number_DrawEx(g_OptionDigitImages, &(z = DigitSize()), &p1, v1, d1 - 1, 1, k.word, 1, 15, 0, 0);
                optionMenu->s750[0].flags |= g_SurfaceHidden;
            } else {
                optionMenu->s750[0].flags &= ~g_SurfaceHidden;
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0100Part), &p1);
                p1 += Pos2W(-10.0f, 0.0f);
                optionMenu->s750[0].pos = p1;
                SetFade(optionMenu->s750[0], c1.word);
            }
        }
        {
            int v2 = optionMenu->voiceVolume;
            Pos2W p2(0.0f, 0.0f);
            int d2 = Number_CountDigits(v2);
            if (d2 == 2) {
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0103Part), &p2);
            } else if (d2 == 1) {
                Pos2W t;
                Pos2W a(0.0f, 0.0f);
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0102Part), &a);
                Pos2W b(0.0f, 0.0f);
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0103Part), &b);
                p2 = Scale(t = Add(a, b), 0.5f);
            }
            Color c2 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuSharNo0103Part);
            if (v2 > 0) {
                Pos2W z;
                p2.x += g_SmallDigitWidth * 2.0f;
                p2.x -= 3.0f;
                p2.y -= 2.0f;
                Color k;
                k.word = c2.word;
                if (optionMenu->cursor == 3)
                    SetRgb(k, 13, 48, 72);
                Number_DrawEx(g_OptionDigitImages, &(z = DigitSize()), &p2, v2, d2 - 1, 1, k.word, 1, 15, 0, 0);
                optionMenu->s750[1].flags |= g_SurfaceHidden;
            } else {
                optionMenu->s750[1].flags &= ~g_SurfaceHidden;
                Layout_GetPartPos(
                    optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)g_OptionMenuSharNo0102Part), &p2);
                p2 += Pos2W(-10.0f, 0.0f);
                optionMenu->s750[1].pos = p2;
                SetFade(optionMenu->s750[1], c2.word);
            }
        }
        {
            Pos2W un;
            int i = optionMenu->messageSpeed << 1;
            int a = optionMenu->rates[i];
            int b = optionMenu->rates[i + 1];
            Pos2W pt(0.0f, 0.0f);
            Pos2W sz(g_DefaultTextSize, g_DefaultTextSize);
            const char *text = (const char *)Chunk_Find(optionMenu->text, optionMenu->cursor);
            Layout_GetPartPos(optionMenu->lay, Layout_FindPart(optionMenu->lay, (int)s_font_00_5), &pt);
            pt.x -= 8.0f;
            Layout_DrawWrappedText(optionMenu->lay, &pt, &sz, text, a, b, optionMenu->helpChars, 0x50, -1, 0, 3);
            int &fr = optionMenu->helpChars;
            fr++;
            const char *nm = s_opt_help_00;
            if (optionMenu->cursor == 7)
                Layout_ShowPartNamed(optionMenu->lay, nm, 0);
            else
                Layout_ShowPartNamed(optionMenu->lay, nm, 1);
        }
    }
    if (optionMenu->cursor != 2) {
        Color c = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCsr01Part);
        int k = c.rgba[3] << 24 | 0x71F7FF;
        c.word = k;
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCsr01Part, c);
        PaintA(optionMenu, c);
    }
    if (optionMenu->cursor != 3) {
        Color c = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCsr02Part);
        int k = c.rgba[3] << 24 | 0x71F7FF;
        c.word = k;
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCsr02Part, c);
        PaintB(optionMenu, c);
    }
    switch (optionMenu->cursor) {
    case 0: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr00Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr00Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg00Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg00Part, c1);
        break;
    }
    case 1: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr01Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr01Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg03Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg03Part, c1);
        break;
    }
    case 2: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr02Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr02Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg01Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg01Part, c1);
        PaintA(optionMenu, c0);
        break;
    }
    case 3: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr03Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr03Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg02Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg02Part, c1);
        PaintB(optionMenu, c0);
        break;
    }
    case 4: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr04Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr04Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg05Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg05Part, c1);
        break;
    }
    case 5: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr05Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr05Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg06Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg06Part, c1);
        break;
    }
    case 6: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr07Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr07Part, c0);
        Color c1 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg07Part);
        Dark(c1);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptStg07Part, c1);
        break;
    }
    case 7: {
        Color c0 = Layout_GetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr06Part);
        Dark(c0);
        Layout_SetPartColorNamed(optionMenu->lay, g_OptionMenuOptCgr06Part, c0);
        break;
    }
    }
    Layout_Draw(optionMenu->lay);
    Layout_Draw(optionMenu->layB);
    MenuIndicator_Draw((Layout *)optionMenu->ind);
    for (int i = 0; i < 10; i++) {
        optionMenu->s110[i].Draw();
        optionMenu->s430[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        optionMenu->s750[i].Draw();
}
