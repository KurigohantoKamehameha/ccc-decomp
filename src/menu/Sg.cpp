#include "game/sg.h"
#include "game/array_funcs.h"
#include "game/byte_flag.h"
#include "game/chara_ids.h"
#include "game/event_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/gfx_funcs.h"
#include "game/int_ring_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_parts.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/osioki.h"
#include "game/osioki_funcs.h"
#include "game/pak_funcs.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/selection_parts.h"
#include "game/sg_asset_funcs.h"
#include "game/sg_asset_globals.h"
#include "game/sg_chara_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_files.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"
#include "game/sg_item_funcs.h"
#include "game/sg_lines_funcs.h"
#include "game/sg_list.h"
#include "game/sg_list_funcs.h"
#include "game/sg_screen_funcs.h"
#include "game/sg_state_funcs.h"
#include "game/sg_text_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/story_flags.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern char g_SgDatPath[];
extern char g_SgTxbPath[];
extern const char *g_SgSelect00Part;
extern const char *g_SgCursol00Part;
extern const char *g_SgFont00Part;
extern const char *g_SgFrameParts[9];
extern const char *g_SgProfileParts[10];
extern const char *g_SgProfileFontParts[11];
extern const char *g_SgProfileUnderParts[11];
extern const char *g_SgProfileTitleParts[11];
extern int g_SgProfileScaleReady;
extern int g_SgProfileTextSizeReady;
extern Pos2W g_SgProfileScale;
extern Pos2W g_SgProfileTextSize;
extern Vec2 g_SgTextSize;
extern const char *g_SgPakExt;
extern const char s_sg_unknown_name[1], s_chr_bg00_00[1], s_select[1], s_font_00_7[1], s_font_01_2[1],
    s_interface_sg_sgselect_dat[1], s_interface_sg_sg_prof_dat[1], s_interface_sg_sg_details_dat[1],
    s_interface_sg_sg_cursol_dat[1], s_interface_sg_sgselect_mob[1], s_interface_sg_sg_prof_mob[1],
    s_interface_sg_sg_details_mob[1], s_interface_sg_sg_mot_mob_2[1], s_interface_sg_sgselect_tex_txb[1],
    s_interface_sg_0000_bin[1], s_chr_img[1];
extern ScreenStateFunc Sg_NoState_method;
extern char s_ssg_s_dat[], s_interface_sg[], s_ssg_s_txb[], s_pack_sg[1], s_pack_sg_pak[], s_profile[1], s_sg01_a[1],
    s_sg02_a[1], s_sg03_a[1], s_sg04_a[1], s_pack_sg_chr_kia[1], s_pack_sg_chr_ksk[1], s_pack_sg_chr_ner[1],
    s_pack_sg_chr_emi[1], s_pack_sg_chr_tam[1], s_pack_sg_chr_gil[1], s_pack_sg_chr_mll[1], s_pack_sg_chr_eli[1],
    s_pack_sg_chr_zin[1], s_pack_sg_chr_psl[1], s_pack_sg_chr_ran[1], s_pack_sg_chr_rin[1], s_rin[1], s_ran[1],
    s_psl[1], s_zin[1], s_eli[1], s_mll_2[1], s_ner[1], s_emi[1], s_tam[1], s_gil[1], s_ksk[1], s_kia[1];
extern const ScreenStateFunc Sg_UpdateOpen_method, Sg_LoadAssets_method, Sg_Unload_method, Sg_ReleasePack_method,
    Sg_Finish_method, Sg_UpdateMain_method, Sg_UpdateClose_method;
}

void *Sg_MakeDatPath(Osioki *osioki, int arg1)
{
    Osioki *sg = osioki;
    int result = (int)Osioki_GetCharaCode(sg, sg->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgDatPath), 0, 0x40);
    sprintf((char *)(&g_SgDatPath), (const char *)(&s_ssg_s_dat), (&s_interface_sg), result);
    return (&g_SgDatPath);
}

void *Sg_MakeTxbPath(Osioki *osioki, int arg1)
{
    Osioki *sg = osioki;
    int result = (int)Osioki_GetCharaCode(sg, sg->charaId);
    if (result == 0) {
        return 0;
    }
    memset((&g_SgTxbPath), 0, 0x40);
    sprintf((char *)(&g_SgTxbPath), (const char *)(&s_ssg_s_txb), (&s_interface_sg), result);
    return (&g_SgTxbPath);
}

bool Sg_Open(int a, int b)
{
    if (!g_Sg) {
        Sg *r = 0;
        Sg *p = (Sg *)Mem_New(0x3700);
        if (p) {
            Sg_Ctor((Sg *)p, a, b);
            r = p;
        }
        g_Sg = (Sg *)r;
    }
    return g_Sg != 0;
}

void Sg_Close(void)
{
    if (g_Sg) {
        g_Sg->done = 1;
        g_Sg = 0;
    }
}

int Sg_IsDone(void)
{
    return (*(unsigned int *)&g_Sg) < 1;
}

typedef struct Q Q;

unsigned char Sg_IsReady(void)
{
    Sg *t = (Sg *)g_Sg;
    if (!t)
        return 0;
    SgParams *q = &t->params;
    int r = 0;
    if (Sg_IsState((ScreenState *)&t->state, Sg_UpdateOpen_method) != 0 && q->started == 0)
        r = 1;
    return r;
}

void Sg_Start(void)
{
    if (g_Sg) {
        SgParams p;
        struct Sg *sg = g_Sg;
        p.entry = sg->params.entry;
        p.menuRow = sg->params.menuRow;
        p.voiceRow = sg->params.voiceRow;
        p.scroll = sg->params.scroll;
        p.textPage = sg->params.textPage;
        p.started = sg->params.started;
        p.finished = sg->params.finished;
        p.f16 = sg->params.f16;
        p.imageShown = sg->params.imageShown;
        p.started = 1;
        Sg_SetParam(&sg->state, &p);
    }
}

void Sg_Dtor(Sg *sg, int f)
{
    if (sg) {
        sg->vtable = (void *)Sg_vtable;
        Event_ClearCurrentBusy();
        IntRing_Dtor(&sg->rings[3], 2);
        IntRing_Dtor(&sg->rings[2], 2);
        IntRing_Dtor(&sg->rings[1], 2);
        IntRing_Dtor((IntRing *)&sg->rings, 2);
        SgList_Dtor(&sg->list, 2);
        ScrollBar_Dtor(&sg->scrollBar, 2);
        FadeRect_Dtor(((char *)&sg->fade), 2);
        SgScreen_Dtor(((char *)&sg->asset), 2);
        Layout_Dtor(&sg->indicator, 2);
        SgState_Dtor(&sg->state, 2);
        Layout_Delete(&sg->profileBarLayout, 2);
        Layout_Delete(&sg->profileLayout, 2);
        Layout_Delete(&sg->layout110, 2);
        Layout_Delete(&sg->layoutB0, 2);
        Layout_Delete(&sg->layout, 2);
        Task_Dtor((Task *)sg, 0);
        if (f & 1)
            Mem_Free(sg);
    }
}

void Sg_LoadPack(Sg *sg)
{
    switch (sg->state.phase) {
    case 0:
        Pak_Request(s_pack_sg, 0, -1, 0, 0);
        Sg_SetPhase(&sg->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Sg_SetState(&sg->state, Sg_LoadAssets_method, false);
        break;
    }
}

void Sg_UpdateMain(Sg *sg)
{
    if (!(sg->mode > 0)) {
        if (!(sg->mode < 0)) {
            Sg_UpdateSelect(sg, sg->mode);
            return;
        }
        return;
    }
    if (!((sg->mode < 2) == 0)) {
        Sg_UpdateProfile(sg, (sg->mode < 2));
        return;
    }
}

void Sg_UpdateClose(void *oArg)
{
    Sg *sg = (Sg *)oArg;
    switch (sg->state.phase) {
    case 0:
        Layout_PlayMotion(&sg->layout, 5, 0, 0);
        Sg_SetPhase(&sg->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&sg->layout))
            Sg_SetState(&sg->state, Sg_Unload_method, 0);
        break;
    }
}

void Sg_Unload(Sg *sg)
{
    ScrollBar_Release(&sg->scrollBar);
    IntRing_Clear(((char *)&sg->rings[3]));
    IntRing_Clear(((char *)&sg->rings[2]));
    IntRing_Clear(((char *)&sg->rings));
    IntRing_Clear(((char *)&sg->rings[1]));
    Layout_Release(&sg->layout110);
    Layout_Release(&sg->layoutB0);
    Layout_Release(&sg->layout);
    File_Free((void *)(&g_SgFiles)->records.data);
    FileRef_Free((FileRef *)(&g_SgFiles));
    (&g_SgFiles)->general.data = 0;
    (&g_SgFiles)->general.size = 0;
    (&g_SgFiles)->records.data = 0;
    (&g_SgFiles)->records.size = 0;
    (&g_SgFiles)->lines.data = 0;
    (&g_SgFiles)->lines.size = 0;
    for (unsigned int i = 0; i < 5; i++)
        (&g_SgFiles)->text[i] = 0;
    for (unsigned int i = 0; i < 5; i++)
        (&g_SgFiles)->size[i] = 0;
    TexBank_Free(0x258);
    ResTable_Remove(0x42D);
    ResTable_Remove(0x42B);
    ResTable_Remove(0x42A);
    ResTable_Remove(0x429);
    LayoutRes_Unload(0x42D);
    LayoutRes_Unload(0x42B);
    LayoutRes_Unload(0x42A);
    LayoutRes_Unload(0x429);
    Sg_SetState(&sg->state, Sg_ReleasePack_method, 0);
}

void Sg_ReleasePack(Sg *sg)
{
    Pak_Release((int)((&s_pack_sg_pak)));
    Sg_SetState(&sg->state, Sg_Finish_method, 0);
}

void Sg_Finish(Sg *sg)
{
    struct SgParams p;
    p.entry = sg->params.entry;
    p.menuRow = sg->params.menuRow;
    p.voiceRow = sg->params.voiceRow;
    p.scroll = sg->params.scroll;
    p.textPage = sg->params.textPage;
    p.started = sg->params.started;
    p.f16 = sg->params.f16;
    p.imageShown = sg->params.imageShown;
    p.finished = 1;
    Sg_SetParam(&sg->state, (const SgParams *)&p);
}

struct Entry {
    const char *name;
    int x;
};

void Sg_SetupListParts(Sg *sg)
{
    const int last = 8;
    for (unsigned int i = 0; i < 10; i++)
        Layout_SetPartNamed(&sg->layout, ((const Entry *)g_SgListParts)[i].name, 0x2580001);
    {
        int k = 0;
        int j = 0;
        for (unsigned int i = 0; i < 10; i++) {
            if (i == 0)
                continue;
            if (i == 9)
                continue;
            if (j < sg->list.count) {
                int q = j;
                int v = ((int *)&sg->list.images)[q];
                if (v != 0x2580018) {
                    Layout_SetPartNamed(&sg->layout, ((const Entry *)g_SgListParts)[last - k].name, v);
                    k++;
                }
                j++;
            }
        }
    }
    IntRing_NewOrFail(&sg->rings[2], 10);
    for (unsigned int i = 0; i < 10; i++) {
        int v = -1;
        Layout_GetPartImageNamed(&sg->layout, ((const Entry *)g_SgListParts)[i].name, &v);
        IntRing_Set(&sg->rings[2], &v, i);
    }
    IntRing_NewOrFail(&sg->rings[3], 9);
    for (unsigned int i = 0; i < IntRing_GetSize(&sg->rings[3]); i++) {
        int v = 9;
        IntRing_Set(&sg->rings[3], &v, i);
    }
    int n = sg->list.count;
    for (int i = 0; i < n; i++) {
        int v = sg->list.ids[i];
        IntRing_Set(&sg->rings[3], &v, last - i);
    }
    Sg_BuildRings(sg);
    if (Sg_IsAllUnlocked(sg))
        Layout_SetPartNamed(&sg->layout, s_chr_bg00_00, 0x258000C);
}

typedef struct RefreshListPartsView {
    int a;
    int b;
} RefreshListPartsView;

void Sg_RefreshListParts(Sg *sg)
{
    int new_var;
    unsigned int i;
    for (i = 0; i < 10; i++) {
        int v = -1;
        if (IntRing_Get(&sg->rings[2], &v, i)) {
            new_var = ((RefreshListPartsView *)g_SgListParts)[i].a;
            Layout_SetPartNamed(&sg->layout, (const char *)new_var, v);
        }
    }

    Sg_BuildRings(sg);
}

void Sg_RefreshUnlockedList(Sg *screen)
{
    Sg_BuildRings(screen);
    int count = Sg_CountUnlocked(screen) - 1;
    int j;
    for (j = 0; j < count; ++j) {
        IntRing_RotateBack((IntRing *)&screen->rings);
        IntRing_RotateBack(&screen->rings[1]);
    }
    int size = IntRing_GetOffset(&screen->rings[3]);
    int target = 9 - Sg_CountUnlocked(screen);
    while (size != target) {
        IntRing_RotateForward(&screen->rings[3]);
        size = IntRing_GetOffset(&screen->rings[3]);
    }
    unsigned i;
    for (i = 0; i < 8; ++i) {
        int id = 0;
        if (IntRing_Get(&screen->rings[3], &id, i + 1)) {
            const char *part = g_SgListParts[i + 1][0];
            int value = Sg_GetEntryImage(screen, id);
            Layout_SetPartNamed(&screen->layout, part, value);
        }
    }
}

void Sg_BuildRings(Sg *sg)
{
    int n, k;
    Sg_GetServantImage(sg);
    IntRing_Clear(((char *)&sg->rings));
    IntRing_NewOrFail((IntRing *)&sg->rings, 9);
    for (int i = 0; i < 9; i++) {
        int id = 0x2580001;
        IntRing_Set((IntRing *)&sg->rings, &id, i);
    }
    n = sg->list.count;
    k = 0;
    for (int i = 0; i < n; i++) {
        int id = sg->list.images[i];
        if (id == 0x2580018) {
            IntRing_Set((IntRing *)&sg->rings, &id, 0);
        } else {
            IntRing_Set((IntRing *)&sg->rings, &id, 8 - k);
            k++;
        }
    }
    IntRing_Clear(((char *)&sg->rings[1]));
    IntRing_NewOrFail(&sg->rings[1], 9);
    for (int i = 0; i < 9; i++) {
        int id = 0x2580001;
        IntRing_Set(&sg->rings[1], &id, i);
    }
    int n2 = sg->list.count;
    int k2 = 0;
    for (int i = 0; i < n2; i++) {
        int id = sg->list.images[i];
        IntRing_Set(&sg->rings[1], &id, 8 - k2);
        k2++;
    }
}

void Sg_RotateListForward(Sg *sg)
{
    unsigned char **ppuVar1;
    int iVar2;
    unsigned char *puVar3;
    unsigned int local_20;

    IntRing_RotateForward((IntRing *)((int *)sg->rings));
    IntRing_RotateForward((IntRing *)((int *)&sg->rings[1]));
    iVar2 = 0;
    ppuVar1 = (unsigned char **)&g_SgListParts;
    do {
        puVar3 = *ppuVar1;
        local_20 = 0xffffffff;
        IntRing_Get((IntRing *)((int *)sg->rings), (int *)&local_20, iVar2);
        Layout_SetPartNamed(&sg->layout, (const char *)puVar3, local_20);
        iVar2 = iVar2 + 1;
        ppuVar1 = ppuVar1 + 2;
    } while (iVar2 < 9);
}

void Sg_RotateListBack(Sg *sg)
{
    unsigned char **ppuVar1;
    int iVar2;
    unsigned char *puVar3;
    unsigned int local_20;

    IntRing_RotateBack((IntRing *)((int *)sg->rings));
    IntRing_RotateBack((IntRing *)((int *)&sg->rings[1]));
    iVar2 = 0;
    ppuVar1 = (unsigned char **)&g_SgListParts;
    do {
        puVar3 = *ppuVar1;
        local_20 = 0xffffffff;
        IntRing_Get((IntRing *)((int *)&sg->rings[1]), (int *)&local_20, iVar2);
        Layout_SetPartNamed(&sg->layout, (const char *)puVar3, local_20);
        iVar2 = iVar2 + 1;
        ppuVar1 = ppuVar1 + 2;
    } while (iVar2 < 9);
}

int Sg_CountUnlocked(Sg *sg)
{
    int count = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked((int)sg, i))
            count++;
    }
    return count;
}

int Sg_IsUnlocked(int state, int id)
{
    if (Sg_GetUnlockedEntryLayout((Sg *)state, id))
        return 1;
    return 0;
}

typedef struct Item {
    char pad[0x30];
    int flag;
} Item;

Item *Sg_GetUnlockedEntryLayout(Sg *state, int id)
{
    Item *item = (Item *)Sg_GetEntryLayout(state, id);
    if (!item) {
        return 0;
    }
    if (Flag_Get(FLAG_GAME_CLEARED)) {
        int group = 9;
        if (id >= 0 && id < state->list.count) {
            unsigned int listAddress = (unsigned int)&state->list.ids;
            unsigned int offset = (unsigned int)id << 2;
            group = *(int *)(listAddress + offset);
        }
        if (SgEntry_IsUnlockedByFlag71(group)) {
            return item;
        }
    }
    int flag = item->flag;
    if (flag < 0 || Flag_Get(flag)) {
        return item;
    }
    return 0;
}

Layout *Sg_GetEntryLayout(Sg *screen, int kind)
{
    if (!((int *)&g_SgFiles)[2])
        return 0;
    if (kind == 6) {
        switch (g_Save.chosenServantId) {
        case CHARA_SABER: {
            Layout *base = ((Layout *)&screen->items);
            return base + 8;
        }
        case CHARA_ARCHER: {
            Layout *base = ((Layout *)&screen->items);
            return base + 9;
        }
        case CHARA_CASTER: {
            Layout *base = ((Layout *)&screen->items);
            return base + 10;
        }
        case CHARA_GILGAMESH: {
            Layout *base = ((Layout *)&screen->items);
            return base + 11;
        }
        }
    } else {
        switch (kind) {
        case 0: {
            Layout *base = ((Layout *)&screen->items);
            return base + 0;
        }
        case 1: {
            Layout *base = ((Layout *)&screen->items);
            return base + 1;
        }
        case 2: {
            Layout *base = ((Layout *)&screen->items);
            return base + 2;
        }
        case 3: {
            Layout *base = ((Layout *)&screen->items);
            return base + 3;
        }
        case 4: {
            Layout *base = ((Layout *)&screen->items);
            return base + 4;
        }
        case 5: {
            Layout *base = ((Layout *)&screen->items);
            return base + 5;
        }
        case 7: {
            Layout *base = ((Layout *)&screen->items);
            return base + 6;
        }
        case 8: {
            Layout *base = ((Layout *)&screen->items);
            return base + 7;
        }
        }
    }
    return 0;
}

int Sg_IsAllUnlocked(Sg *sg)
{
    int result = Sg_CountUnlocked(sg);
    return ((unsigned int)(result ^ 9) < 1);
}

void *Sg_GetAvailableEntry(Sg *menu, int row, int column)
{
    SgLine *entry;
    int flag;
    if (row < 0 || row >= 11 || column < 0 || column >= 2)
        goto failed;
    entry = (SgLine *)((char *)((SgLine(*)[2]) & menu->lines) + (row << 7));
    entry = (SgLine *)((char *)entry + (column << 6));
    flag = entry->flag;
    if (flag < 0 || Flag_Get(flag))
        goto found;
failed:
    return 0;
found:
    return entry;
}

int Sg_FindEntryText(int p0, int p1)
{
    int r0 = (int)Sg_GetEntryText(p0, p1, 0);
    if (r0 != 0) {
        return r0;
    }
    int r1 = (int)Sg_GetEntryText(p0, p1, 1);
    return r1;
}

struct S {
    char pad[0x4];
    char v[4];
};

void *Sg_GetEntryText(int sg, int row, int column)
{
    S *p = (S *)Sg_GetAvailableEntry((Sg *)sg, row, column);
    if (!p)
        return 0;
    return p->v;
}

int Sg_GetServantImage(Sg *sg)
{
    int r = -1;
    switch (g_Save.chosenServantId) {
    case CHARA_SABER:
        r = 0x2580012;
        break;
    case CHARA_ARCHER:
        r = 0x2580008;
        break;
    case CHARA_CASTER:
        r = 0x258001A;
        break;
    case CHARA_GILGAMESH:
        r = 0x258000A;
        break;
    }
    return r;
}

int Sg_GetEntryImage(Sg *sg, int k)
{
    if (!Sg_IsUnlocked((int)sg, k))
        return 0x2580001;
    switch (k) {
    case 8:
        return 0x258000C;
    case 7:
        return 0x258000E;
    case 6:
        return Sg_GetServantImage(sg);
    case 5:
        return 0x2580010;
    case 4:
        return 0x2580006;
    case 3:
        return 0x258001C;
    case 2:
        return 0x2580014;
    case 1:
        return 0x2580016;
    case 0:
        return 0x2580018;
    }
    return 0x2580001;
}

int Sg_GetSelectedUnlockedIndex(Sg *sg)
{
    SgParams *sgParams = (&sg->params);
    unsigned k = sgParams->entry;
    if ((int)k < 0)
        return 9;
    unsigned n = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked((int)sg, i)) {
            if (n == k)
                return i;
            n++;
        }
    }
    return 9;
}

int Sg_GetSelectedEntry(Sg *sg)
{
    SgParams *sgParams = (&sg->params);
    unsigned k = sgParams->entry;
    if ((int)k < 0)
        return 9;
    unsigned n = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked((int)sg, i)) {
            if (n == k)
                return i;
            n++;
        }
    }
    return 9;
}

void Sg_PositionProfileIcons(Sg *panel)
{
    const char *part = 0;
    SgParams *state = (&panel->params);
    switch (state->menuRow) {
    case 0:
        part = s_profile;
        break;
    case 1:
        part = s_sg01_a;
        break;
    case 2:
        part = s_sg02_a;
        break;
    case 3:
        part = s_sg03_a;
        break;
    case 4:
        part = s_sg04_a;
        break;
    }
    if (part) {
        Pos2W pos(0.0f, 0.0f);
        Layout_GetPartPos(&panel->profileLayout, Layout_FindPart(&panel->profileLayout, part), (Vec2 *)&pos);
        LayoutColor color = Layout_GetPartColorNamed(&panel->profileLayout, part);
        int count = panel->profileBarLayout.partCount;
        for (int i = 0; i < count; i++) {
            Layout_SetPartAlpha(&panel->profileBarLayout, i, color);
        }
        *(Pos2W *)&panel->profileBarLayout.pos = pos;
    }
}

int Sg_GetVoiceGroup(int unused, int kind)
{
    switch (kind) {
    case 0:
        return 2;
    case 1:
        return 3;
    case 2:
        return 0x22;
    case 3:
        return 0xF;
    case 4:
        return 0x24;
    case 5:
        return 0x23;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return 0x11;
        case CHARA_ARCHER:
            return 0x12;
        case CHARA_CASTER:
            return 0x13;
        case CHARA_GILGAMESH:
            return 0x14;
        }
        break;
    case 7:
        return 0x20;
    case 8:
        return 0x28;
    }
    return -1;
}

struct VG {
    int group;
    const int *voices;

    int Group() const { return group; }

    const int *Ids() const { return voices; }

    int Id(int i) const { return voices[i]; }
};

extern "C" {
extern VG g_SgVoices[12];
}

inline void Pl(int id)
{
    int z = 0;
    Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
}

void Sg_PlayVoice(void *sg, int voice)
{
    int group = Sg_GetVoiceGroup((int)sg, Sg_GetSelectedUnlockedIndex((Sg *)sg));
    for (unsigned int i = 0; i < 12; i++) {
        const VG &e = g_SgVoices[i];
        if (e.group == group) {
            const int *ids = e.voices;
            int v = voice;
            if (v >= 0 && v <= 10)
                Pl(ids[v]);
            break;
        }
    }
}

struct MenuState;

char *Sg_GetCharaPakName(Sg *menu, int entry)
{
    if (Sg_IsUnlocked((int)((MenuState *)menu), entry) != 0) {
        switch (entry) {
        case 8:
            return s_pack_sg_chr_kia;
        case 7:
            return s_pack_sg_chr_ksk;
        case 6:
            switch (g_Save.chosenServantId) {
            case CHARA_SABER:
                return s_pack_sg_chr_ner;
            case CHARA_ARCHER:
                return s_pack_sg_chr_emi;
            case CHARA_CASTER:
                return s_pack_sg_chr_tam;
            case CHARA_GILGAMESH:
                return s_pack_sg_chr_gil;
            }
            break;
        case 5:
            return s_pack_sg_chr_mll;
        case 4:
            return s_pack_sg_chr_eli;
        case 3:
            return s_pack_sg_chr_zin;
        case 2:
            return s_pack_sg_chr_psl;
        case 1:
            return s_pack_sg_chr_ran;
        case 0:
            return s_pack_sg_chr_rin;
        }
    }
    return 0;
}

char *Sg_GetCharaCode(int a, int k)
{
    char *r;
    if (!Sg_IsUnlocked(a, k))
        return 0;
    r = 0;
    switch (k) {
    case 8:
        r = s_kia;
        break;
    case 7:
        r = s_ksk;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            r = s_ner;
            break;
        case CHARA_ARCHER:
            r = s_emi;
            break;
        case CHARA_CASTER:
            r = s_tam;
            break;
        case CHARA_GILGAMESH:
            r = s_gil;
            break;
        }
        break;
    case 5:
        r = s_mll_2;
        break;
    case 4:
        r = s_eli;
        break;
    case 3:
        r = s_zin;
        break;
    case 2:
        r = s_psl;
        break;
    case 1:
        r = s_ran;
        break;
    case 0:
        r = s_rin;
        break;
    }
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline Pos2W Sub(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Sub(&a, &b);
    return r;
}

inline SgParams GetInfo(Sg *sg)
{
    return sg->params;
}

inline void SetPos(Layout *indicator, const Pos2W &v)
{
    *(Pos2W *)&indicator->pos = v;
}

inline void Center(Pos2W &p, const char *t)
{
    int w = Text_Measure(t, (int)g_DefaultTextSize, -1);
    p.x -= w;
    p.x += g_DefaultTextSize;
}

void Sg_DrawProfile(Sg *screen)
{
    if (!GetInfo(screen).started)
        return;
    if (!Sg_IsState((ScreenState *)&screen->state, Sg_UpdateOpen_method) &&
        !Sg_IsState((ScreenState *)&screen->state, Sg_UpdateMain_method) &&
        !Sg_IsState((ScreenState *)&screen->state, Sg_UpdateClose_method))
        return;
    SgParams cur = screen->params;
    int n = screen->list.count;
    int rows = n;
    if (rows >= 9)
        rows = 7;
    float off = rows * 10.0f;
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&screen->layout, Layout_FindPart((Layout *)(&screen->layout), g_SgSelect00Part), (Vec2 *)&p);
        p.y -= off;
        p.y += cur.entry * 21.0f;
        Layout_SetPartPos(
            &screen->layout, Layout_FindPart((Layout *)(&screen->layout), g_SgSelect00Part), (const Vec2 *)&p);
    }
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&screen->layout, Layout_FindPart((Layout *)(&screen->layout), g_SgCursol00Part), (Vec2 *)&p);
        p.y -= g_DefaultTextSize * 0.5f;
        p.y -= off;
        p.y += cur.entry * 21.0f;
        LayoutColor c = Layout_GetPartColorNamed(&screen->layout, g_SgCursol00Part);
        SetPos(&screen->indicator, p);
        SetAllPartColor(&screen->indicator, c);
        MenuIndicator_Draw(&screen->indicator);
    }
    FadeRect_Draw((FadeRect *)&screen->fade);
    Pos2W size(g_DefaultTextSize, g_DefaultTextSize);
    {
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&screen->layout, Layout_FindPart((Layout *)(&screen->layout), g_SgFont00Part), (Vec2 *)&p);
        p.y += g_DefaultTextSize * 0.5f;
        p.y -= off;
        LayoutColor c = Layout_GetPartColorNamed(&screen->layout, g_SgFont00Part);
        int sel = c.rgba[3] << 24 | 0x48300D;
        int norm = c.rgba[3] << 24 | 0xF0F0E1;
        for (unsigned int i = 0; i < 9; i++)
            Layout_ShowPartNamed(&screen->layout, g_SgFrameParts[i], 0);
        int row = 0;
        for (int i = 0; i < n; i++) {
            int id = screen->list.entries[i].group;
            const char *t = (const char *)Sg_GetEntryLayout((Sg *)screen, id);
            if (t) {
                int col = norm;
                if (i == cur.entry)
                    col = sel;
                Pos2W q;
                q.x = p.x;
                q.y = p.y;
                Center(q, t);
                Layout_DrawText(&screen->layout, (const Vec2 *)&q, (const Vec2 *)&size, t, col, 0, 3);
                Pos2W r(0.0f, 0.0f);
                Layout_GetPartPos(
                    &screen->layout, Layout_FindPart((Layout *)(&screen->layout), g_SgFrameParts[row]), (Vec2 *)&r);
                r.y -= off;
                r.y += row * 21.0f;
                Layout_SetPartPos(&screen->layout, Layout_FindPart((Layout *)(&screen->layout), g_SgFrameParts[row]),
                    (const Vec2 *)&r);
                Layout_ShowPartNamed(&screen->layout, g_SgFrameParts[row], 1);
                p.y += 21.0f;
                row++;
            }
        }
    }
    for (unsigned int i = 0; i < 10; i++)
        Layout_ShowPartNamed(&screen->profileLayout, g_SgProfileParts[i], 1);
    Layout_ClearFlags(&screen->profileBarLayout, (unsigned int)((const char *)g_LayoutHidden));
    if (screen->mode == 1) {
        LayoutColor c = Layout_GetPartColorNamed(&screen->layoutB0, g_SgProfileFontParts[0]);
        if (c.rgba[3] && !cur.menuRow) {
            for (unsigned int i = 0; i < 10; i++)
                Layout_ShowPartNamed(&screen->profileLayout, g_SgProfileParts[i], 0);
            Layout_SetFlags(&screen->profileBarLayout, (unsigned int)((const char *)g_LayoutHidden));
        }
        for (unsigned int i = 0; i < 11; i++) {
            Pos2W r;
            if (cur.voiceRow == i) {
                const char *nm = g_SgProfileUnderParts[i];
                LayoutColor k = Layout_GetPartColorNamed(&screen->layoutB0, nm);
                k.rgba[0] = 0xA7;
                k.rgba[1] = 0x46;
                k.rgba[2] = 0x1E;
                k.rgba[3] = (int)((k.rgba[3] / 153.0f) * 255.0f);
                Layout_SetPartColorNamed(&screen->layoutB0, nm, k);
                Pos2W a(0.0f, 0.0f);
                Layout_GetPartPos(&screen->layoutB0,
                    Layout_FindPart((Layout *)(&screen->layoutB0), g_SgProfileTitleParts[i]), (Vec2 *)&a);
                Pos2W b(0.0f, 0.0f);
                Layout_GetPartPos(
                    &screen->layoutB0, Layout_FindPart((Layout *)(&screen->layoutB0), s_select), (Vec2 *)&b);
                Pos2W d(0.0f, 0.0f);
                Layout_GetPartPos(&screen->layoutB0,
                    Layout_FindPart((Layout *)(&screen->layoutB0), g_SgProfileTitleParts[0]), (Vec2 *)&d);
                r = Sub(Add(a, b), d);
                Layout_SetPartPos(
                    &screen->layoutB0, Layout_FindPart((Layout *)(&screen->layoutB0), s_select), (const Vec2 *)&r);
            }
        }
        for (unsigned int i = 0; i < 11; i++) {
            int col = 0xFFF0FFFF;
            if (cur.voiceRow == i)
                col = 0xFF001D47;
            const char *nm = g_SgProfileFontParts[i];
            const char *t = s_sg_unknown_name;
            const char *g = (const char *)Sg_FindEntryText((int)screen, i);
            if (g)
                t = g;
            Pos2W p(0.0f, 0.0f);
            Pos2W un;
            Center(p, t);
            p.y += g_DefaultTextSize * 0.5f;
            Layout_DrawTextNamed(&screen->layoutB0, nm, (const Vec2 *)&size, t, (const Vec2 *)&p, 16, 3, col, 1);
        }
        SgParams *in = &screen->params;
        if (!g_SgProfileScaleReady) {
            g_SgProfileScaleReady = 1;
            g_SgProfileScale.x = 1.0f;
            g_SgProfileScale.y = 1.0f;
        }
        if (!g_SgProfileTextSizeReady) {
            g_SgProfileTextSizeReady = 1;
            g_SgProfileTextSize.x = g_DefaultTextSize;
            g_SgProfileTextSize.y = g_DefaultTextSize;
        }
        const char *n1 = s_font_00_7;
        const char *n2 = s_font_01_2;
        Pos2W z(0.0f, 0.0f);
        switch (cur.textPage) {
        case 0:
            Layout_DrawTextNamed(
                &screen->layout110, n1, (const Vec2 *)&size, screen->texts[0].pad0, (const Vec2 *)&z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[0].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->layout110, Layout_FindPart((Layout *)(&screen->layout110), n2), (Vec2 *)&p);
            p.y -= in->scroll * g_SgProfileTextSize.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->layout110, n2);
            Text_DrawFormattedVec((const Vec2 *)&p, (const Vec2 *)&g_SgProfileScale, (const Vec2 *)&g_SgProfileTextSize,
                body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)&screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)&screen->scrollBar);
            Gfx_PushScreenScissor((void *)1, (void *)14);
            break;
        case 1: {
            Layout_DrawTextNamed(
                &screen->layout110, n1, (const Vec2 *)&size, screen->texts[1].pad0, (const Vec2 *)&z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[1].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->layout110, Layout_FindPart((Layout *)(&screen->layout110), n2), (Vec2 *)&p);
            p.y -= in->scroll * g_SgProfileTextSize.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->layout110, n2);
            Text_DrawFormattedVec((const Vec2 *)&p, (const Vec2 *)&g_SgProfileScale, (const Vec2 *)&g_SgProfileTextSize,
                body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)&screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)&screen->scrollBar);
            Gfx_PushScreenScissor((void *)1, (void *)14);
            break;
        }
        case 2: {
            Layout_DrawTextNamed(
                &screen->layout110, n1, (const Vec2 *)&size, screen->texts[2].pad0, (const Vec2 *)&z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[2].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->layout110, Layout_FindPart((Layout *)(&screen->layout110), n2), (Vec2 *)&p);
            p.y -= in->scroll * g_SgProfileTextSize.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->layout110, n2);
            Text_DrawFormattedVec((const Vec2 *)&p, (const Vec2 *)&g_SgProfileScale, (const Vec2 *)&g_SgProfileTextSize,
                body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)&screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)&screen->scrollBar);
            Gfx_PushScreenScissor((void *)1, (void *)14);
            break;
        }
        case 3: {
            Layout_DrawTextNamed(
                &screen->layout110, n1, (const Vec2 *)&size, screen->texts[3].pad0, (const Vec2 *)&z, 16, 3, -1, 0);
            Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);
            const char *body = screen->texts[3].body;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&screen->layout110, Layout_FindPart((Layout *)(&screen->layout110), n2), (Vec2 *)&p);
            p.y -= in->scroll * g_SgProfileTextSize.y;
            LayoutColor k = Layout_GetPartColorNamed(&screen->layout110, n2);
            Text_DrawFormattedVec((const Vec2 *)&p, (const Vec2 *)&g_SgProfileScale, (const Vec2 *)&g_SgProfileTextSize,
                body, 28, k.word, 1, 14, 0);
            ScrollBar_SetBarColor((ScrollBar *)&screen->scrollBar, k.word);
            ScrollBar_Draw((ScrollBar *)&screen->scrollBar);
            Gfx_PushScreenScissor((void *)1, (void *)14);
            break;
        }
        }
    }
    Layout_Draw(&screen->layout110);
    Layout_Draw(&screen->layoutB0);
    Layout_Draw(&screen->layout);
    if (screen->mode == 1) {
        Layout_Draw(&screen->profileLayout);
        Sg_PositionProfileIcons((Sg *)screen);
        if (screen->profileReady)
            Layout_Draw(&screen->profileBarLayout);
    }
}

void Sg_LoadAssets(Sg *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0: {
        g_SgFiles.general.data = 0;
        g_SgFiles.general.size = 0;
        g_SgFiles.records.data = 0;
        g_SgFiles.records.size = 0;
        g_SgFiles.lines.data = 0;
        g_SgFiles.lines.size = 0;
        for (unsigned int index = 0; index < 5; ++index) {
            g_SgFiles.text[index] = 0;
        }
        for (unsigned int index = 0; index < 5; ++index) {
            g_SgFiles.size[index] = 0;
        }
        if (!LayoutRes_Load(s_interface_sg_sgselect_dat, 0x429, (int)1) ||
            !LayoutRes_Load(s_interface_sg_sg_prof_dat, 0x42A, (int)1) ||
            !LayoutRes_Load(s_interface_sg_sg_details_dat, 0x42B, (int)1) ||
            !LayoutRes_Load(s_interface_sg_sg_cursol_dat, 0x42D, (int)1) ||
            !ResTable_Add(s_interface_sg_sgselect_mob, 0x429) || !ResTable_Add(s_interface_sg_sg_prof_mob, 0x42A) ||
            !ResTable_Add(s_interface_sg_sg_details_mob, 0x42B) || !ResTable_Add(s_interface_sg_sg_mot_mob_2, 0x42D) ||
            !TexBank_Load((char *)s_interface_sg_sgselect_tex_txb, 0x258, 0)) {
            Sg_SetState(&menu->state, Sg_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x429) || !LayoutRes_CenterScripts(0x42A) || !LayoutRes_CenterScripts(0x42B)) {
            Sg_SetState(&menu->state, Sg_Unload_method, 0);
            return;
        }
        Sg_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        g_SgFiles.records.size = 0;
        g_SgFiles.records.data = File_Load(s_interface_sg_0000_bin, 0, (int *)&g_SgFiles.records.size, -1, 0, 0);
        ScreenState *sequence = &menu->state;
        const unsigned char *file = static_cast<const unsigned char *>(g_SgFiles.records.data);
        if (!file || !g_SgFiles.records.size) {
            Sg_SetState(sequence, Sg_Unload_method, 0);
            break;
        }
        if (g_SgFiles.records.size / sizeof(SgItem) != 12) {
            Sg_SetState(sequence, Sg_Unload_method, 0);
            break;
        }
        const unsigned char *source = file;
        int index = 0;
        SgItem *destination = menu->items;
        do {
            memcpy(destination, source, sizeof(SgItem));
            ++index;
            source += sizeof(SgItem);
            ++destination;
        } while (index < 12);
        Sg_SetState(sequence, Sg_UpdateOpen_method, 0);
        break;
    }
    }
}

inline void Finish(Sg *sg, SgParams *cur, void *asset)
{
    if (SgAsset_IsLoaded(&sg->asset)) {
        if (!cur->imageShown) {
            Layout_SetPartNamed(&sg->layout, s_chr_img, sg->asset.bank << 16);
            cur->imageShown = 1;
        }
    } else {
        cur->imageShown = 0;
    }
}

enum {
    NONE,
    NEXT,
    PREV
};

void Sg_UpdateSelect(Sg *menu, int arg1)
{
    SgParams cur = menu->params;
    switch (menu->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetState(&menu->state, Sg_UpdateClose_method, 0);
        } else if (MenuInput_IsCirclePressed(3)) {
            char *name = Sg_GetCharaPakName(menu, menu->list.ids[cur.entry]);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(&menu->layout, 5, 1, 0);
                Sg_SetPhase(&menu->state, 2);
            }
        } else {
            int n = menu->list.count;
            if (n >= 2) {
                int cur0 = cur.entry;
                int old = n - 1;
                int r = MenuInput_SelectUpDownWrap((Selection *)&cur, old, 0);
                if (r) {
                    SgAsset_Request(&menu->asset, cur.entry, menu->list.ids[cur.entry]);
                    if (r == 1) {
                        if (Sg_IsAllUnlocked(menu) == 1) {
                            Layout_PlayMotion(&menu->layout, 2, 1, 0);
                            Sg_RotateListForward(menu);
                        } else if (cur0 == 0) {
                            Layout_PlayMotion(&menu->layout, 4, 1, 0);
                        } else {
                            Layout_PlayMotion(&menu->layout, 2, 1, 0);
                            Sg_RotateListForward(menu);
                        }
                    } else if (r == 2) {
                        if (Sg_IsAllUnlocked(menu) == 1) {
                            Layout_PlayMotion(&menu->layout, 1, 1, 0);
                            Sg_RotateListBack(menu);
                        } else if (cur0 == old) {
                            Layout_PlayMotion(&menu->layout, 3, 1, 0);
                        } else {
                            Layout_PlayMotion(&menu->layout, 1, 1, 0);
                            Sg_RotateListBack(menu);
                        }
                    }
                    Sg_SetPhase(&menu->state, 1);
                }
            }
        }
        break;
    case 1: {
        Layout *layout = &menu->layout;
        int m = menu->layout.motion;
        if (Layout_GetFrame(layout) == 5) {
            switch (m) {
            case 3:
                Sg_RefreshListParts(menu);
                break;
            case 4:
                Sg_RefreshUnlockedList(menu);
                break;
            }
        }
        if (Layout_IsMotionStop(layout))
            Sg_SetPhase(&menu->state, 0);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&menu->layout) && !Pak_PendingCount()) {
            Sg_SetPhase(&menu->state, 0);
            Sg_LoadChara(menu, menu->list.ids[cur.entry]);
            cur.menuRow = 0;
        }
        break;
    }
    Finish(menu, &cur, &menu->asset);
    Sg_SetParam(&menu->state, &cur);
}

inline void Clear(SgFiles *sgFiles)
{
    for (int i = 4; i >= 0; i--) {
        File_Free(sgFiles->text[i]);
        sgFiles->text[i] = 0;
        sgFiles->size[i] = 0;
    }
    if (sgFiles->lines.data) {
        File_Free(sgFiles->lines.data);
        sgFiles->lines.data = 0;
        sgFiles->lines.size = 0;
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
    SgFiles *sgFiles = &g_SgFiles;
    Clear(sgFiles);
    sgFiles->lines.data = File_Load(bin, 0, (int *)&sgFiles->lines.size, -1, 0, 0);
    sgFiles->text[0] = File_Load(t1, 0, &sgFiles->size[0], -1, 0, 0);
    sgFiles->text[1] = File_Load(t2, 0, &sgFiles->size[1], -1, 0, 0);
    sgFiles->text[2] = File_Load(t3, 0, &sgFiles->size[2], -1, 0, 0);
    sgFiles->text[3] = File_Load(t4, 0, &sgFiles->size[3], -1, 0, 0);
    if (id == 8) {
        sgFiles->text[4] = File_Load(ex, 0, &sgFiles->size[4], -1, 0, 0);
    } else {
        sgFiles->text[4] = 0;
        sgFiles->size[4] = 0;
    }
    if (LayoutRes_Load(dat, 0x42C, (int)1) && ResTable_Add(mob, 0x42C) && TexBank_Load((char *)txb, 0x265, 0) &&
        sgFiles->lines.data && sgFiles->lines.size == 0x580 && sgFiles->text[0] && sgFiles->size[0] == 0x800 &&
        sgFiles->text[1] && sgFiles->size[1] == 0x800 && sgFiles->text[2] && sgFiles->size[2] == 0x800 &&
        sgFiles->text[3] && sgFiles->size[3] == 0x800 && LayoutRes_CenterScripts(0x42C)) {
        Vec2A pos;
        SgParams m(sg->params);
        m.menuRow = 0;
        Sg_SetParam(&sg->state, &m);
        Layout_Setup(&sg->profileLayout, 0x42C, 0x42C, 0x265, 0, 1);
        Layout_PlayMotion(&sg->profileLayout, 0, 1, 0);
        Layout *layout = &sg->profileBarLayout;
        Layout_Setup(layout, 0x42D, 0x42D, 0x265, 0, 1);
        pos.x = -30.0f;
        pos.y = -11.0f;
        Layout_SetAllPartOffsets(layout, (const Vec2 *)&pos);
        Layout_SetFlags(layout, g_LayoutHidden);
        Layout_TryPlayMotion(layout, 6, 1, 0);
        SgLines_Clear((SgLine(*)[2])sg->lines);
        memcpy(((char *)&sg->lines), sgFiles->lines.data, sgFiles->lines.size);
        memcpy(((char *)&sg->texts), sgFiles->text[0], sgFiles->size[0]);
        memcpy(((char *)&sg->texts[1]), sgFiles->text[1], sgFiles->size[1]);
        memcpy(((char *)&sg->texts[2]), sgFiles->text[2], sgFiles->size[2]);
        memcpy(((char *)&sg->texts[3]), sgFiles->text[3], sgFiles->size[3]);
        if (sgFiles->text[4] && sgFiles->size[4])
            memcpy(((char *)&sg->texts[4]), sgFiles->text[4], sgFiles->size[4]);
        sg->mode = 1;
        Layout_ClearFlags(layout, g_LayoutHidden);
        return 1;
    }
    return 0;
}

void Sg_StaticInit(void)
{
    g_SgFiles.general.data = 0;
    g_SgFiles.general.size = 0;
    g_SgFiles.records.data = 0;
    g_SgFiles.records.size = 0;
    g_SgFiles.lines.data = 0;
    g_SgFiles.lines.size = 0;
    for (unsigned int i = 0; i < 5; i++)
        g_SgFiles.text[i] = 0;
    for (unsigned int i = 0; i < 5; i++)
        g_SgFiles.size[i] = 0;
    g_SgTextSize.x = g_DefaultTextSize;
    g_SgTextSize.y = g_DefaultTextSize;
}

extern "C" {
StateOf<SgParams> *SgState_Ctor(StateOf<SgParams> *s)
{
    s->state.current = Sg_NoState_method;
    s->state.previous = Sg_NoState_method;
    s->state.phase = 0;
    s->params.entry = 0;
    s->params.menuRow = 0;
    s->params.voiceRow = 0;
    s->params.scroll = 0;
    s->params.textPage = -1;
    s->params.started = 0;
    s->params.finished = 0;
    s->params.f16 = 0;
    s->params.imageShown = 0;
    return s;
}
}

void SgState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (Sg::*Fn)();

void Sg_CallState(const void *f, Sg *sg)
{
    if (*((const Fn *)f))
        (sg->**((const Fn *)f))();
}

void Sg_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void Sg_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Sg_SetStateRef(state, &copy, force);
}

void Sg_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void Sg_SetParam(void *state, const SgParams *sgParams)
{
    if (*sgParams != ((StateOf<SgParams> *)state)->params) {
        SgParams *params = &((StateOf<SgParams> *)state)->params;
        *params = *sgParams;
    }
}

bool Sg_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Sg_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Sg_StateRefEquals(state, &copy);
}

extern const ScreenStateFunc Sg_LoadPack_method;

int Sg_Ctor(Sg *sg, unsigned int param_2, unsigned int param_3)
{
    Task_Ctor((Task *)sg, 0);
    sg->vtable = &Sg_vtable;
    Layout_Init((Layout *)((char *)&sg->layout));
    Layout_Init((Layout *)((char *)&sg->layoutB0));
    Layout_Init((Layout *)((char *)&sg->layout110));
    Layout_Init((Layout *)((char *)&sg->profileLayout));
    Layout_Init((Layout *)((char *)&sg->profileBarLayout));
    SgState_Ctor((StateOf<SgParams> *)&sg->state);
    Layout_Ctor((Layout *)((char *)&sg->indicator));
    SgAsset_Init(&sg->asset);
    FadeRect_Ctor(&sg->fade, 0xb4000000, 3, 1, 0);
    ScrollBar_Ctor(&sg->scrollBar);
    __vec_new((char *)sg->items, 0xc, 0x60, SgItem_Ctor);
    SgLines_Ctor(sg->lines);
    __vec_new((char *)sg->texts, 5, 0x800, SgText_Ctor);
    SgList_Ctor(&sg->list);
    IntRing_Ctor((char *)sg->rings);
    IntRing_Ctor((char *)&sg->rings[1]);
    g_RootTask = g_RootTask;
    IntRing_Ctor((char *)&sg->rings[2]);
    IntRing_Ctor((char *)&sg->rings[3]);
    sg->mode = 0;
    sg->openMode = param_2;
    sg->openChara = param_3;
    sg->savedVoice = 0xffffffff;
    sg->profileReady = 1;
    Event_SetCurrentBusy();
    Task_AddChild(g_RootTask, (Task *)sg);
    Task_SetPriority((Task *)sg, 7);
    Sg_SetState(&sg->state, Sg_LoadPack_method, 0);
    LoadScreen_SetMode(0);
    return (int)sg;
}

static inline void ReleasePak(const char *name)
{
    char path[256];
    memset(path, 0, sizeof(path));
    unsigned int length = strlen(name);
    memcpy(path, name, length);
    char *end = path + length;
    const char *extension = g_SgPakExt;
    memcpy(end, extension, strlen(extension));
    Pak_Release((int)(path));
}

void SgScreen_Dtor(void *screen, int flags)
{
    if (!screen)
        return;
    SgAsset_Release((SgAsset *)screen);
    for (int i = 11; i >= 0; --i) {
        TexBank_Free(0x259 + i);
    }
    for (int i = 7; i >= 0; --i) {
        ReleasePak(g_SgSpecialPaks[i].name);
    }
    for (int i = 3; i >= 0; --i) {
        ReleasePak(g_SgServantPaks[i].name);
    }
    if (flags & 1)
        Mem_Free(screen);
}

inline void Tint3(Sg *sg, Layout *layout, LayoutColor c)
{
    for (int i = 0; i < sg->indicator.partCount; i++)
        Layout_OverridePartColor(layout, i, c);
}

void Sg_UpdateOpen(Sg *menu)
{
    SgParams info = menu->params;
    if (!info.started)
        return;
    switch (menu->state.phase) {
    case 0: {
        GalleryList t = SgList_Get();
        Pos2 p;
        menu->list = t;
        SgList_Dtor(&t, 2);
        Layout_Setup((Layout *)&menu->layout, 0x429, 0x429, 0x258, 0, 1);
        Layout_SetLayer((Layout *)&menu->layout, 2);
        Layout *layout = (Layout *)&menu->layoutB0;
        Layout_Setup(layout, 0x42A, 0x42A, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        layout = (Layout *)&menu->layout110;
        Layout_Setup(layout, 0x42B, 0x42B, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Sg_SetupListParts((Sg *)menu);
        SgParams c = menu->params;
        int v = menu->list.ids[c.entry];
        SgAsset_Request(&menu->asset, c.entry, v);
        MenuIndicator_Init(&menu->indicator);
        LayoutColor k;
        k.word = 0;
        Tint3(menu, &menu->indicator, k);
        p.x = 0.0f;
        p.y = 0.0f;
        Layout_SetAllPartOffsets(&menu->indicator, (const Vec2 *)&p);
        Layout_SetLayer(&menu->indicator, 2);
        Layout_SetPriority(&menu->indicator, 14);
        if (menu->openMode == 0) {
            Layout_PlayMotion((Layout *)&menu->layout, 0, 0, 0);
            Sg_SetPhase((ScreenState *)&menu->state, 1);
        } else {
            int id = menu->openChara;
            const char *name = Sg_GetCharaPakName((Sg *)menu, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion((Layout *)&menu->layout, 5, 1, 0);
                Layout_SkipToEnd((Layout *)&menu->layout);
                SgParams b = menu->params;
                b.entry = id;
                Sg_SetParam(&menu->state, (const SgParams *)&b);
                Sg_SetPhase((ScreenState *)&menu->state, 2);
            } else {
                Sg_SetPhase((ScreenState *)&menu->state, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop((Layout *)&menu->layout))
            Sg_SetState((ScreenState *)&menu->state, Sg_UpdateMain_method, 0);
        break;
    case 2:
        if (Layout_IsMotionStop((Layout *)&menu->layout) && Pak_PendingCount() == 0) {
            if (Sg_LoadChara((Sg *)menu, menu->openChara)) {
                menu->profileReady = 0;
                Layout_SetFlags((Layout *)&menu->profileLayout, g_LayoutHidden);
                Sg_SetPhase((ScreenState *)&menu->state, 3);
            } else {
                Sg_SetPhase((ScreenState *)&menu->state, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop((Layout *)&menu->profileLayout))
            Sg_SetPhase((ScreenState *)&menu->state, 4);
        break;
    case 4:
        menu->profileReady = 1;
        Layout_ClearFlags((Layout *)&menu->profileLayout, g_LayoutHidden);
        Sg_SetState((ScreenState *)&menu->state, Sg_UpdateMain_method, 0);
        break;
    case 10:
        Sg_SetState((ScreenState *)&menu->state, Sg_Unload_method, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
