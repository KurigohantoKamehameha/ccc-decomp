#include "game/vec.h"
#include "game/layout.h"

extern "C" {
typedef bool T;
struct Info { int a, b, c, d, e; unsigned char f, g, h, i; Info(const Info &o) { a = o.a; b = o.b; c = o.c; d = o.d; e = o.e; f = o.f; g = o.g; h = o.h; i = o.i; } };
struct Files { char p[0x10]; void *f10; int f14; void *text[5]; int size[5]; };
struct S { char p[0x170]; char l170[0x60]; char l1D0[0x60]; char seq[0x14]; Info info; char q[0x5C4]; char f820[0x580]; char fDA0[0x800]; char f15A0[0x800]; char f1DA0[0x800]; char f25A0[0x800]; char f2DA0[0x940]; int f36E0; };
extern Files D_08B65540; extern int g_LayoutHidden;
const char *SgChara_MakeDatPath(S *, int); const char *SgChara_MakeMobPath(S *, int); const char *SgChara_MakeTxbPath(S *, int); const char *SgChara_MakeBinPath(S *, int); const char *SgChara_MakeText1Path(S *, int); const char *SgChara_MakeText2Path(S *, int); const char *SgChara_MakeText3Path(S *, int); const char *SgChara_MakeText4Path(S *, int); const char *SgChara_MakeTextExPath(S *, int);
void File_Free(void *); void *File_Load(const char *, int, int *, int, int, int); int LayoutRes_Load(const char *, int, int); int ResTable_Add(const char *, int); int TexBank_Load(const char *, int, int); int LayoutRes_CenterScripts(int); void Sg_SetParam(void *, Info *);
void Layout_Setup(void *, int, int, int, T, T); void Layout_PlayMotion(void *, int, T, T); void Layout_SetAllPartOffsets(void *, Vec2A *); void Layout_SetFlags(void *, int); void Layout_ClearFlags(void *, int); void Layout_TryPlayMotion(void *, int, T, T); void func_0889D348(void *); void *memcpy(void *, const void *, unsigned int);
}
inline void Clear(Files *d)
{
    for (int i = 4; i >= 0; i--) {
        File_Free(d->text[i]);
        d->text[i] = 0;
        d->size[i] = 0;
    }
    if (d->f10) {
        File_Free(d->f10);
        d->f10 = 0;
        d->f14 = 0;
    }
}
extern "C" bool func_088A219C(S *s, int id)
{
    const char *dat = SgChara_MakeDatPath(s, id);
    const char *mob = SgChara_MakeMobPath(s, id);
    const char *txb = SgChara_MakeTxbPath(s, id);
    const char *bin = SgChara_MakeBinPath(s, id);
    const char *t1 = SgChara_MakeText1Path(s, id);
    const char *t2 = SgChara_MakeText2Path(s, id);
    const char *t3 = SgChara_MakeText3Path(s, id);
    const char *t4 = SgChara_MakeText4Path(s, id);
    const char *ex = SgChara_MakeTextExPath(s, id);
    if (!dat || !mob || !txb || !bin || !t1 || !t2 || !t3 || !t4)
        return 0;
    Files *d = &D_08B65540;
    Clear(d);
    d->f10 = File_Load(bin, 0, &d->f14, -1, 0, 0);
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
    if (LayoutRes_Load(dat, 0x42C, 1) && ResTable_Add(mob, 0x42C) && TexBank_Load(txb, 0x265, 0) && d->f10 && d->f14 == 0x580 && d->text[0] && d->size[0] == 0x800 && d->text[1] && d->size[1] == 0x800 && d->text[2] && d->size[2] == 0x800 && d->text[3] && d->size[3] == 0x800 && LayoutRes_CenterScripts(0x42C)) {
        Vec2A pos;
        Info m(s->info);
        m.b = 0;
        Sg_SetParam(s->seq, &m);
        Layout_Setup(s->l170, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_PlayMotion(s->l170, 0, 1, 0);
        Layout *l = (Layout *)s->l1D0;
        Layout_Setup(l, 0x42D, 0x42D, 0x265, 0, 1);
        pos.x = -30.0f;
        pos.y = -11.0f;
        Layout_SetAllPartOffsets(l, &pos);
        Layout_SetFlags(l, g_LayoutHidden);
        Layout_TryPlayMotion(l, 6, 1, 0);
        func_0889D348(s->f820);
        memcpy(s->f820, d->f10, d->f14);
        memcpy(s->fDA0, d->text[0], d->size[0]);
        memcpy(s->f15A0, d->text[1], d->size[1]);
        memcpy(s->f1DA0, d->text[2], d->size[2]);
        memcpy(s->f25A0, d->text[3], d->size[3]);
        if (d->text[4] && d->size[4])
            memcpy(s->f2DA0, d->text[4], d->size[4]);
        s->f36E0 = 1;
        Layout_ClearFlags(l, g_LayoutHidden);
        return 1;
    }
    return 0;
}
