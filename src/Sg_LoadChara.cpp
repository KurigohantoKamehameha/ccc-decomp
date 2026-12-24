#include "game/vec.h"
#include "game/layout.h"
#include "game/sg.h"
#include "game/file_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/res_table_funcs.h"
#include "game/sg_chara_funcs.h"
#include "game/sg_funcs.h"
#include "game/tex_bank_funcs.h"
extern "C" {
typedef bool T;

struct Files {
    char p[0x10];
    void *lines;
    int linesSize;
    void *text[5];
    int size[5];
};

extern Files g_SgFiles;
extern int g_LayoutHidden;
void SgLines_Clear(void *);
}

inline void Clear(Files *d)
{
    for (int i = 4; i >= 0; i--) {
        File_Free(d->text[i]);
        d->text[i] = 0;
        d->size[i] = 0;
    }
    if (d->lines) {
        File_Free(d->lines);
        d->lines = 0;
        d->linesSize = 0;
    }
}

bool Sg_LoadChara(Sg *sg, int id)
{
    const char *dat = (const char *)SgChara_MakeDatPath(sg, id);
    const char *mob = (const char *)SgChara_MakeMobPath(sg, id);
    const char *txb = (const char *)SgChara_MakeTxbPath(sg, id);
    const char *bin = (const char *)SgChara_MakeBinPath(sg, id);
    const char *t1 = (const char *)SgChara_MakeText1Path(sg, id);
    const char *t2 = (const char *)SgChara_MakeText2Path(sg, id);
    const char *t3 = (const char *)SgChara_MakeText3Path(sg, id);
    const char *t4 = (const char *)SgChara_MakeText4Path(sg, id);
    const char *ex = (const char *)SgChara_MakeTextExPath(sg, id);
    if (!dat || !mob || !txb || !bin || !t1 || !t2 || !t3 || !t4)
        return 0;
    Files *d = &g_SgFiles;
    Clear(d);
    d->lines = File_Load(bin, 0, &d->linesSize, -1, 0, 0);
    d->text[0] = File_Load(t1, 0, &d->size[0], -1, 0, 0);
    d->text[1] = File_Load(t2, 0, &d->size[1], -1, 0, 0);
    d->text[2] = File_Load(t3, 0, &d->size[2], -1, 0, 0);
    d->text[3] = File_Load(t4, 0, &d->size[3], -1, 0, 0);
    if (id == 8) {
        d->text[4] = File_Load(ex, 0, &d->size[4], -1, 0, 0);
    } else {
        d->text[4] = 0;
        d->size[4] = 0;
    }
    if (LayoutRes_Load(dat, 0x42C, (void *)1) && ResTable_Add(mob, 0x42C) && TexBank_Load((char *)txb, 0x265, 0) && d->lines &&
        d->linesSize == 0x580 && d->text[0] && d->size[0] == 0x800 && d->text[1] && d->size[1] == 0x800 && d->text[2] &&
        d->size[2] == 0x800 && d->text[3] && d->size[3] == 0x800 && LayoutRes_CenterScripts(0x42C)) {
        Vec2A pos;
        SgParams m(sg->params);
        m.menuRow = 0;
        Sg_SetParam(((char *)&sg->state), &m);
        Layout_Setup(&sg->profileLayout, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_PlayMotion(&sg->profileLayout, 0, 1, 0);
        Layout *l = (Layout *)((char *)&sg->profileBarLayout);
        Layout_Setup(l, 0x42D, 0x42D, 0x265, 0, 1);
        pos.x = -30.0f;
        pos.y = -11.0f;
        Layout_SetAllPartOffsets(l, (const Vec2 *)&pos);
        Layout_SetFlags(l, g_LayoutHidden);
        Layout_TryPlayMotion(l, 6, 1, 0);
        SgLines_Clear(((char *)&sg->lines));
        memcpy(((char *)&sg->lines), d->lines, d->linesSize);
        memcpy(((char *)&sg->texts), d->text[0], d->size[0]);
        memcpy(((char *)&sg->texts[1]), d->text[1], d->size[1]);
        memcpy(((char *)&sg->texts[2]), d->text[2], d->size[2]);
        memcpy(((char *)&sg->texts[3]), d->text[3], d->size[3]);
        if (d->text[4] && d->size[4])
            memcpy(((char *)&sg->texts[4]), d->text[4], d->size[4]);
        sg->mode = 1;
        Layout_ClearFlags(l, g_LayoutHidden);
        return 1;
    }
    return 0;
}
