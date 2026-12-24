#include "game/layout.h"
#include "game/sg.h"

struct Res {
    int general, generalSize, records, recordsSize, extra, extraSize;
    int ids[5];
    int slots[5];
};

extern "C" {
extern Res g_SgFiles;
extern const char Sg_ReleasePack_method[1];
void ScrollBar_Release(void *);
void IntRing_Clear(void *);
void Layout_Release(Layout *);
void File_Free(int);
void FileRef_Free(void *);
void TexBank_Free(int);
void ResTable_Remove(int);
void LayoutRes_Unload(int);
void Sg_SetState(void *, const char *, int);

void Sg_Unload(Sg *sg)
{
    ScrollBar_Release(((char *)&sg->scrollBar));
    IntRing_Clear(((char *)&sg->rings[3]));
    IntRing_Clear(((char *)&sg->rings[2]));
    IntRing_Clear(((char *)&sg->rings));
    IntRing_Clear(((char *)&sg->rings[1]));
    Layout_Release(&sg->layout110);
    Layout_Release(&sg->layoutB0);
    Layout_Release(&sg->layout);
    File_Free(g_SgFiles.records);
    FileRef_Free(&g_SgFiles);
    g_SgFiles.general = 0;
    g_SgFiles.generalSize = 0;
    g_SgFiles.records = 0;
    g_SgFiles.recordsSize = 0;
    g_SgFiles.extra = 0;
    g_SgFiles.extraSize = 0;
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
    Sg_SetState(((char *)&sg->state), Sg_ReleasePack_method, 0);
}
}
