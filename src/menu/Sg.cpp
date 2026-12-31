#ifdef CCC_PORT
#include "subtitles.h"
#endif
#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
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
extern REF(const char) g_SgSelect00Part;
extern REF(const char) g_SgCursol00Part;
extern REF(const char) g_SgFont00Part;
extern REF(const char) g_SgFrameParts[9];
extern REF(const char) g_SgProfileParts[10];
extern REF(const char) g_SgProfileFontParts[11];
extern REF(const char) g_SgProfileUnderParts[11];
extern REF(const char) g_SgProfileTitleParts[11];
extern int g_SgProfileScaleReady;
extern int g_SgProfileTextSizeReady;
extern Pos2W g_SgProfileScale;
extern Pos2W g_SgProfileTextSize;
extern Vec2 g_SgTextSize;
extern REF(const char) g_SgPakExt;
extern const char s_sg_unknown_name[UNSIZED], s_chr_bg00_00[UNSIZED], s_select[UNSIZED], s_font_00_7[UNSIZED],
    s_font_01_2[UNSIZED], s_interface_sg_sgselect_dat[UNSIZED], s_interface_sg_sg_prof_dat[UNSIZED],
    s_interface_sg_sg_details_dat[UNSIZED], s_interface_sg_sg_cursol_dat[UNSIZED], s_interface_sg_sgselect_mob[UNSIZED],
    s_interface_sg_sg_prof_mob[UNSIZED], s_interface_sg_sg_details_mob[UNSIZED], s_interface_sg_sg_mot_mob_2[UNSIZED],
    s_interface_sg_sgselect_tex_txb[UNSIZED], s_interface_sg_0000_bin[UNSIZED], s_chr_img[UNSIZED];
extern ScreenStateFunc Sg_NoState_method;
extern char s_ssg_s_dat[], s_interface_sg[], s_ssg_s_txb[], s_pack_sg[UNSIZED], s_pack_sg_pak[], s_profile[UNSIZED],
    s_sg01_a[UNSIZED], s_sg02_a[UNSIZED], s_sg03_a[UNSIZED], s_sg04_a[UNSIZED], s_pack_sg_chr_kia[UNSIZED],
    s_pack_sg_chr_ksk[UNSIZED], s_pack_sg_chr_ner[UNSIZED], s_pack_sg_chr_emi[UNSIZED], s_pack_sg_chr_tam[UNSIZED],
    s_pack_sg_chr_gil[UNSIZED], s_pack_sg_chr_mll[UNSIZED], s_pack_sg_chr_eli[UNSIZED], s_pack_sg_chr_zin[UNSIZED],
    s_pack_sg_chr_psl[UNSIZED], s_pack_sg_chr_ran[UNSIZED], s_pack_sg_chr_rin[UNSIZED], s_rin[UNSIZED], s_ran[UNSIZED],
    s_psl[UNSIZED], s_zin[UNSIZED], s_eli[UNSIZED], s_mll_2[UNSIZED], s_ner[UNSIZED], s_emi[UNSIZED], s_tam[UNSIZED],
    s_gil[UNSIZED], s_ksk[UNSIZED], s_kia[UNSIZED];
extern const ScreenStateFunc Sg_UpdateOpen_method, Sg_LoadAssets_method, Sg_Unload_method, Sg_ReleasePack_method,
    Sg_Finish_method, Sg_UpdateMain_method, Sg_UpdateClose_method;
}

void *Sg_MakeDatPath(Osioki *osioki, int unused)
{
    Osioki *sg = osioki;
    Addr charaCode = (Addr)Osioki_GetCharaCode(sg, sg->charaId);
    if (charaCode == 0) {
        return 0;
    }
    memset(&g_SgDatPath, 0, 0x40);
    sprintf((char *)&g_SgDatPath, (const char *)&s_ssg_s_dat, &s_interface_sg, charaCode);
    return (&g_SgDatPath);
}

void *Sg_MakeTxbPath(Osioki *osioki, int unused)
{
    Osioki *sg = osioki;
    Addr charaCode = (Addr)Osioki_GetCharaCode(sg, sg->charaId);
    if (charaCode == 0) {
        return 0;
    }
    memset(&g_SgTxbPath, 0, 0x40);
    sprintf((char *)&g_SgTxbPath, (const char *)&s_ssg_s_txb, &s_interface_sg, charaCode);
    return (&g_SgTxbPath);
}

bool Sg_Open(int mode, int group)
{
    if (!g_Sg) {
        Sg *opened = 0;
        Sg *sg = (Sg *)Mem_New(0x3700);
        if (sg) {
            Sg_Ctor(sg, mode, group);
            opened = sg;
        }
        g_Sg = opened;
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
    Sg *t = g_Sg;
    if (!t)
        return 0;
    SgParams *params = &t->params;
    int r = 0;
    if (Sg_IsState(&t->state, Sg_UpdateOpen_method) != 0 && params->started == 0)
        r = 1;
    return r;
}

void Sg_Start(void)
{
    if (g_Sg) {
        SgParams params;
        struct Sg *sg = g_Sg;
        params.entry = sg->params.entry;
        params.menuRow = sg->params.menuRow;
        params.voiceRow = sg->params.voiceRow;
        params.scroll = sg->params.scroll;
        params.textPage = sg->params.textPage;
        params.started = sg->params.started;
        params.finished = sg->params.finished;
        params.f16 = sg->params.f16;
        params.imageShown = sg->params.imageShown;
        params.started = 1;
        Sg_SetParam(&sg->state, &params);
    }
}

void Sg_Dtor(Sg *sg, int mode)
{
    if (sg) {
        sg->vtable = Sg_vtable;
        Event_ClearCurrentBusy();
        IntRing_Dtor(&sg->rings[3], 2);
        IntRing_Dtor(&sg->rings[2], 2);
        IntRing_Dtor(&sg->rings[1], 2);
        IntRing_Dtor((IntRing *)&sg->rings, 2);
        SgList_Dtor(&sg->list, 2);
        ScrollBar_Dtor(&sg->scrollBar, 2);
        FadeRect_Dtor(&sg->fade, 2);
        SgScreen_Dtor(&sg->asset, 2);
        Layout_Dtor(&sg->indicator, 2);
        SgState_Dtor(&sg->state, 2);
        Layout_Delete(&sg->profileBarLayout, 2);
        Layout_Delete(&sg->profileLayout, 2);
        Layout_Delete(&sg->layout110, 2);
        Layout_Delete(&sg->layoutB0, 2);
        Layout_Delete(&sg->layout, 2);
        Task_Dtor((Task *)sg, 0);
        if (mode & 1)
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

void Sg_UpdateClose(Sg *sg)
{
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
    IntRing_Clear(&sg->rings[3]);
    IntRing_Clear(&sg->rings[2]);
    IntRing_Clear(&sg->rings);
    IntRing_Clear(&sg->rings[1]);
    Layout_Release(&sg->layout110);
    Layout_Release(&sg->layoutB0);
    Layout_Release(&sg->layout);
    File_Free(g_SgFiles.records.data);
    FileRef_Free((FileRef *)&g_SgFiles);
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
    Pak_Release((Addr)(&s_pack_sg_pak));
    Sg_SetState(&sg->state, Sg_Finish_method, 0);
}

void Sg_Finish(Sg *sg)
{
    struct SgParams params;
    params.entry = sg->params.entry;
    params.menuRow = sg->params.menuRow;
    params.voiceRow = sg->params.voiceRow;
    params.scroll = sg->params.scroll;
    params.textPage = sg->params.textPage;
    params.started = sg->params.started;
    params.f16 = sg->params.f16;
    params.imageShown = sg->params.imageShown;
    params.finished = 1;
    Sg_SetParam(&sg->state, &params);
}

struct Entry {
    REF(const char) name;
    int x;
};

void Sg_SetupListParts(Sg *sg)
{
    const int last = 8;
    for (unsigned int i = 0; i < 10; i++)
        Layout_SetPartNamed(&sg->layout, ((const Entry *)g_SgListParts)[i].name, 0x2580001);
    {
        int shownCount = 0;
        int imageIndex = 0;
        for (unsigned int i = 0; i < 10; i++) {
            if (i == 0)
                continue;
            if (i == 9)
                continue;
            if (imageIndex < sg->list.count) {
                int index = imageIndex;
                int value = ((int *)&sg->list.images)[index];
                if (value != 0x2580018) {
                    Layout_SetPartNamed(&sg->layout, ((const Entry *)g_SgListParts)[last - shownCount].name, value);
                    shownCount++;
                }
                imageIndex++;
            }
        }
    }
    IntRing_NewOrFail(&sg->rings[2], 10);
    for (unsigned int i = 0; i < 10; i++) {
        int value = -1;
        Layout_GetPartImageNamed(&sg->layout, ((const Entry *)g_SgListParts)[i].name, &value);
        IntRing_Set(&sg->rings[2], &value, i);
    }
    IntRing_NewOrFail(&sg->rings[3], 9);
    for (unsigned int i = 0; i < IntRing_GetSize(&sg->rings[3]); i++) {
        int value = 9;
        IntRing_Set(&sg->rings[3], &value, i);
    }
    int count = sg->list.count;
    for (int i = 0; i < count; i++) {
        int value = sg->list.ids[i];
        IntRing_Set(&sg->rings[3], &value, last - i);
    }
    Sg_BuildRings(sg);
    if (Sg_IsAllUnlocked(sg))
        Layout_SetPartNamed(&sg->layout, s_chr_bg00_00, 0x258000C);
}

void Sg_RefreshListParts(Sg *sg)
{
    Addr part;
    unsigned int i;
    for (i = 0; i < 10; i++) {
        int image = -1;
        if (IntRing_Get(&sg->rings[2], &image, i)) {
            part = (Addr)g_SgListParts[i][0];
            Layout_SetPartNamed(&sg->layout, (const char *)part, image);
        }
    }

    Sg_BuildRings(sg);
}

void Sg_RefreshUnlockedList(Sg *sg)
{
    Sg_BuildRings(sg);
    int count = Sg_CountUnlocked(sg) - 1;
    int j;
    for (j = 0; j < count; ++j) {
        IntRing_RotateBack((IntRing *)&sg->rings);
        IntRing_RotateBack(&sg->rings[1]);
    }
    int offset = IntRing_GetOffset(&sg->rings[3]);
    int target = 9 - Sg_CountUnlocked(sg);
    while (offset != target) {
        IntRing_RotateForward(&sg->rings[3]);
        offset = IntRing_GetOffset(&sg->rings[3]);
    }
    unsigned i;
    for (i = 0; i < 8; ++i) {
        int id = 0;
        if (IntRing_Get(&sg->rings[3], &id, i + 1)) {
            const char *part = g_SgListParts[i + 1][0];
            int value = Sg_GetEntryImage(sg, id);
            Layout_SetPartNamed(&sg->layout, part, value);
        }
    }
}

void Sg_BuildRings(Sg *sg)
{
    int count, placed;
    Sg_GetServantImage(sg);
    IntRing_Clear(&sg->rings);
    IntRing_NewOrFail((IntRing *)&sg->rings, 9);
    for (int i = 0; i < 9; i++) {
        int image = 0x2580001;
        IntRing_Set((IntRing *)&sg->rings, &image, i);
    }
    count = sg->list.count;
    placed = 0;
    for (int i = 0; i < count; i++) {
        int image = sg->list.images[i];
        if (image == 0x2580018) {
            IntRing_Set((IntRing *)&sg->rings, &image, 0);
        } else {
            IntRing_Set((IntRing *)&sg->rings, &image, 8 - placed);
            placed++;
        }
    }
    IntRing_Clear(&sg->rings[1]);
    IntRing_NewOrFail(&sg->rings[1], 9);
    for (int i = 0; i < 9; i++) {
        int image = 0x2580001;
        IntRing_Set(&sg->rings[1], &image, i);
    }
    int count2 = sg->list.count;
    int placed2 = 0;
    for (int i = 0; i < count2; i++) {
        int image = sg->list.images[i];
        IntRing_Set(&sg->rings[1], &image, 8 - placed2);
        placed2++;
    }
}

void Sg_RotateListForward(Sg *sg)
{
    IntRing_RotateForward(sg->rings);
    IntRing_RotateForward(&sg->rings[1]);
    for (int i = 0; i < 9; i++) {
        const char *part = ((const Entry *)g_SgListParts)[i].name;
        int image = -1;
        IntRing_Get(sg->rings, &image, i);
        Layout_SetPartNamed(&sg->layout, part, image);
    }
}

void Sg_RotateListBack(Sg *sg)
{
    IntRing_RotateBack(sg->rings);
    IntRing_RotateBack(&sg->rings[1]);
    for (int i = 0; i < 9; i++) {
        const char *part = ((const Entry *)g_SgListParts)[i].name;
        int image = -1;
        IntRing_Get(&sg->rings[1], &image, i);
        Layout_SetPartNamed(&sg->layout, part, image);
    }
}

int Sg_CountUnlocked(Sg *sg)
{
    int count = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked((Addr)sg, i))
            count++;
    }
    return count;
}

int Sg_IsUnlocked(Addr state, int id)
{
    if (Sg_GetUnlockedEntryLayout((Sg *)state, id))
        return 1;
    return 0;
}

SgItem *Sg_GetUnlockedEntryLayout(Sg *state, int id)
{
    SgItem *item = (SgItem *)Sg_GetEntryLayout(state, id);
    if (!item) {
        return 0;
    }
    if (Flag_Get(FLAG_GAME_CLEARED)) {
        int group = 9;
        if (id >= 0 && id < state->list.count) {
            UAddr listAddress = (UAddr)&state->list.ids;
            unsigned int offset = (unsigned int)id << 2;
            group = *(int *)(listAddress + offset);
        }
        if (SgEntry_IsUnlockedByFlag71(group)) {
            return item;
        }
    }
    int flag = item->f30;
    if (flag < 0 || Flag_Get(flag)) {
        return item;
    }
    return 0;
}

Layout *Sg_GetEntryLayout(Sg *sg, int kind)
{
    if (!((int *)&g_SgFiles)[2])
        return 0;
    if (kind == 6) {
        switch (g_Save.chosenServantId) {
        case CHARA_SABER: {
            Layout *base = ((Layout *)&sg->items);
            return base + 8;
        }
        case CHARA_ARCHER: {
            Layout *base = ((Layout *)&sg->items);
            return base + 9;
        }
        case CHARA_CASTER: {
            Layout *base = ((Layout *)&sg->items);
            return base + 10;
        }
        case CHARA_GILGAMESH: {
            Layout *base = ((Layout *)&sg->items);
            return base + 11;
        }
        }
    } else {
        switch (kind) {
        case 0: {
            Layout *base = ((Layout *)&sg->items);
            return base + 0;
        }
        case 1: {
            Layout *base = ((Layout *)&sg->items);
            return base + 1;
        }
        case 2: {
            Layout *base = ((Layout *)&sg->items);
            return base + 2;
        }
        case 3: {
            Layout *base = ((Layout *)&sg->items);
            return base + 3;
        }
        case 4: {
            Layout *base = ((Layout *)&sg->items);
            return base + 4;
        }
        case 5: {
            Layout *base = ((Layout *)&sg->items);
            return base + 5;
        }
        case 7: {
            Layout *base = ((Layout *)&sg->items);
            return base + 6;
        }
        case 8: {
            Layout *base = ((Layout *)&sg->items);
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

Addr Sg_FindEntryText(Addr sg, int row)
{
    Addr first = (Addr)Sg_GetEntryText(sg, row, 0);
    if (first != 0) {
        return first;
    }
    Addr second = (Addr)Sg_GetEntryText(sg, row, 1);
    return second;
}

struct S {
    char pad[0x4];
    char v[4];
};

void *Sg_GetEntryText(Addr sg, int row, int column)
{
    S *entry = (S *)Sg_GetAvailableEntry((Sg *)sg, row, column);
    if (!entry)
        return 0;
    return entry->v;
}

int Sg_GetServantImage(Sg *sg)
{
    int image = -1;
    switch (g_Save.chosenServantId) {
    case CHARA_SABER:
        image = 0x2580012;
        break;
    case CHARA_ARCHER:
        image = 0x2580008;
        break;
    case CHARA_CASTER:
        image = 0x258001A;
        break;
    case CHARA_GILGAMESH:
        image = 0x258000A;
        break;
    }
    return image;
}

int Sg_GetEntryImage(Sg *sg, int index)
{
    if (!Sg_IsUnlocked((Addr)sg, index))
        return 0x2580001;
    switch (index) {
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
    SgParams *sgParams = &sg->params;
    unsigned wanted = sgParams->entry;
    if ((int)wanted < 0)
        return 9;
    unsigned unlocked = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked((Addr)sg, i)) {
            if (unlocked == wanted)
                return i;
            unlocked++;
        }
    }
    return 9;
}

int Sg_GetSelectedEntry(Sg *sg)
{
    SgParams *sgParams = &sg->params;
    unsigned wanted = sgParams->entry;
    if ((int)wanted < 0)
        return 9;
    unsigned unlocked = 0;
    for (int i = 0; i < 9; i++) {
        if (Sg_IsUnlocked((Addr)sg, i)) {
            if (unlocked == wanted)
                return i;
            unlocked++;
        }
    }
    return 9;
}

void Sg_PositionProfileIcons(Sg *sg)
{
    const char *part = 0;
    SgParams *params = &sg->params;
    switch (params->menuRow) {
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
        Layout_GetPartPos(&sg->profileLayout, Layout_FindPart(&sg->profileLayout, part), (Vec2 *)&pos);
        LayoutColor color = Layout_GetPartColorNamed(&sg->profileLayout, part);
        int count = sg->profileBarLayout.partCount;
        for (int i = 0; i < count; i++) {
            Layout_SetPartAlpha(&sg->profileBarLayout, i, color);
        }
#ifdef CCC_PORT
        if (Language_Get() == LANGUAGE_ENGLISH && params->menuRow)
            pos.x += English_GetProfileOffset(sg->list.ids[params->entry], params->menuRow - 1);
#endif
        *(Pos2W *)&sg->profileBarLayout.pos = pos;
    }
}

int Sg_GetVoiceGroup(Addr unused, int kind)
{
    switch (kind) {
    case 0:
        return CHARA_RIN;
    case 1:
        return CHARA_RANI;
    case 2:
        return CHARA_PASSIONLIP;
    case 3:
        return CHARA_JINAKO;
    case 4:
        return CHARA_ELIZABETH;
    case 5:
        return CHARA_MELTLILITH;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            return CHARA_SABER;
        case CHARA_ARCHER:
            return CHARA_ARCHER;
        case CHARA_CASTER:
            return CHARA_CASTER;
        case CHARA_GILGAMESH:
            return CHARA_GILGAMESH;
        }
        break;
    case 7:
        return CHARA_BB_MOONCANCER;
    case 8:
        return CHARA_KIARA;
    }
    return -1;
}

struct VG {
    int group;
    REF(const int) voices;

    int Group() const { return group; }

    const int *Ids() const { return voices; }

    int Id(int i) const { return voices[i]; }
};

extern "C" {
extern VG g_SgVoices[12];
}

inline void PlayVoice(int id)
{
    int resume = 0;
    Sound_PlayVoice(g_Sound, id, 1, resume, 0, 0x7F);
}

void Sg_PlayVoice(void *sg, int voice)
{
    int group = Sg_GetVoiceGroup((Addr)sg, Sg_GetSelectedUnlockedIndex((Sg *)sg));
    for (unsigned int i = 0; i < 12; i++) {
        const VG &entry = g_SgVoices[i];
        if (entry.group == group) {
            const int *ids = entry.voices;
            int index = voice;
            if (index >= 0 && index <= 10)
                PlayVoice(ids[index]);
            break;
        }
    }
}

struct MenuState;

char *Sg_GetCharaPakName(Sg *sg, int entry)
{
    if (Sg_IsUnlocked((Addr)(sg), entry) != 0) {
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

char *Sg_GetCharaCode(Addr sg, int index)
{
    char *code;
    if (!Sg_IsUnlocked(sg, index))
        return 0;
    code = 0;
    switch (index) {
    case 8:
        code = s_kia;
        break;
    case 7:
        code = s_ksk;
        break;
    case 6:
        switch (g_Save.chosenServantId) {
        case CHARA_SABER:
            code = s_ner;
            break;
        case CHARA_ARCHER:
            code = s_emi;
            break;
        case CHARA_CASTER:
            code = s_tam;
            break;
        case CHARA_GILGAMESH:
            code = s_gil;
            break;
        }
        break;
    case 5:
        code = s_mll_2;
        break;
    case 4:
        code = s_eli;
        break;
    case 3:
        code = s_zin;
        break;
    case 2:
        code = s_psl;
        break;
    case 1:
        code = s_ran;
        break;
    case 0:
        code = s_rin;
        break;
    }
    return code;
}

inline Pos2W Add(const Pos2W &pos, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&pos, &b);
    return r;
}

inline Pos2W Sub(const Pos2W &pos, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Sub(&pos, &b);
    return r;
}

inline SgParams GetInfo(Sg *sg)
{
    return sg->params;
}

inline void SetPos(Layout *indicator, const Pos2W &pos)
{
    *(Pos2W *)&indicator->pos = pos;
}

inline void CenterText(Pos2W &pos, const char *text)
{
    int width = Text_Measure(text, (int)g_DefaultTextSize, -1);
    pos.x -= width;
    pos.x += g_DefaultTextSize;
}

static inline void InitProfileTextScale()
{
    if (!g_SgProfileScaleReady) {
        g_SgProfileScaleReady = 1;
        g_SgProfileScale.x = 1.0f;
        g_SgProfileScale.y = 1.0f;
    }
    if (!g_SgProfileTextSizeReady) {
        g_SgProfileTextSizeReady = 1;
        g_SgProfileTextSize.x = g_DefaultTextSize;
        g_SgProfileTextSize.y = BY_LANGUAGE(g_DefaultTextSize, 27.0f);
    }
}

static inline void DrawProfileLayouts(Sg *screen)
{
    Layout_Draw(&screen->layout110);
    Layout_Draw(&screen->layoutB0);
    Layout_Draw(&screen->layout);
    if (screen->mode == 1) {
        Layout_Draw(&screen->profileLayout);
        Sg_PositionProfileIcons(screen);
        if (screen->profileReady)
            Layout_Draw(&screen->profileBarLayout);
    }
}

static inline void PlaceListFrame(Sg *screen, float scroll, Pos2W &listPos, int &row, Pos2W &framePos)
{
    Layout_GetPartPos(&screen->layout, Layout_FindPart(&screen->layout, g_SgFrameParts[row]), (Vec2 *)&framePos);
    framePos.y -= scroll;
    framePos.y += row * 21.0f;
    Layout_SetPartPos(&screen->layout, Layout_FindPart(&screen->layout, g_SgFrameParts[row]), (const Vec2 *)&framePos);
    Layout_ShowPartNamed(&screen->layout, g_SgFrameParts[row], 1);
    listPos.y += 21.0f;
    row++;
}

#define TEXT_PAGE(page)                                                                                                \
    case page: {                                                                                                       \
        Layout_DrawTextNamed(&screen->layout110, titlePart, (const Vec2 *)&size, screen->texts[page].pad0,             \
            (const Vec2 *)&zero, 16, 3, -1, 0);                                                                        \
        Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 14);                                                      \
        const char *body = screen->texts[page].body;                                                                   \
        Pos2W pos(0.0f, 0.0f);                                                                                         \
        Layout_ReadPartPos(&screen->layout110, bodyPart, pos);                                                         \
        pos.y -= params->scroll * g_SgProfileTextSize.y;                                                               \
        LayoutColor rowColor = Layout_GetPartColorNamed(&screen->layout110, bodyPart);                                 \
        Text_DrawFormattedVec((const Vec2 *)&pos, (const Vec2 *)&g_SgProfileScale, (const Vec2 *)&g_SgProfileTextSize, \
            body, BY_LANGUAGE(28, 0x43), rowColor.word, 1, 14, 0);                                                     \
        ScrollBar_SetBarColor(&screen->scrollBar, rowColor.word);                                                      \
        ScrollBar_Draw(&screen->scrollBar);                                                                            \
        Gfx_PushScreenScissor((void *)1, (void *)14);                                                                  \
        break;                                                                                                         \
    }

static inline void MarkVoiceRow(Sg *screen, const char *part, LayoutColor &color)
{
    color = Layout_GetPartColorNamed(&screen->layoutB0, part);
    color.rgba[0] = 0xA7;
    color.rgba[1] = 0x46;
    color.rgba[2] = 0x1E;
    color.rgba[3] = (int)((color.rgba[3] / 153.0f) * 255.0f);
    Layout_SetPartColorNamed(&screen->layoutB0, part, color);
}

static inline const char *VoiceName(Sg *screen, int row)
{
    const char *name = s_sg_unknown_name;
    const char *text = (const char *)Sg_FindEntryText((Addr)screen, row);
    if (text)
        name = text;
    return name;
}

static inline void ShowProfileParts(Sg *screen, int shown)
{
    for (unsigned int i = 0; i < 10; i++)
        Layout_ShowPartNamed(&screen->profileLayout, g_SgProfileParts[i], shown);
}

void Sg_DrawProfile(Sg *screen)
{
    if (!GetInfo(screen).started)
        return;
    if (!Sg_IsState(&screen->state, Sg_UpdateOpen_method) && !Sg_IsState(&screen->state, Sg_UpdateMain_method) &&
        !Sg_IsState(&screen->state, Sg_UpdateClose_method))
        return;
    SgParams cur = screen->params;
    int count = screen->list.count;
    int rows = count;
    if (rows >= 9)
        rows = 7;
    float halfHeight = rows * 10.0f;
    {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&screen->layout, g_SgSelect00Part, pos);
        pos.y -= halfHeight;
        pos.y += cur.entry * 21.0f;
        Layout_SetPartPos(&screen->layout, Layout_FindPart(&screen->layout, g_SgSelect00Part), (const Vec2 *)&pos);
    }
    {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&screen->layout, g_SgCursol00Part, pos);
        pos.y -= g_DefaultTextSize * 0.5f;
        pos.y -= halfHeight;
        pos.y += cur.entry * 21.0f;
        LayoutColor partColor = Layout_GetPartColorNamed(&screen->layout, g_SgCursol00Part);
        SetPos(&screen->indicator, pos);
        SetAllPartColor(&screen->indicator, partColor);
        MenuIndicator_Draw(&screen->indicator);
    }
    FadeRect_Draw(&screen->fade);
    Pos2W size(g_DefaultTextSize, g_DefaultTextSize);
    {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&screen->layout, g_SgFont00Part, pos);
        pos.y += g_DefaultTextSize * 0.5f;
        pos.y -= halfHeight;
        LayoutColor partColor = Layout_GetPartColorNamed(&screen->layout, g_SgFont00Part);
        int selectedColor = partColor.rgba[3] << 24 | 0x48300D;
        int normalColor = partColor.rgba[3] << 24 | 0xF0F0E1;
        for (unsigned int i = 0; i < 9; i++)
            Layout_ShowPartNamed(&screen->layout, g_SgFrameParts[i], 0);
        int row = 0;
        for (int i = 0; i < count; i++) {
            int id = screen->list.entries[i].group;
            const char *text = (const char *)Sg_GetEntryLayout((Sg *)screen, id);
            if (text) {
                int textColor = normalColor;
                if (i == cur.entry)
                    textColor = selectedColor;
                Pos2W textPos;
                textPos.x = pos.x;
                textPos.y = pos.y;
                CenterText(textPos, text);
                Layout_DrawText(&screen->layout, (const Vec2 *)&textPos, (const Vec2 *)&size, text, textColor, 0, 3);
                Pos2W framePos(0.0f, 0.0f);
                PlaceListFrame(screen, halfHeight, pos, row, framePos);
            }
        }
    }
    ShowProfileParts(screen, 1);
    Layout_ClearFlags(&screen->profileBarLayout, (unsigned int)(g_LayoutHidden));
    if (screen->mode == 1) {
        LayoutColor partColor = Layout_GetPartColorNamed(&screen->layoutB0, g_SgProfileFontParts[0]);
#ifdef CCC_PORT
        Subtitles_SetProfileAlpha(partColor.rgba[3]);
#endif
        if (partColor.rgba[3] && !cur.menuRow) {
            ShowProfileParts(screen, 0);
            Layout_SetFlags(&screen->profileBarLayout, (unsigned int)(g_LayoutHidden));
        }
        for (unsigned int i = 0; i < 11; i++) {
            Pos2W framePos;
            if (cur.voiceRow == i) {
                const char *partName = g_SgProfileUnderParts[i];
                LayoutColor rowColor;
                MarkVoiceRow(screen, partName, rowColor);
                Pos2W titlePos(0.0f, 0.0f);
                Layout_GetPartPos(
                    &screen->layoutB0, Layout_FindPart(&screen->layoutB0, g_SgProfileTitleParts[i]), (Vec2 *)&titlePos);
                Pos2W selectPos(0.0f, 0.0f);
                Layout_GetPartPos(&screen->layoutB0, Layout_FindPart(&screen->layoutB0, s_select), (Vec2 *)&selectPos);
                Pos2W firstPos(0.0f, 0.0f);
                Layout_ReadPartPos(&screen->layoutB0, g_SgProfileTitleParts[0], firstPos);
                framePos = Sub(Add(titlePos, selectPos), firstPos);
#ifdef CCC_PORT
                if (Language_Get() == LANGUAGE_ENGLISH && framePos.y)
                    framePos.y = English_GetQuestionTop(g_SgProfileTitleParts[i], framePos.y);
#endif
                Layout_SetPartPos(
                    &screen->layoutB0, Layout_FindPart(&screen->layoutB0, s_select), (const Vec2 *)&framePos);
            }
        }
        for (unsigned int i = 0; i < 11; i++) {
            int textColor = 0xFFF0FFFF;
            if (cur.voiceRow == i)
                textColor = 0xFF001D47;
            const char *partName = g_SgProfileFontParts[i];
            const char *text = VoiceName(screen, i);
            Pos2W pos(0.0f, 0.0f);
            Pos2W unused;
            CenterText(pos, text);
            pos.y += g_DefaultTextSize * 0.5f;
            Layout_DrawTextNamed(
                &screen->layoutB0, partName, (const Vec2 *)&size, text, (const Vec2 *)&pos, 16, 3, textColor, 1);
        }
        SgParams *params = &screen->params;
        InitProfileTextScale();
        const char *titlePart = s_font_00_7;
        const char *bodyPart = s_font_01_2;
        Pos2W zero(0.0f, 0.0f);
        switch (cur.textPage) {
            TEXT_PAGE(0)
            TEXT_PAGE(1)
            TEXT_PAGE(2)
            TEXT_PAGE(3)
        }
    }
    DrawProfileLayouts(screen);
}

#undef TEXT_PAGE

#undef TEXT_PAGE

void Sg_LoadAssets(Sg *sg)
{
    int step = sg->state.phase;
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
            Sg_SetState(&sg->state, Sg_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x429) || !LayoutRes_CenterScripts(0x42A) || !LayoutRes_CenterScripts(0x42B)) {
            Sg_SetState(&sg->state, Sg_Unload_method, 0);
            return;
        }
        Sg_SetPhase(&sg->state, 1);
        break;
    }
    case 1: {
        g_SgFiles.records.size = 0;
        g_SgFiles.records.data = File_Load(s_interface_sg_0000_bin, 0, (int *)&g_SgFiles.records.size, -1, 0, 0);
        ScreenState *state = &sg->state;
        const unsigned char *file = static_cast<const unsigned char *>(g_SgFiles.records.data);
        if (!file || !g_SgFiles.records.size) {
            Sg_SetState(state, Sg_Unload_method, 0);
            break;
        }
        if (g_SgFiles.records.size / sizeof(SgItem) != 12) {
            Sg_SetState(state, Sg_Unload_method, 0);
            break;
        }
        const unsigned char *source = file;
        int index = 0;
        SgItem *destination = sg->items;
        do {
            memcpy(destination, source, sizeof(SgItem));
            ++index;
            source += sizeof(SgItem);
            ++destination;
        } while (index < 12);
        Sg_SetState(state, Sg_UpdateOpen_method, 0);
        break;
    }
    }
}

inline void ShowLoadedImage(Sg *sg, SgParams *params, void *asset)
{
    if (SgAsset_IsLoaded(&sg->asset)) {
        if (!params->imageShown) {
            Layout_SetPartNamed(&sg->layout, s_chr_img, sg->asset.bank << 16);
            params->imageShown = 1;
        }
    } else {
        params->imageShown = 0;
    }
}

enum {
    NONE,
    NEXT,
    PREV
};

void Sg_UpdateSelect(Sg *sg, int unused)
{
    SgParams params = sg->params;
    switch (sg->state.phase) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            Sg_SetState(&sg->state, Sg_UpdateClose_method, 0);
        } else if (MenuInput_IsCirclePressed(3)) {
            char *name = Sg_GetCharaPakName(sg, sg->list.ids[params.entry]);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(&sg->layout, 5, 1, 0);
                Sg_SetPhase(&sg->state, 2);
            }
        } else {
            int count = sg->list.count;
            if (count >= 2) {
                int finalOldEntry = params.entry;
                int last = count - 1;
                int moved = MenuInput_SelectUpDownWrap((Selection *)&params, last, 0);
                if (moved) {
                    SgAsset_Request(&sg->asset, params.entry, sg->list.ids[params.entry]);
                    if (moved == 1) {
                        if (Sg_IsAllUnlocked(sg) == 1) {
                            Layout_PlayMotion(&sg->layout, 2, 1, 0);
                            Sg_RotateListForward(sg);
                        } else if (finalOldEntry == 0) {
                            Layout_PlayMotion(&sg->layout, 4, 1, 0);
                        } else {
                            Layout_PlayMotion(&sg->layout, 2, 1, 0);
                            Sg_RotateListForward(sg);
                        }
                    } else if (moved == 2) {
                        if (Sg_IsAllUnlocked(sg) == 1) {
                            Layout_PlayMotion(&sg->layout, 1, 1, 0);
                            Sg_RotateListBack(sg);
                        } else if (finalOldEntry == last) {
                            Layout_PlayMotion(&sg->layout, 3, 1, 0);
                        } else {
                            Layout_PlayMotion(&sg->layout, 1, 1, 0);
                            Sg_RotateListBack(sg);
                        }
                    }
                    Sg_SetPhase(&sg->state, 1);
                }
            }
        }
        break;
    case 1: {
        Layout *layout = &sg->layout;
        int motion = sg->layout.motion;
        if (Layout_GetFrame(layout) == 5) {
            switch (motion) {
            case 3:
                Sg_RefreshListParts(sg);
                break;
            case 4:
                Sg_RefreshUnlockedList(sg);
                break;
            }
        }
        if (Layout_IsMotionStop(layout))
            Sg_SetPhase(&sg->state, 0);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&sg->layout) && !Pak_PendingCount()) {
            Sg_SetPhase(&sg->state, 0);
            Sg_LoadChara(sg, sg->list.ids[params.entry]);
            params.menuRow = 0;
        }
        break;
    }
    ShowLoadedImage(sg, &params, &sg->asset);
    Sg_SetParam(&sg->state, &params);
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
    const char *text1 = (const char *)SgChara_MakeText1Path(sg, id);
    const char *text2 = (const char *)SgChara_MakeText2Path(sg, id);
    const char *text3 = (const char *)SgChara_MakeText3Path(sg, id);
    const char *text4 = (const char *)SgChara_MakeText4Path(sg, id);
    const char *textEx = (const char *)SgChara_MakeTextExPath(sg, id);
    if (!dat || !mob || !txb || !bin || !text1 || !text2 || !text3 || !text4)
        return 0;
    SgFiles *sgFiles = &g_SgFiles;
    Clear(sgFiles);
    sgFiles->lines.data = File_Load(bin, 0, (int *)&sgFiles->lines.size, -1, 0, 0);
    sgFiles->text[0] = File_Load(text1, 0, &sgFiles->size[0], -1, 0, 0);
    sgFiles->text[1] = File_Load(text2, 0, &sgFiles->size[1], -1, 0, 0);
    sgFiles->text[2] = File_Load(text3, 0, &sgFiles->size[2], -1, 0, 0);
    sgFiles->text[3] = File_Load(text4, 0, &sgFiles->size[3], -1, 0, 0);
    if (id == 8) {
        sgFiles->text[4] = File_Load(textEx, 0, &sgFiles->size[4], -1, 0, 0);
    } else {
        sgFiles->text[4] = 0;
        sgFiles->size[4] = 0;
    }
    if (LayoutRes_Load(dat, 0x42C, (int)1) && ResTable_Add(mob, 0x42C) && TexBank_Load((char *)txb, 0x265, 0) &&
        sgFiles->lines.data && sgFiles->lines.size == 0x580 && sgFiles->text[0] && sgFiles->size[0] == 0x800 &&
        sgFiles->text[1] && sgFiles->size[1] == 0x800 && sgFiles->text[2] && sgFiles->size[2] == 0x800 &&
        sgFiles->text[3] && sgFiles->size[3] == 0x800 && LayoutRes_CenterScripts(0x42C)) {
        Vec2A pos;
        SgParams params(sg->params);
        params.menuRow = 0;
        Sg_SetParam(&sg->state, &params);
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
        memcpy(&sg->lines, sgFiles->lines.data, sgFiles->lines.size);
        memcpy(&sg->texts, sgFiles->text[0], sgFiles->size[0]);
        memcpy(&sg->texts[1], sgFiles->text[1], sgFiles->size[1]);
        memcpy(&sg->texts[2], sgFiles->text[2], sgFiles->size[2]);
        memcpy(&sg->texts[3], sgFiles->text[3], sgFiles->size[3]);
        if (sgFiles->text[4] && sgFiles->size[4])
            memcpy(&sg->texts[4], sgFiles->text[4], sgFiles->size[4]);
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
StateOf<SgParams> *SgState_Ctor(StateOf<SgParams> *owner)
{
    owner->state.current = Sg_NoState_method;
    owner->state.previous = Sg_NoState_method;
    owner->state.phase = 0;
    owner->params.entry = 0;
    owner->params.menuRow = 0;
    owner->params.voiceRow = 0;
    owner->params.scroll = 0;
    owner->params.textPage = -1;
    owner->params.started = 0;
    owner->params.finished = 0;
    owner->params.f16 = 0;
    owner->params.imageShown = 0;
    return owner;
}
}

void SgState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

typedef void (Sg::*Fn)();

void Sg_CallState(const void *state, Sg *sg)
{
    if (HAS_METHOD(state))
        CALL_METHOD(sg, state);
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

void Sg_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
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

Addr Sg_Ctor(Sg *sg, unsigned int mode, unsigned int chara)
{
    Task_Ctor((Task *)sg, 0);
    sg->vtable = &Sg_vtable;
    Layout_Init(&sg->layout);
    Layout_Init(&sg->layoutB0);
    Layout_Init(&sg->layout110);
    Layout_Init(&sg->profileLayout);
    Layout_Init(&sg->profileBarLayout);
    SgState_Ctor((StateOf<SgParams> *)&sg->state);
    Layout_Ctor(&sg->indicator);
    SgAsset_Init(&sg->asset);
    FadeRect_Ctor(&sg->fade, 0xb4000000, 3, 1, 0);
    ScrollBar_Ctor(&sg->scrollBar);
    __vec_new(sg->items, 0xc, 0x60, SgItem_Ctor);
    SgLines_Ctor(sg->lines);
    __vec_new(sg->texts, 5, 0x800, SgText_Ctor);
    SgList_Ctor(&sg->list);
    IntRing_Ctor(sg->rings);
    IntRing_Ctor(&sg->rings[1]);
    g_RootTask = g_RootTask;
    IntRing_Ctor(&sg->rings[2]);
    IntRing_Ctor(&sg->rings[3]);
    sg->mode = 0;
    sg->openMode = mode;
    sg->openChara = chara;
    sg->savedVoice = 0xffffffff;
    sg->profileReady = 1;
    Event_SetCurrentBusy();
    Task_AddChild(g_RootTask, (Task *)sg);
    Task_SetPriority((Task *)sg, 7);
    Sg_SetState(&sg->state, Sg_LoadPack_method, 0);
    LoadScreen_SetMode(0);
    return (Addr)sg;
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
    Pak_Release((Addr)(path));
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

inline void Tint3(Sg *sg, Layout *layout, LayoutColor color)
{
    for (int i = 0; i < sg->indicator.partCount; i++)
        Layout_OverridePartColor(layout, i, color);
}

void Sg_UpdateOpen(Sg *menu)
{
    SgParams shown = menu->params;
    if (!shown.started)
        return;
    switch (menu->state.phase) {
    case 0: {
        GalleryList gallery = SgList_Get();
        Pos2 offset;
        menu->list = gallery;
        SgList_Dtor(&gallery, 2);
        Layout_Setup(&menu->layout, 0x429, 0x429, 0x258, 0, 1);
        Layout_SetLayer(&menu->layout, 2);
        Layout *layout = &menu->layoutB0;
        Layout_Setup(layout, 0x42A, 0x42A, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        layout = &menu->layout110;
        Layout_Setup(layout, 0x42B, 0x42B, 0x258, 0, 1);
        Layout_SetLayer(layout, 1);
        Layout_SetFlags(layout, g_LayoutHidden);
        Sg_SetupListParts(menu);
        SgParams params = menu->params;
        int image = menu->list.ids[params.entry];
        SgAsset_Request(&menu->asset, params.entry, image);
        MenuIndicator_Init(&menu->indicator);
        LayoutColor noColor;
        noColor.word = 0;
        Tint3(menu, &menu->indicator, noColor);
        offset.x = 0.0f;
        offset.y = 0.0f;
        Layout_SetAllPartOffsets(&menu->indicator, (const Vec2 *)&offset);
        Layout_SetLayer(&menu->indicator, 2);
        Layout_SetPriority(&menu->indicator, 14);
        if (menu->openMode == 0) {
            Layout_PlayMotion(&menu->layout, 0, 0, 0);
            Sg_SetPhase(&menu->state, 1);
        } else {
            int id = menu->openChara;
            const char *name = Sg_GetCharaPakName(menu, id);
            if (name) {
                Pak_Request(name, 0, -1, 0, 0);
                Layout_PlayMotion(&menu->layout, 5, 1, 0);
                Layout_SkipToEnd(&menu->layout);
                SgParams params2 = menu->params;
                params2.entry = id;
                Sg_SetParam(&menu->state, &params2);
                Sg_SetPhase(&menu->state, 2);
            } else {
                Sg_SetPhase(&menu->state, 10);
            }
        }
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout))
            Sg_SetState(&menu->state, Sg_UpdateMain_method, 0);
        break;
    case 2:
        if (Layout_IsMotionStop(&menu->layout) && Pak_PendingCount() == 0) {
            if (Sg_LoadChara(menu, menu->openChara)) {
                menu->profileReady = 0;
                Layout_SetFlags(&menu->profileLayout, g_LayoutHidden);
                Sg_SetPhase(&menu->state, 3);
            } else {
                Sg_SetPhase(&menu->state, 10);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(&menu->profileLayout))
            Sg_SetPhase(&menu->state, 4);
        break;
    case 4:
        menu->profileReady = 1;
        Layout_ClearFlags(&menu->profileLayout, g_LayoutHidden);
        Sg_SetState(&menu->state, Sg_UpdateMain_method, 0);
        break;
    case 10:
        Sg_SetState(&menu->state, Sg_Unload_method, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    }
}
