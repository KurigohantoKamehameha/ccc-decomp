#include "game/file_funcs.h"
#include "game/font_globals.h"
#include "game/glyph_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/save_data_funcs.h"
#include "game/save_data_globals.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char D_08A29B18[1];
extern char D_08A1D0A8[1];
extern char D_08A1D0E8[1];
extern char D_08A1D110[1];
extern char D_08A1D12C[1];
extern char D_08A1D130[1];
extern char D_08A1D134[1];
extern char D_08A1D140[1];
extern char D_08A1D14C[1];
extern char D_08A1D158[1];
extern char D_08A1D168[1];
extern int D_08B6C738;
extern const char D_08A1D190[1];
extern const char D_08A1D198[1];
extern const char D_08A1D1A4[1];
extern const char D_08A1D1A8[1];
extern const char D_08A1D1B0[1];
extern const char D_08A1D1BC[1];
extern const char D_08A1D1C4[1];
extern const char D_08A1D1CC[1];
extern const char D_08A1D1D4[1];
extern const char D_08A1D1DC[1];
extern const char D_08A1D1E4[1];
extern const char D_08A1D1EC[1];
extern const char D_08A1D1F4[1];
extern const char D_08A1D1FC[1];
extern const char D_08A1D200[1];
}

void SaveData_SetIsClearData(unsigned char x)
{
    g_IsClearData = x;
}

unsigned char SaveData_IsClearData(void)
{
    return g_IsClearData;
}

void SaveData_SetNameShift(unsigned char x)
{
    g_NameShift = x;
}

unsigned char SaveData_GetNameShift(void)
{
    return g_NameShift;
}

struct S1;

struct S1 {
    char pad0[0x4];
    int language;
    int buttonSwap;
    int graphicsThread;
    int accessThread;
    int fontThread;
    int soundThread;
};

void SaveData_SetSystemParams(int p0, Param *param)
{
    S1 *p1 = (S1 *)param;
    p1->language = 0;
    p1->buttonSwap = 0;
    p1->graphicsThread = 0x12;
    p1->accessThread = 0x14;
    p1->fontThread = 0x13;
    p1->soundThread = 0x11;
}

void SaveData_LoadIconFile(unsigned int param_1, int param_2, unsigned int param_3)
{
    File_Load(D_08A29B18 + param_2 * 0xff, 0, (int *)param_3, 0xffffffff, 0, 0);
}

void SaveData_FormatSfo(int *param_1, int param_2)
{
    int iVar1;
    unsigned char auStack_10[4];

    iVar1 = *param_1;
    SaveData_FormatTitle((unsigned int)auStack_10, (char *)(param_2 + 0x100), (void *)(iVar1 + 8));
    SaveData_FormatDetail(auStack_10, (char *)(param_2 + 0x180), (Save *)(unsigned int *)(iVar1 + 8));
}

typedef unsigned long long u64;

extern "C" {
extern const u64 D_08A1D178;
extern const u64 D_08A1D180;
extern const u64 D_08A1D188;
extern const u64 D_08A1D218;
extern const u64 D_08A1D220;
extern const u64 D_08A1D228;
}

static inline u64 Clamp(u64 v, u64 lo, u64 hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

void SaveData_FormatDetail(void *self, char *out, Save *save)
{
    u64 pad[2];
    u64 *pp = pad;
    const char *full = D_08A1D0A8;
    const char *mid = D_08A1D0E8;
    const char *brief = D_08A1D110;
    const char *sexes[2] = {D_08A1D12C, D_08A1D130};
    const char *names[5] = {D_08A1D134, D_08A1D140, D_08A1D14C, D_08A1D158, D_08A1D168};
    char text[1024];
    char conv[1024];
    int len;
    char *title;
    char *s;
    char *d;
    int hours, mins, flag;
    char c;
    u64 h = save->playTime / D_08A1D178 / D_08A1D180;
    int low = h < D_08A1D218;
    title = save->familyName;
    if (low)
        hours = D_08A1D218;
    else
        hours = D_08A1D220 < h ? D_08A1D220 : h;
    mins = Clamp(save->playTime / D_08A1D178 % D_08A1D180 / D_08A1D188, D_08A1D218, D_08A1D228);
    flag = Var_Get(VAR_CHAPTER);
    if (!title[0] || SaveData_IsClearData()) {
        sprintf(text, brief, hours, mins);
    } else if (!flag) {
        sprintf(text, mid, title, save->givenName, sexes[save->playerProfile], save->nickName, hours, mins);
    } else {
        int cls = save->servantId;
        if (cls == 0x11 || cls == 0x12 || cls == 0x13 || cls == 0x14 || cls == 0x26) {
            int idx = 0;
            switch (cls) {
            case 0x12:
                idx = 1;
                break;
            case 0x13:
                idx = 2;
                break;
            case 0x14:
                idx = 3;
                break;
            case 0x26:
                idx = 4;
                break;
            }
            sprintf(text, full, title, save->givenName, sexes[save->playerProfile], save->nickName, save->servantLevel,
                names[idx], hours, mins);
        } else {
            sprintf(text, mid, title, save->givenName, sexes[save->playerProfile], save->nickName, hours, mins);
        }
    }
    s = text;
    d = conv;
    sceVfpuMemset((unsigned char *)conv, 0, 1024);
    for (c = *s; c;) {
        if ((c & 0xFF) < 0x80) {
            *d++ = c;
            c = *++s;
        } else {
            GlyphMap_GetUtf8((int)((char *)&g_GlyphMap1), (unsigned char)c << 8 | (unsigned char)s[1], d, &len);
            if (len == 1)
                s++;
            else
                s += 2;
            c = *s;
            d += len;
        }
    }
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)conv, 1024);
}

typedef struct Pair {
    int id;
    const char *name;
} Pair;

typedef struct Obj {
    char p0[0x5C];
    int flags;
    int f60;
    int id;
} Obj;

extern "C" {
extern Pair D_08B6C488[86];
extern const Pair D_08A1C588[86];
}

void SaveData_FormatTitle(int unused, char *out, void *o)
{
    const char *fc, *fa, *fb, *fd;
    const char *names[9];
    char buf[0x80];
    char conv[0x80];
    int n;
    int no, i, found, id;
    const char *name;
    char *s, *d;
    int c;
    if (!D_08B6C738) {
        D_08B6C738 = 1;
        for (i = 0; i < 86; i++)
            D_08B6C488[i] = D_08A1C588[i];
    }
    fa = D_08A1D190;
    fb = D_08A1D198;
    fc = D_08A1D1A4;
    fd = D_08A1D1A8;
    names[0] = D_08A1D1B0;
    names[1] = D_08A1D1BC;
    names[2] = D_08A1D1C4;
    names[3] = D_08A1D1CC;
    names[4] = D_08A1D1D4;
    names[5] = D_08A1D1DC;
    names[6] = D_08A1D1E4;
    names[7] = D_08A1D1EC;
    names[8] = D_08A1D1F4;
    no = Var_Get(VAR_CHAPTER);
    id = ((Obj *)o)->id;
    name = D_08A1D1FC;
    found = 0;
    unsigned int k = 0;
    Pair *pair = D_08B6C488;
    do {
        k++;
        if (pair->id == id) {
            name = pair->name;
            found = 1;
            break;
        }
        pair++;
    } while (k < 86);
    if (SaveData_IsClearData())
        sprintf(buf, D_08A1D200);
    else if (SaveData_GetNameShift()) {
        if (no == 4)
            no = 8;
        else if (no == 8)
            no = 5;
        else if (no != 7)
            no++;
        if (((Obj *)o)->flags & 4)
            sprintf(buf, fd, names[no]);
        else
            sprintf(buf, fc, names[no]);
    } else {
        if (found) {
            if (((Obj *)o)->flags & 4)
                sprintf(buf, fb, names[no], name);
            else
                sprintf(buf, fa, names[no], name);
        } else {
            if (((Obj *)o)->flags & 4)
                sprintf(buf, fd, names[no]);
            else
                sprintf(buf, fc, names[no]);
        }
    }
    s = buf;
    d = conv;
    sceVfpuMemset((unsigned char *)d, 0, 0x80);
    while ((c = *s) != 0) {
        if ((c & 0xFF) < 0x80) {
            *d = *s;
            s++;
            c = *s;
            d++;
            continue;
        } else {
            GlyphMap_GetUtf8((int)((char *)&g_GlyphMap1), (short)((unsigned char)*s << 8 | (unsigned char)s[1]), d, &n);
            if (n == 1)
                s++;
            else
                s += 2;
            d += n;
        }
    }
    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)conv, 0x80);
}
