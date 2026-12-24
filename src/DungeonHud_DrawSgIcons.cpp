#include "game/vec_copy.h"

struct Color {
    int word;
};

struct Surf {
    Pos2W pos;
    char p[0x10];
    Color color;
    int f24, f28;
    char q[0x10];
    int f3C, f40;
    virtual void v0();
    virtual void v1();

    void SetPos(const Pos2W &p) { pos = p; }

    void SetColor(int c) { color.word = c; }
};

struct R {
    int a, n, c;
    unsigned char ok, busy, x, y;
};

struct Obj {
    char pad00[0x48];
    void *statusMob;
    char pad4C[0x14];
    Surf items[3];
};

extern "C" {
extern const char *D_08A29414;
R SgList_GetCurrent(void);
void SgEntry_Dtor(R *, int);
void LayoutMob_GetPartPosNamed(void *, const char *, Pos2W *);
Color LayoutMob_GetPartColorNamed(void *, const char *);
void Surface_SetResource(Surf *, int);
}

extern "C" void DungeonHud_DrawSgIcons(Obj *dungeonHud)
{
    R s;
    s = SgList_GetCurrent();
    if (!s.ok) {
        SgEntry_Dtor(&s, 2);
        return;
    }
    if (s.busy) {
        SgEntry_Dtor(&s, 2);
        return;
    }
    int n = s.n;
    Pos2W p(0.0f, 0.0f);
    LayoutMob_GetPartPosNamed(dungeonHud->statusMob, D_08A29414, &p);
    Color c = LayoutMob_GetPartColorNamed(dungeonHud->statusMob, D_08A29414);

    for (int i = 0; i < sizeof(dungeonHud->items) / sizeof(dungeonHud->items[0]); i++) {
        if (i < n)
            Surface_SetResource(&dungeonHud->items[i], 0x100015);
        else
            Surface_SetResource(&dungeonHud->items[i], 0x100014);
        dungeonHud->items[i].SetPos(p);
        dungeonHud->items[i].SetColor(c.word);
        dungeonHud->items[i].v1();
        p.x += 13.0f;
    }
    SgEntry_Dtor(&s, 2);
}
