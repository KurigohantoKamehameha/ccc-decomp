#include "game/day_result.h"
#include "game/mob.h"

struct Sel {
    int group, level, value, flags;
    ~Sel();
};

extern "C" {
extern int g_RootTask;
extern const char D_089BC5E4[1], D_089BC608[1], D_089BC614[1], D_089BC61C[1], D_089BC624[1], D_089BC62C[1],
    D_089BC634[1], D_089BC63C[1], D_089BC644[1];
extern const char *D_08A294BC[2];
void FileBuf_Load(void *, const char *);
void *LayoutRes_Get(int, int);
Mob *Mob_CreateOrFail(int, void *, int, int, int);
void Task_AddChild(int, void *);
void Task_SetPriority(void *, int);
int Mob_FindPart(void *, const char *);
void Mob_SetPartFrame(void *, int, int);
void Mob_SetPartImage(void *, int, int, int);
void DayResult_SetCharaFaces(DayResult *);
void DayResult_SetNumberDigits(DayResult *);
Sel SgList_GetCurrent(void);
int LayoutMob_FindPart(Mob *, const char *);
void Layout_SetMobPartImage(Mob **, int, int);
void SgEntry_Dtor(void *, int);
}

inline Sel::~Sel()
{
    SgEntry_Dtor(this, 2);
}

inline void Set(DayResult *o, const char *n, int v)
{
    Layout_SetMobPartImage(((Mob **)&o->mob), LayoutMob_FindPart(((Mob *)o->mob), n), v);
}

extern "C" void DayResult_SetupMob(DayResult *dayResult)
{
    int i, p;
    FileBuf_Load(&dayResult->file, D_089BC5E4);
    dayResult->mob = (void *)(Mob_CreateOrFail(1, LayoutRes_Get(0x36, 1), -1, 0, 0));
    ((Mob *)((Mob *)dayResult->mob)->packs)->flags = 0x17;
    Task_AddChild(g_RootTask, dayResult);
    Task_SetPriority(dayResult, 7);
    p = Mob_FindPart(((Mob *)dayResult->mob)->layout, D_089BC608);
    if (p != -1) {
        Mob_SetPartFrame(((Mob *)dayResult->mob)->layout, p, 0x134);
        Mob_SetPartImage(((Mob *)dayResult->mob)->layout, p, 0, 0x134000C);
    }
    for (i = 0; i < 2; i++) {
        p = Mob_FindPart(((Mob *)dayResult->mob)->layout, D_08A294BC[i]);
        if (p != -1)
            Mob_SetPartImage(((Mob *)dayResult->mob)->layout, p, 0, -1);
    }
    DayResult_SetCharaFaces(dayResult);
    DayResult_SetNumberDigits(dayResult);
    Sel s = SgList_GetCurrent();
    int a = -1, b = -1, c = -1, d = -1;
    switch (s.value) {
    case -1:
        a = 0x11B0001;
        d = 0x11B0033;
        b = 0x11B001B;
        c = 0x11B001C;
        break;
    case -2:
        a = 0x11B0002;
        d = 0x11B0033;
        b = 0x11B001C;
        c = 0x11B001D;
        break;
    case -3:
        a = 0x11B0003;
        d = 0x11B0033;
        b = 0x11B001D;
        c = 0x11B001E;
        break;
    case -4:
        a = 0x11B0004;
        d = 0x11B0033;
        b = 0x11B001E;
        c = 0x11B001F;
        break;
    case -5:
        a = 0x11B0005;
        d = 0x11B0033;
        b = 0x11B001F;
        c = 0x11B0020;
        break;
    case -6:
        a = 0x11B0006;
        d = 0x11B0033;
        b = 0x11B0020;
        c = 0x11B0021;
        break;
    case -7:
        a = 0x11B0007;
        d = 0x11B0033;
        b = 0x11B0021;
        c = 0x11B0022;
        break;
    case -8:
        a = 0x11B0008;
        d = 0x11B0033;
        b = 0x11B0022;
        c = 0x11B0023;
        break;
    case -9:
        a = 0x11B0009;
        d = 0x11B0033;
        b = 0x11B0023;
        c = 0x11B0024;
        break;
    case -10:
        a = 0x11B000A;
        d = 0x11B0033;
        b = 0x11B0024;
        c = 0x11B0025;
        break;
    case -11:
        a = 0x11B000B;
        d = 0x11B0033;
        b = 0x11B0025;
        c = 0x11B0026;
        break;
    case -12:
        a = 0x11B000C;
        d = 0x11B0033;
        b = 0x11B0026;
        c = 0x11B0027;
        break;
    case -13:
        a = 0x11B000D;
        d = 0x11B0033;
        b = 0x11B0027;
        c = 0x11B0028;
        break;
    case -14:
        a = 0x11B000E;
        d = 0x11B0033;
        b = 0x11B0028;
        c = 0x11B0029;
        break;
    case -15:
        d = 0x11B0034;
        b = 0x11B0029;
        c = 0x11B002A;
        break;
    case -16:
        a = 0x11B0010;
        d = 0x11B0033;
        b = 0x11B002A;
        c = 0x11B002B;
        break;
    case -17:
        a = 0x11B0011;
        d = 0x11B0033;
        b = 0x11B002B;
        c = 0x11B002C;
        break;
    case -18:
        a = 0x11B0012;
        d = 0x11B0033;
        b = 0x11B002C;
        c = 0x11B002D;
        break;
    case -19:
        d = 0x11B0035;
        break;
    }
    Set(dayResult, D_089BC614, a);
    Set(dayResult, D_089BC61C, d);
    Set(dayResult, D_089BC624, b);
    Set(dayResult, D_089BC62C, c);
    int e = -1;
    switch (s.group) {
    case 0:
        e = 0x11B0013;
        break;
    case 1:
        e = 0x11B0014;
        break;
    case 2:
        e = 0x11B0015;
        break;
    case 3:
        e = 0x11B0016;
        break;
    case 4:
        e = 0x11B0017;
        break;
    case 5:
        e = 0x11B0018;
        break;
    case 7:
        e = 0x11B0019;
        break;
    case 8:
        break;
    }
    Set(dayResult, D_089BC634, e);
    int g = -1, f = -1;
    switch (s.level) {
    case 1:
        g = 0x11B002E;
        f = 0x11B002F;
        break;
    case 2:
        g = 0x11B002F;
        f = 0x11B0030;
        break;
    case 3:
        g = 0x11B0030;
        f = 0x11B0031;
        break;
    }
    Set(dayResult, D_089BC63C, g);
    Set(dayResult, D_089BC644, f);
}
