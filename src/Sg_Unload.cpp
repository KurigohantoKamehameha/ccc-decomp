#include "game/layout.h"

struct Res { int f0, f4, f8, fC, f10, f14; int ids[5]; int slots[5]; };
struct Screen { char p0[0x50]; Layout a; Layout b; Layout c; char pad170[0xC0]; char seq[0xE0]; char label[0x3390]; char l2[0x10], l3[0x10], l1[0x10], l0[0x10]; };
extern "C" {
extern Res g_SgFiles;
extern const char Sg_ReleasePack_method[1];
void ScrollBar_Release(void *); void IntRing_Clear(void *); void Layout_Release(Layout *); void File_Free(int); void FileRef_Free(void *);
void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); void Sg_SetState(void *, const char *, int);
void Sg_Unload(Screen *s)
{
    ScrollBar_Release(s->label);
    IntRing_Clear(s->l0);
    IntRing_Clear(s->l1);
    IntRing_Clear(s->l2);
    IntRing_Clear(s->l3);
    Layout_Release(&s->c);
    Layout_Release(&s->b);
    Layout_Release(&s->a);
    File_Free(g_SgFiles.f8);
    FileRef_Free(&g_SgFiles);
    g_SgFiles.f0 = 0;
    g_SgFiles.f4 = 0;
    g_SgFiles.f8 = 0;
    g_SgFiles.fC = 0;
    g_SgFiles.f10 = 0;
    g_SgFiles.f14 = 0;
    for (unsigned int i = 0; i < 5; i++)
        g_SgFiles.ids[i] = 0;
    for (unsigned int i = 0; i < 5; i++)
        g_SgFiles.slots[i] = 0;
    TexBank_Free(0x258);
    ResTable_Remove(0x42D);
    ResTable_Remove(0x42B);
    ResTable_Remove(0x42A);
    ResTable_Remove(0x429);
    LayoutRes_Unload(0x42D);
    LayoutRes_Unload(0x42B);
    LayoutRes_Unload(0x42A);
    LayoutRes_Unload(0x429);
    Sg_SetState(s->seq, Sg_ReleasePack_method, 0);
}
}
