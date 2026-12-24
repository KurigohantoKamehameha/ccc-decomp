#include "game/save.h"
#include "game/glyph_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_data_funcs.h"
#include "game/var_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/font_globals.h"
#include "game/story_vars.h"

typedef unsigned long long u64;

extern "C" {
extern char D_08A1D0A8[1], D_08A1D0E8[1], D_08A1D110[1], D_08A1D12C[1], D_08A1D130[1], D_08A1D134[1], D_08A1D140[1],
    D_08A1D14C[1], D_08A1D158[1], D_08A1D168[1];
extern const u64 D_08A1D178, D_08A1D180, D_08A1D188, D_08A1D218, D_08A1D220, D_08A1D228;
}

static inline u64 Clamp(u64 v, u64 lo, u64 hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

void SaveData_FormatDetail(void *self, char *out, Save *o)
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
    u64 h = o->playTime / D_08A1D178 / D_08A1D180;
    int low = h < D_08A1D218;
    title = o->familyName;
    if (low)
        hours = D_08A1D218;
    else
        hours = D_08A1D220 < h ? D_08A1D220 : h;
    mins = Clamp(o->playTime / D_08A1D178 % D_08A1D180 / D_08A1D188, D_08A1D218, D_08A1D228);
    flag = Var_Get(VAR_CHAPTER);
    if (!title[0] || SaveData_IsClearData()) {
        sprintf(text, brief, hours, mins);
    } else if (!flag) {
        sprintf(text, mid, title, o->givenName, sexes[o->playerProfile], o->nickName, hours, mins);
    } else {
        int cls = o->servantId;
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
            sprintf(text, full, title, o->givenName, sexes[o->playerProfile], o->nickName, o->servantLevel, names[idx],
                hours, mins);
        } else {
            sprintf(text, mid, title, o->givenName, sexes[o->playerProfile], o->nickName, hours, mins);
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
