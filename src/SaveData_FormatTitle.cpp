#include "game/glyph_map_funcs.h"
#include "game/libc_funcs.h"
#include "game/save_data_funcs.h"
#include "game/var_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/font_globals.h"
#include "game/story_vars.h"

#ifdef __cplusplus
extern "C" {
#endif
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

extern int D_08B6C738;
extern Pair D_08B6C488[86];
extern const Pair D_08A1C588[86];
extern const char D_08A1D190[1], D_08A1D198[1], D_08A1D1A4[1], D_08A1D1A8[1], D_08A1D1B0[1], D_08A1D1BC[1],
    D_08A1D1C4[1], D_08A1D1CC[1], D_08A1D1D4[1], D_08A1D1DC[1], D_08A1D1E4[1], D_08A1D1EC[1], D_08A1D1F4[1],
    D_08A1D1FC[1], D_08A1D200[1];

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
    Pair *p = D_08B6C488;
    do {
        k++;
        if (p->id == id) {
            name = p->name;
            found = 1;
            break;
        }
        p++;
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
#ifdef __cplusplus
}
#endif
