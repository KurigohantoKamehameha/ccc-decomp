#include "game/layout.h"
#include "game/gauge_funcs.h"
#include "game/flag_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/surface_funcs.h"
#include "game/selection_parts.h"
#include "game/sg_entry_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/chunk_funcs.h"
#include "game/main_menu_packs_funcs.h"
#include "game/chara_ids.h"

struct __attribute__((aligned(16))) Pos {
    float x, y;
    int z, w;

    Pos() {}

    Pos(float a, float b)
    {
        x = a;
        y = b;
    }

    Pos(const Pos &o)
    {
        x = o.x;
        y = o.y;
    }

    void Set(float a, float b)
    {
        x = a;
        y = b;
    }

    void Copy(const Pos &o)
    {
        x = o.x;
        y = o.y;
    }
};

struct Surf0 {
    Pos pos;
    char p[0x10];
    int color;
    int layer, priority;
    char q[0x10];
    int width, height;
    virtual void v0();
    virtual void v1();

    void SetPos(const Pos &p) { pos = p; }

    void Put(const Pos &p, int c)
    {
        pos = p;
        color = c;
        v1();
    }
};

struct Surf : Surf0 {};

struct Gauge {
    char p[0x40];
};

struct MainMenuView {
    char p[0x120];
    Layout l120, l180;
    Surf s1E0, s230, s280, s2D0, s320, s370;
    Gauge g3C0, g400, g440;
    char chunk[0xC];
    int selection;
    char q[0xC];
    unsigned char equipRequested;
};

struct R {
    int a, n, c;
    unsigned char ok, busy, x, y;
};
struct Info;

struct Stat {
    char p[0x48];
    int maxHp, maxMp, hp, mp;
};

struct Para {
    char p[0x12];
    short maxMp, mp;
};

struct Chara {
    char p[0x14];
    int money;
    char q[0xC50];
    Para master;
    char r[0x1D4];
    Stat servant;
};

struct Save {
    char p[0x24];
    int servantId;
    char q[0x34];
    Chara player;
};

extern "C" {
R SgList_GetCurrent(void);
extern Save g_Save;
extern const char *g_MainMenuMainTrigger00Part, *g_MainMenuMainServantImgPart, *g_MainMenuSharNo0001Part,
    *g_MainMenuMainMasterImgPart, *g_MainMenuSharNo0002Part, *g_MainMenuSharNo0100Part, *g_MainMenuMainMoneyPart,
    *g_MainMenuFont00Part, *g_MainMenuSharNo0000Part, *g_MainMenuMainHpGatePart, *g_MainMenuSharNo0001Part2,
    *g_MainMenuMainMpGage00Part, *g_MainMenuSharNo0002Part2, *g_MainMenuMainMpGage01Part;
extern const char s_main_comp[1], s_main_trigger[1], s_main_sgno[1], s_main_sg1[1], s_main_sg2[1], s_main_sg3[1],
    s_main_cgr_01[1];
extern int D_089B7B00[1], D_089B7B30[1];
void Layout_ShowPartNamed(Layout *, const char *, bool);
int Layout_GetPartPriorityNamed(Layout *, const char *);
void Layout_SetPartPriorityNamed(Layout *, const char *, int);
void Layout_SetPartNamed(Layout *, const char *, int);
LayoutColor Layout_GetPartColor(Layout *, int);
void Layout_SetPartColor(Layout *, int, LayoutColor);
void Layout_Draw(Layout *);
void Layout_GetPartPos(Layout *, int, Pos *);
LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
int Number_CountDigits(int);
void Layout_SetPartOffsetNamed(Layout *, const char *, Pos *);
void Layout_DrawText(Layout *, Pos *, Pos *, const char *, int, int, int);
void Number_DrawEx(int *, Pos *, Pos *, int, int, int, int, int, int, bool, int);
}

struct Info : R {
    Info() {}

    ~Info() { SgEntry_Dtor((AssetSelection *)this, 2); }
};

inline int Shade(LayoutColor &c)
{
    return c.rgba[1] << 8 | c.rgba[0] | c.rgba[2] << 16 | (c.rgba[3] < 0x96 ? c.rgba[3] << 24 : 0x96000000);
}

inline int Alpha(int k)
{
    return (k >> 24) & 0xFF;
}

inline void SetFade(Surf &s, int k)
{
    int a = Alpha(k);
    s.color = a << 24 | ((s.color >> 16) & 0xFF) << 16 | ((s.color >> 8) & 0xFF) << 8 | (s.color & 0xFF);
}

extern "C" void MainMenu_Draw(MainMenuView *menu)
{
    if (menu->equipRequested == 1) {
        Info st;
        *(R *)&st = SgList_GetCurrent();
        Layout *lay = &menu->l180;
        Layout_ShowPartNamed(lay, s_main_comp, false);
        Layout_ShowPartNamed(lay, s_main_trigger, false);
        Layout_ShowPartNamed(lay, s_main_sgno, false);
        int ok = st.ok, busy = st.busy;
        Layout *l2 = &menu->l120;
        if (ok == 1 && !busy) {
            int d = Layout_GetPartPriorityNamed(lay, g_MainMenuMainTrigger00Part) + 1;
            Layout_SetPartPriorityNamed(lay, s_main_comp, d);
            Layout_SetPartPriorityNamed(lay, s_main_trigger, d);
            Layout_SetPartPriorityNamed(lay, s_main_sgno, d);
            Layout_ShowPartNamed(lay, s_main_trigger, true);
            Layout_ShowPartNamed(lay, s_main_sgno, true);
            int n = st.n;
            switch (n) {
            case 0:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C0035);
                break;
            case 1:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C002D);
                break;
            case 2:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C002E);
                break;
            case 3:
                Layout_SetPartNamed(lay, s_main_sgno, 0x12C002F);
                Layout_ShowPartNamed(lay, s_main_comp, true);
                break;
            }
            int a = st.a;
            int id = a + 1;
            switch (a) {
            case 7:
                id = 7;
                break;
            case 8:
                id = 8;
                break;
            case 6:
                switch (g_Save.servantId) {
                case CHARA_SABER:
                    id = 10;
                    break;
                case CHARA_ARCHER:
                    id = 11;
                    break;
                case CHARA_CASTER:
                    id = 12;
                    break;
                case CHARA_GILGAMESH:
                    id = 13;
                    break;
                }
                break;
            }
            id *= 10;
            int fb = 9;
            int t1 = n > 0 ? id : -1;
            int t2 = n >= 2 ? id + 1 : -1;
            int t3 = n >= 3 ? id + 2 : -1;
            MainMenu_DrawTextAtPart((MainMenu *)menu, t1, fb, s_main_sg1);
            MainMenu_DrawTextAtPart((MainMenu *)menu, t2, fb, s_main_sg2);
            MainMenu_DrawTextAtPart((MainMenu *)menu, t3, fb, s_main_sg3);
        }
        {
            int part = Layout_FindPart(l2, (int)s_main_cgr_01);
            LayoutColor pc = Layout_GetPartColor(l2, part);
            if (Flag_Get(0x43)) {
                pc.rgba[0] = 0x1E;
                pc.rgba[1] = 0x5A;
                pc.rgba[2] = 0x52;
                Layout_SetPartColor(l2, part, pc);
            }
        }
        Layout_Draw(l2);
        if (ok == 1 && !busy) {
            Layout_Draw(lay);
            if (SgPack_IsLoaded()) {
                Surface_SetResource((Surface *)&menu->s370, SgPack_GetImage());
                int w = menu->s370.width, h = menu->s370.height;
                Pos p;
                Layout_GetPartPos(lay, Layout_FindPart(lay, (int)g_MainMenuMainTrigger00Part), &p);
                p.x -= (float)(w >> 1);
                p.y -= (float)(h >> 1);
                menu->s370.pos = p;
                menu->s370.priority = Layout_GetPartPriorityNamed(lay, g_MainMenuMainTrigger00Part);
                LayoutColor c = Layout_GetPartColorNamed(lay, g_MainMenuMainTrigger00Part);
                SetFade(menu->s370, c.word);
                Surface_Draw((Surface *)&menu->s370);
            }
        }
        if (MainMenuPacks_IsLoaded()) {
            Pos p;
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuMainServantImgPart), &p);
            Surface_SetResource((Surface *)&menu->s2D0, MainMenuPacks_GetPartnerImage());
            menu->s2D0.pos = p;
            menu->s2D0.priority = Layout_GetPartPriorityNamed(l2, g_MainMenuMainServantImgPart);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0001Part);
            menu->s2D0.color = c.word;
            Surface_Draw((Surface *)&menu->s2D0);
            {
                Pos p;
                Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuMainMasterImgPart), &p);
                Surface_SetResource((Surface *)&menu->s320, MainMenuPacks_GetPlayerImage());
                menu->s320.pos = p;
                menu->s320.priority = Layout_GetPartPriorityNamed(l2, g_MainMenuMainMasterImgPart);
                LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0002Part);
                menu->s320.color = c.word;
                Surface_Draw((Surface *)&menu->s320);
            }
        }
        {
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0100Part);
            int val = g_Save.player.money;
            int n = Number_CountDigits(val);
            Pos size(19.0f, 19.0f);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuSharNo0100Part), &p);
            p.x -= (float)n * size.x - size.y;
            Number_DrawEx(D_089B7B00, &size, &p, val, n - 1, 0, c.word, 1, 15, false, 0);
            Pos q((float)-n * 11.0f + 6.0f, 0.0f);
            Layout_SetPartOffsetNamed(l2, g_MainMenuMainMoneyPart, &q);
        }
        {
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuFont00Part);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuFont00Part), &p);
            p.x -= 8.0f;
            Pos size(15.0f, 15.0f);
            int id = menu->selection;
            if (id == 1 && Flag_Get(0x43))
                id = 5;
            Layout_DrawText(l2, &p, &size, (const char *)Chunk_Find(menu->chunk, id), c.word, 0, 3);
        }
        Chara *ch = &g_Save.player;
        Stat *stat = &ch->servant;
        Para *para = &ch->master;
        {
            int v1 = stat->maxHp, v2 = stat->hp;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuSharNo0000Part), &a);
            Pos b(a);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0000Part);
            t.x = a.x - 42.0f;
            t.y = a.y;
            menu->s1E0.pos = t;
            menu->s1E0.color = c.word;
            menu->s1E0.v1();
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(D_089B7B30, &t, &a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(D_089B7B30, &t, &b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, g_MainMenuMainHpGatePart, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuMainHpGatePart), &p);
            LayoutColor gc = Layout_GetPartColorNamed(l2, g_MainMenuMainHpGatePart);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            Gauge_SetRate(&menu->g3C0, r);
            Gauge_SetPos(&menu->g3C0, (const Pos2W *)&p);
            Gauge_SetColor(&menu->g3C0, gc.word);
            Gauge_Draw(&menu->g3C0);
        }
        {
            int v1 = stat->maxMp, v2 = stat->mp;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuSharNo0001Part2), &a);
            Pos b(a);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0001Part2);
            t.x = a.x - 42.0f;
            t.y = a.y;
            menu->s230.pos = t;
            menu->s230.color = c.word;
            menu->s230.v1();
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(D_089B7B30, &t, &a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(D_089B7B30, &t, &b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, g_MainMenuMainMpGage00Part, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuMainMpGage00Part), &p);
            LayoutColor gc = Layout_GetPartColorNamed(l2, g_MainMenuMainMpGage00Part);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            Gauge_SetRate(&menu->g400, r);
            Gauge_SetPos(&menu->g400, (const Pos2W *)&p);
            Gauge_SetColor(&menu->g400, gc.word);
            Gauge_Draw(&menu->g400);
        }
        {
            int v1 = para->maxMp, v2 = para->mp;
            Pos t;
            Pos a(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuSharNo0002Part2), &a);
            Pos b(a);
            LayoutColor c = Layout_GetPartColorNamed(l2, g_MainMenuSharNo0002Part2);
            t.x = b.x - 42.0f;
            t.y = b.y;
            menu->s280.pos = t;
            menu->s280.color = c.word;
            menu->s280.v1();
            Number_CountDigits(v1);
            a.x += -28.0f;
            a.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(D_089B7B30, &t, &a, v1, 3, 0, c.word, 1, 15, true, Shade(c));
            Number_CountDigits(v2);
            b.x -= 82.0f;
            b.y += 2.0f;
            t.x = 12.0f;
            t.y = 12.0f;
            Number_DrawEx(D_089B7B30, &t, &b, v2, 3, 0, c.word, 1, 15, true, Shade(c));
            Layout_ShowPartNamed(l2, g_MainMenuMainMpGage01Part, false);
            Pos p(0.0f, 0.0f);
            Layout_GetPartPos(l2, Layout_FindPart(l2, (int)g_MainMenuMainMpGage01Part), &p);
            LayoutColor gc = Layout_GetPartColorNamed(l2, g_MainMenuMainMpGage01Part);
            float r = v1 <= 0 ? 0.0f : (float)v2 / (float)v1;
            Gauge_SetRate(&menu->g440, r);
            Gauge_SetPos(&menu->g440, (const Pos2W *)&p);
            Gauge_SetColor(&menu->g440, gc.word);
            Gauge_Draw(&menu->g440);
        }
    }
    MainMenu_PollPacks();
}
