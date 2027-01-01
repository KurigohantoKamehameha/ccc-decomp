#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/force_inline.h"
#include "game/info_matrix.h"
#include "game/array_funcs.h"
#include "game/asset_selection.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/gfx_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_matrix_ex_funcs.h"
#include "game/info_matrix_funcs.h"
#include "game/info_matrix_globals.h"
#include "game/info_matrix_groups_funcs.h"
#include "game/info_matrix_rules_funcs.h"
#include "game/info_matrix_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_groups.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_field_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"

#ifdef CCC_PORT
#include "../../port/compat/menu_pointer.h"
#endif

extern "C" {
extern StateOf<InfoMatrixParams> *InfoMatrixState_Ctor(StateOf<InfoMatrixParams> *s);
extern REF(const char) g_InfoMatrixPanelParts[2];
extern REF(const char) g_InfoMatrixPanelLevelParts[4];
extern int g_InfoMatrixMtxTab00Part;
extern int g_InfoMatrixMtxCgr00Part;
extern REF(const char) g_InfoMatrixDataPaths[8];
extern REF(const char) g_InfoMatrixTextPaths[8];
extern REF(const char) g_InfoMatrixTexPaths[8];
extern int g_InfoMatrixEntryScaleReady;
extern int g_InfoMatrixEntrySmallScaleReady;
extern int g_InfoMatrixEntryTextSizeReady;
extern int g_InfoMatrixEntryTextSize2Ready;
extern int g_InfoMatrixEntryTextSize3Ready;
extern Pos2 g_InfoMatrixEntryScale;
extern Pos2 g_InfoMatrixEntrySmallScale;
extern Pos2 g_InfoMatrixEntryTextSize;
extern Pos2 g_InfoMatrixEntryTextSize2;
extern Pos2 g_InfoMatrixEntryTextSize3;
extern REF(char) g_InfoMatrixTabParts[6];
extern const int g_InfoMatrixRuleIds[27];
extern const int g_InfoMatrixTabGroups1[6];
extern const int g_InfoMatrixTabGroups2[6];
extern const int g_InfoMatrixTabGroups3[4];
extern int g_InfoMatrixHeaderScaleReady;
extern int g_InfoMatrixHeaderSmallScaleReady;
extern int g_InfoMatrixHeaderTextSizeReady;
extern int g_InfoMatrixHeaderDigitSizeReady;
extern int g_InfoMatrixHeaderTallTextSizeReady;
extern Vec2 g_InfoMatrixHeaderScale;
extern Vec2 g_InfoMatrixHeaderSmallScale;
extern Vec2 g_InfoMatrixHeaderTextSize;
extern Vec2 g_InfoMatrixHeaderDigitSize;
extern Vec2 g_InfoMatrixHeaderTallTextSize;
extern const PartId g_InfoMatrixParts[1];
extern const PartId g_InfoMatrixTabBarParts[4];
extern const PartId g_InfoMatrixMainParts[1];
extern const PartId g_InfoMatrix170Parts[16];
extern REF(const char) g_InfoMatrixOpenParts[6];
extern const int g_InfoMatrixNumberImages[8];
extern int g_InfoMatrixDetailTextSizeReady;
extern int g_InfoMatrixDetailTextSize2Ready;
extern Pos2 g_InfoMatrixDetailTextSize;
extern Pos2 g_InfoMatrixDetailTextSize2;
extern REF(const char) g_InfoMatrixDetailSharCsr01Part;
extern REF(const char) g_InfoMatrixDetailSharCsr02Part;
extern const int g_InfoMatrixCharaImages[8];
extern REF(const char) g_InfoMatrixSharCsr01Part;
extern REF(const char) g_InfoMatrixShar32x3201Part;
extern REF(const char) g_InfoMatrixSharCsr02Part;
extern REF(const char) g_InfoMatrixShar32x3202Part;
extern REF(const char) g_InfoMatrixMtxWiseup00Part;
extern REF(const char) g_InfoMatrixFont01Part2;
extern REF(const char) g_InfoMatrixFont02Part;
extern REF(const char) g_InfoMatrixFont06Part;
extern REF(const char) g_InfoMatrixFont03Part;
extern REF(const char) g_InfoMatrixFont04Part;
extern REF(const char) g_InfoMatrixFont05Part;
extern REF(const char) g_InfoMatrixMtxRank00Part;
extern REF(const char) g_InfoMatrixMtxCls00Part;
extern REF(const char) g_InfoMatrixMtxWiseup01Part;
extern REF(const char) g_InfoMatrixMtxSkill00Part;
extern ScreenStateFunc InfoMatrix_NoState_method;
extern const ScreenStateFunc InfoMatrix_LoadPack_method, InfoMatrix_LoadAssets_method, InfoMatrix_Unload_method,
    InfoMatrix_ReleasePack_method, InfoMatrix_Finish_method, InfoMatrix_UpdateOpen_method,
    InfoMatrix_UpdateClose_method, InfoMatrix_UpdateMain_method;
extern char s_pack_infomatrixex[UNSIZED], s_pack_infomatrixex_pak[];
extern const char s_interface_infomatrixex_0001_dat[UNSIZED], s_interface_infomatrixex_0002_dat[UNSIZED],
    s_interface_infomatrixex_0003_dat[UNSIZED], s_interface_infomatrixex_0004_dat[UNSIZED],
    s_interface_infomatrixex_0001_mob[UNSIZED], s_interface_infomatrixex_0002_mob[UNSIZED],
    s_interface_infomatrixex_0003_mob[UNSIZED], s_interface_infomatrixex_0004_mob[UNSIZED],
    s_interface_infomatrixex_0000_txb[UNSIZED], s_interface_infomatrixex_msg_bin[UNSIZED], s_main_bg[UNSIZED],
    s_mtx_b01[UNSIZED], s_shar_32x32_00_3[UNSIZED], s_shar_csr_00_2[UNSIZED], s_font_00[UNSIZED], s_mtx_slt_02[UNSIZED],
    s_mtx_no_01[UNSIZED];
}

int InfoMatrix_CheckRule(MenuGroupData *data, int id, Addr selection)
{
    unsigned int i;
    if (id < 0 || id >= 27)
        return 0;
    int flags[6] = {-1};
    int extra[6] = {-1};
    if (!InfoMatPop_GetFlagTables(selection, (unsigned int *)flags, (unsigned int *)extra))
        return 0;
    int active0 = Flag_Get(flags[0]) != 0;
    int active1 = Flag_Get(flags[1]) != 0;
    int active2 = Flag_Get(flags[2]) != 0;
    int active3 = Flag_Get(flags[3]) != 0;
    int active4 = Flag_Get(flags[4]) != 0;
    int active5 = Flag_Get(flags[5]) != 0;
    if (active0 && active1 && active2 && active3 && active4 && active5)
        return 1;
    i = 0;
    const signed char *row0 = data->ids[0];
    const signed char *row1 = data->ids[1];
    const signed char *row2 = data->ids[2];
    const signed char *row3 = data->ids[3];
    const signed char *row4 = data->ids[4];
    const signed char *row5 = data->ids[5];
    for (; (int)i < 16; ++i) {
        if (row0[i] == id)
            return active0;
        if (row1[i] == id)
            return active1;
        if (row2[i] == id)
            return active2;
        if (row3[i] == id)
            return active3;
        if (row4[i] == id)
            return active4;
        if (row5[i] == id)
            return active5;
    }
    return 0;
}

bool InfoMatrix_Open(int mode, int chara)
{
    if (!g_InfoMatrix) {
        struct InfoMatrixParams *infoMatrixParams = 0;
        struct InfoMatrixParams *created = (struct InfoMatrixParams *)Mem_New(0x6260);
        if (created) {
            InfoMatrix_Init((InfoMatrix *)created, mode, chara);
            infoMatrixParams = created;
        }
        g_InfoMatrix = (InfoMatrix *)infoMatrixParams;
    }
    return g_InfoMatrix != 0;
}

void InfoMatrix_Close(void)
{
    if (g_InfoMatrix) {
        g_InfoMatrix->done = 1;
        g_InfoMatrix = 0;
    }
}

Addr InfoMatrix_Get(void)
{
    return (Addr)g_InfoMatrix;
}

int InfoMatrix_GetLevel(int id)
{
    struct {
        int words[8];
        int extra[7];
    } scratch;

    unsigned int i;
    int count;
    const int *cursor;
    if (id >= 0 && InfoMatPop_GetFlagTables(id, (unsigned int *)&scratch.words[2], (unsigned int *)scratch.extra)) {
        count = 0;
        i = 1;
        cursor = scratch.words + 1;
        goto loop;
    }
    return 0;
loop:
    do {
        int flag = cursor[2];
        if (flag >= 0 && Flag_Get(flag)) {
            ++count;
        }
        ++i;
        ++cursor;
    } while (i < 6);
    int lower = 0;
    int value = 0;
    if (count >= lower) {
        if (5 < count) {
            count = 5;
        }
        value = count;
    }
    return value;
}

int InfoMatrix_GetFirstLevel(void)
{
    struct {
        int words[8];
        int extra[7];
    } scratch;

    unsigned int i;
    int count;
    const int *cursor;
    if (InfoMatPop_GetFlagTables(0, (unsigned int *)&scratch.words[2], (unsigned int *)scratch.extra)) {
        count = 0;
        i = 1;
        cursor = scratch.words + 1;
        goto loop;
    }
    return 0;
loop:
    do {
        int flag = cursor[2];
        if (flag >= 0 && Flag_Get(flag)) {
            ++count;
        }
        ++i;
        ++cursor;
    } while (i < 6);
    int lower = 0;
    int value = 0;
    if (count >= lower) {
        if (5 < count) {
            count = 5;
        }
        value = count;
    }
    return value;
}

Addr InfoMatrix_GetRulesById(int id)
{
    int index = InfoMatPop_IdToIndex(id);
    Addr rules = InfoMatrix_GetRules(index);
    return rules;
}

typedef struct Rules Rules;

int InfoMatrix_GetIconState(int id)
{
    if (id == 0x1D) {
        id = 0x1C;
    }
    Rules *rules = (Rules *)InfoMatrix_GetRulesById(id);
    if (!rules) {
        return 0;
    }

    Rules *volatile savedRules = rules;
    int index = InfoMatPop_GetIndex(id);
    int isComplete = InfoMatrix_CheckRule((MenuGroupData *)savedRules, 4, index);
    Rules *ruleData = savedRules;
    if (isComplete) {
        return 2;
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)ruleData, 5, index)) {
        return 1;
    }
    return 0;
}

struct S1 {
    char pad0[0x8];
    int rules[1];
};

Addr InfoMatrix_GetRules(Addr index)
{
    if (index < 0) {
        return 0;
    }
    if ((index < 8) == 0) {
        return 0;
    }
    return ((S1 *)&g_InfoMatrixFiles)->rules[index];
}

// Two entries in a row have the same name.
#define NAME_IMAGE(first, id, size)                                                                                    \
    case first:                                                                                                        \
    case first + 1:                                                                                                    \
        *image = id;                                                                                                   \
        *width = size;                                                                                                 \
        return 1

bool InfoMatrix_GetNameImage(Addr unused, int entry, int *image, int *width)
{
    if (entry < 0)
        return 0;
    switch (entry) {
        NAME_IMAGE(0, 0x13D008E, 0x6D);
        NAME_IMAGE(2, 0x13D0065, 0x60);
        NAME_IMAGE(4, 0x13D0058, 0x53);
        NAME_IMAGE(6, 0x13D0053, 0x46);
        NAME_IMAGE(8, 0x13D0059, 0x53);
        NAME_IMAGE(10, 0x13D0096, 0xB0);
        NAME_IMAGE(12, 0x13D005A, 0x53);
        NAME_IMAGE(14, 0x13D008F, 0x6D);
        NAME_IMAGE(16, 0x13D0066, 0x60);
        NAME_IMAGE(18, 0x13D006C, 0x7A);
        NAME_IMAGE(20, 0x13D0067, 0x60);
        NAME_IMAGE(22, 0x13D005B, 0x53);
        NAME_IMAGE(24, 0x13D0090, 0x6D);
        NAME_IMAGE(26, 0x13D0093, 0x7A);
        NAME_IMAGE(28, 0x13D004C, 0x39);
        NAME_IMAGE(30, 0x13D0091, 0x6D);
        NAME_IMAGE(32, 0x13D0068, 0x60);
    case 35:
        *image = 0x13D005C;
        *width = 0x53;
        return 1;
    case 34:
        *image = 0x13D005D;
        *width = 0x53;
        return 1;
        NAME_IMAGE(36, 0x13D005E, 0x53);
        NAME_IMAGE(38, 0x13D0069, 0x60);
        NAME_IMAGE(40, 0x13D0092, 0x6D);
        NAME_IMAGE(42, 0x13D0094, 0x7A);
        NAME_IMAGE(44, 0x13D0054, 0x46);
        NAME_IMAGE(46, 0x13D008D, 0x60);
    case 48:
        *image = 0x13D0052;
        *width = 0x46;
        return 1;
    }
    return 0;
}

InfoMatrix *InfoMatrix_Init(InfoMatrix *matrix, int openedFromGame, int startChara)
{
    Task_Ctor((Task *)matrix, 0);
    matrix->vtable = &InfoMatrix_vtable;
    Layout_Init(&matrix->layout);
    Layout_Init(&matrix->tabLayout);
    Layout_Init(&matrix->mainLayout);
    Layout_Init(&matrix->layout170);
    __vec_new(matrix->charaIcons, 8, sizeof(Surface), Surface_Ctor);
    __vec_new(matrix->numbers, 8, sizeof(Surface), Surface_Ctor);
    __vec_new(matrix->icons, 5, sizeof(Surface), Surface_Ctor);
    __vec_new(matrix->surfaces860, 8, sizeof(Surface), Surface_Ctor);
    __vec_new(matrix->surfacesAE0, 13, sizeof(Surface), Surface_Ctor);
    __vec_new(matrix->surfacesEF0, 3, sizeof(Surface), Surface_Ctor);
    __vec_new(matrix->surfacesFE0, 3, sizeof(Surface), Surface_Ctor);
    Surface_Ctor(&matrix->matrixIcon);
    __vec_new(matrix->surfaces1120, 3, sizeof(Surface), Surface_Ctor);
    ScreenState *state = &matrix->state;
    InfoMatrixState_Ctor((StateOf<InfoMatrixParams> *)state);
    Layout_Ctor(&matrix->indicator1240);
    Layout_Ctor(&matrix->indicator12A0);
    matrix->openStep = 0;
    matrix->tab = 0;
    matrix->viewMode = 0;
    matrix->charaPanelState = 0;
    matrix->openedFromGame = openedFromGame;
    FileBuf_Ctor(&matrix->text);
    InfoMatrixRules_Ctor(matrix->rules);
    InfoMatrixGroups_Ctor(&matrix->current);
    __vec_new(matrix->groups, 8, sizeof(MenuGroups), InfoMatrixGroups_Ctor);
    ScrollBar_Ctor(&matrix->scrollBar);
    matrix->level = 0;
    matrix->startChara = startChara;
    matrix->tabMoving = 0;
    for (int i = 0; i < 8; i++)
        matrix->texts[i] = 0;
    Task_AddChild(g_RootTask, (Task *)matrix);
    Task_SetPriority((Task *)matrix, 7);
    InfoMatrix_SetState(state, InfoMatrix_LoadPack_method, 0);
    LoadScreen_SetMode(0);
    if (matrix->openedFromGame == 1)
        GameState_Set(1);
    return matrix;
}

void InfoMatrix_Dispose(InfoMatrix *matrix, unsigned int mode)
{
    if (matrix != 0) {
        matrix->vtable = &InfoMatrix_vtable;
        ScrollBar_Dtor(&matrix->scrollBar, 2);
        __vec_delete(matrix->groups, 8, 0x810, InfoMatrixGroups_Dtor, 0, 0);
        InfoMatrixGroups_Dtor((Addr)&matrix->current, 2);
        InfoMatrixRules_Dtor(matrix->rules, 2);
        FileBuf_Dtor((Addr)&matrix->text, 2);
        Layout_Dtor((Layout *)(Addr)&matrix->indicator12A0, 2);
        Layout_Dtor((Layout *)(Addr)&matrix->indicator1240, 2);
        InfoMatrixState_Dtor(&matrix->state, 2);
        __vec_delete(matrix->surfaces1120, 3, 0x50, Surface_Dtor, 0, 0);
        Surface_Dtor(&matrix->matrixIcon, 2);
        __vec_delete(matrix->surfacesFE0, 3, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(matrix->surfacesEF0, 3, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(matrix->surfacesAE0, 0xd, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(matrix->surfaces860, 8, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(matrix->icons, 5, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(matrix->numbers, 8, 0x50, Surface_Dtor, 0, 0);
        __vec_delete(matrix->charaIcons, 8, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete((Layout *)(Addr)&matrix->layout170, 2);
        Layout_Delete((Layout *)(Addr)&matrix->mainLayout, 2);
        Layout_Delete((Layout *)(Addr)&matrix->tabLayout, 2);
        Layout_Delete((Layout *)(Addr)&matrix->layout, 2);
        Task_Dtor((Task *)matrix, 0);
        if ((mode & 1) != 0) {
            Mem_Free(matrix);
        }
    }
}

void InfoMatrix_LoadPack(InfoMatrix *matrix)
{
    switch (matrix->state.phase) {
    case 0:
        Pak_Request(s_pack_infomatrixex, 0, -1, 0, 0);
        InfoMatrix_SetPhase(&matrix->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            InfoMatrix_SetState(&matrix->state, InfoMatrix_LoadAssets_method, false);
        break;
    }
}

void InfoMatrix_UpdateMain(InfoMatrix *matrix)
{
    int openStep;

    openStep = matrix->openStep;
    if (openStep < 2) {
        if (openStep > 0) {
            InfoMatrix_UpdateList(matrix);
            return;
        }
    } else if (openStep < 3) {
        InfoMatrix_UpdateDetail(matrix);
    }
}

void InfoMatrix_UpdateClose(InfoMatrix *matrix)
{
    InfoMatrix_SetState(&matrix->state, InfoMatrix_Unload_method, 0);
}

void InfoMatrix_Unload(InfoMatrix *matrix)
{
    int i, j;
    if (matrix->openedFromGame == 1)
        GameState_Set(0);
    ScrollBar_Release(&matrix->scrollBar);
    MenuIndicator_Release(&matrix->indicator12A0);
    MenuIndicator_Release(&matrix->indicator1240);
    Layout_Release(&matrix->layout170);
    Layout_Release(&matrix->mainLayout);
    Layout_Release(&matrix->tabLayout);
    Layout_Release(&matrix->layout);
    for (i = 7; i >= 0; i--)
        TexBank_Free(i + 0x13E);
    TexBank_Free(0x13D);
    ResTable_Remove(0x423);
    ResTable_Remove(0x422);
    ResTable_Remove(0x421);
    ResTable_Remove(0x420);
    LayoutRes_Unload(0x422);
    LayoutRes_Unload(0x421);
    LayoutRes_Unload(0x420);
    LayoutRes_Unload(0x41F);
    for (j = 7; j >= 0; j--) {
        File_Free(g_InfoMatrixFiles.models[j]);
        g_InfoMatrixFiles.models[j] = 0;
        File_Free(g_InfoMatrixFiles.images[j]);
        g_InfoMatrixFiles.images[j] = 0;
    }
    FileRef_Free((FileRef *)&g_InfoMatrixFiles);
    InfoMatrix_SetState(&matrix->state, InfoMatrix_ReleasePack_method, 0);
}

void InfoMatrix_ReleasePack(InfoMatrix *matrix)
{
    Pak_Release((Addr)(&s_pack_infomatrixex_pak));
    InfoMatrix_SetState(&matrix->state, InfoMatrix_Finish_method, 0);
}

extern "C" void InfoMatrix_Finish(InfoMatrix *matrix)
{
    InfoMatrixParams params = matrix->params;
    params.finished = 1;
    InfoMatrix_SetParam(&matrix->state, &params);
}

typedef struct D {
    int d[0x5EC / 4];
} D;

void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id)
{
    D *rules = (D *)InfoMatrix_GetRules(InfoMatrix_GetRulesId(matrix, (Addr)id));
    if (rules)
        (*(D *)&matrix->rules) = *rules;
    InfoMatrix_InitGroups(&matrix->current, (Addr)id, (const MenuGroupData *)((D *)&matrix->rules));
    InfoMatrixEx_UpdateSurface(matrix, id);
}

void InfoMatrix_UpdateCharaPanel(InfoMatrix *matrix)
{
    int *chara = &matrix->params.chara;
    if (matrix->charaPanelState == 1) {
        Layout_ClearFlags(&matrix->layout, g_LayoutHidden);
        Layout_PlayMotion(&matrix->layout, 2, 0, 0);
        matrix->charaPanelState = 2;
        bool isKnown = InfoMatrix_GetCharaName(matrix, *chara) != 0;
        for (unsigned int i = 0; i < 2; i++)
            Layout_ShowPartNamed(&matrix->layout, g_InfoMatrixPanelParts[i], isKnown);
    }
    if (Layout_IsMotionStopAt(&matrix->layout, 2) && matrix->charaPanelState == 2) {
        matrix->charaPanelState = 3;
    } else if (matrix->charaPanelState == 3) {
        InfoMatPop_IndexToId(*chara);
        if (InfoMatrix_IsCharaKnown(matrix, *chara))
            matrix->charaPanelState = 4;
    } else if (matrix->charaPanelState == 4) {
        InfoMatrix_UpdateLevel(matrix);
        matrix->charaPanelState = 5;
        Layout_PlayMotion(&matrix->layout, 1, 1, 0);
        Layout_ClearFlags(&matrix->layout, g_LayoutHidden);
        bool isKnown = InfoMatrix_GetCharaName(matrix, *chara) != 0;
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&matrix->layout, g_InfoMatrixPanelLevelParts[i], isKnown);
        int id = *chara;
        int image = -1;
        InfoMatrix_GetCharaTexture(matrix, id, &image);
        if (!InfoMatrix_IsCharaKnown(matrix, id))
            image = -1;
        InfoMatrixEx_SetCharacterImage(matrix, image);
    } else if (Layout_IsMotionStopAt(&matrix->layout, 1) && matrix->charaPanelState == 5) {
        matrix->charaPanelState = 0;
    }
}

void InfoMatrix_GetCharaTexture(InfoMatrix *infoMatrix, int index, int *out)
{
    int last;
    int texture = -1;
    if ((index >= 0) && (index <= (last = 7))) {
        last = index;
        texture = (last + 0x13E) << 16;
    }
    *out = texture;
}

struct S2 {
    int images[1];
};

struct S3 {
    int images[1];
};

extern "C" {
extern S2 g_InfoMatrixTabImages;
extern S3 g_InfoMatrixCategoryImages;
}

void InfoMatrix_SetTabImages(InfoMatrix *matrix)
{
    if (!(matrix->tab < 0)) {
        if (!((matrix->tab < 4) == 0)) {
            Layout_SetPartNamed(&matrix->tabLayout, (const char *)AS_POINTER(g_InfoMatrixMtxTab00Part),
                g_InfoMatrixTabImages.images[matrix->tab]);
            Layout_SetPartNamed(&matrix->tabLayout, (const char *)AS_POINTER(g_InfoMatrixMtxCgr00Part),
                g_InfoMatrixCategoryImages.images[matrix->tab]);
        }
    }
}

unsigned int InfoMatrix_IsCharaKnown(InfoMatrix *matrix, UAddr chara)
{
    int flags[12];
    flags[0] = -1;
    flags[1] = -1;
    flags[2] = -1;
    flags[3] = -1;
    flags[4] = -1;
    flags[5] = -1;
    flags[6] = -1;
    flags[7] = -1;
    flags[8] = -1;
    flags[9] = -1;
    flags[10] = -1;
    flags[11] = -1;
    if (InfoMatPop_GetFlagTables(chara, (unsigned int *)flags, (unsigned int *)&flags[6])) {
        int hiddenFlag = flags[0] - 1;
        if (Flag_Get(flags[0]))
            return 1;
        if (Flag_Get(hiddenFlag))
            return 1;
    }
    return 0;
}

Addr InfoMatrix_GetRulesId(InfoMatrix *infoMatrix, Addr id)
{
    return id;
}

UAddr InfoMatrix_GetCharaName(InfoMatrix *matrix, int chara)
{
    int flags[12];
    flags[0] = -1;
    flags[1] = -1;
    flags[2] = -1;
    flags[3] = -1;
    flags[4] = -1;
    flags[5] = -1;
    flags[6] = -1;
    flags[7] = -1;
    flags[8] = -1;
    flags[9] = -1;
    flags[10] = -1;
    flags[11] = -1;
    UAddr name = 0;
    if (InfoMatPop_GetFlagTables(chara, (unsigned int *)flags, (unsigned int *)&flags[6])) {
        int hiddenFlag = flags[0] - 1;
        if (Flag_Get(flags[0]))
            name = (UAddr)Chunk_Find(&matrix->text, chara * 2 + 1);
        else if (Flag_Get(hiddenFlag))
            name = (UAddr)Chunk_Find(&matrix->text, chara * 2);
    }
    return name;
}

int InfoMatrix_GetEntryState(InfoMatrix *matrix, int entry)
{
    if (entry < 0 || entry >= 3)
        return 0x30;
    InfoMatrixParams *params = &matrix->params;
    return InfoMatrix_GetIdEntryState(matrix, InfoMatPop_IndexToId(*(int *)params), entry);
}

Addr InfoMatrix_GetCurrentText(InfoMatrix *infoMatrix)
{
    if (infoMatrix->viewMode == 1) {
        InfoMatrixParams *infoMatrixParams = &infoMatrix->params;
        return (Addr)InfoMatrix_GetText(infoMatrix, infoMatrixParams->chara, infoMatrix->tab, infoMatrixParams->slot);
    }
    return 0;
}

int InfoMatrix_UpdateLevel(InfoMatrix *matrix)
{
    int result = InfoMatrix_GetLevel(matrix->params.chara);
    matrix->level = result;
    return result;
}

void InfoMatrix_InitGroups(MenuGroups *groups, Addr id, const MenuGroupData *data)
{
    int i;
    memset(groups->enabled, -1, sizeof(groups->enabled));
    memset(groups->related, -1, sizeof(groups->related));
    memset(groups->blocked, -1, sizeof(groups->blocked));
    memset(groups->slots, -1, sizeof(groups->slots));
    for (i = 0; i < 6; ++i)
        groups->selected[i] = 0;
    InfoMatrixGroups_MarkSeen(groups);
    groups->data = *data;
    int first[6] = {-1};
    int second[6] = {-1};
    if (InfoMatPop_GetFlagTables(id, (unsigned int *)first, (unsigned int *)second)) {
        InfoMatrixGroups_Setup(groups, first, second, id);
    }
}

unsigned int InfoMatrix_HasAnyGroup(UAddr groups, unsigned int index)
{
    int hasAvailableGroup;
    int group;

    group = 0;
    do {
        hasAvailableGroup = InfoMatrixEx_HasAvailableGroup((MenuGroups *)((unsigned int *)groups), group, index);
        group = group + 1;
        if (hasAvailableGroup != 0) {
            return 1;
        }
    } while (group < 0x1b);
    return 0;
}

struct O {
    char p[0x214];
    float pulse;
    float pulseStep;
};

void InfoMatrix_UpdatePulse(void *groupsArg)
{
    O *pulsing = (O *)groupsArg;
    float pulse;
    pulsing->pulse += pulsing->pulseStep;
    pulse = pulsing->pulse;
    if (!(pulse < 255.0f)) {
        pulsing->pulseStep = -pulsing->pulseStep;
        pulsing->pulse = 255.0f;
    } else if (pulse <= 0.0f) {
        pulsing->pulseStep = -pulsing->pulseStep;
        pulsing->pulse = 0.0f;
    }
}

struct HH {
    int sub, id;
    REF(InfoMatrix) s;

    HH(InfoMatrix *a, int b, int c) : sub(c), id(b), s(a) {}
};

inline int Same(int v)
{
    int k = v;
    if (k != v)
        k = 0;
    return k;
}

// The states of one entry come in pairs, unlocked and locked, for each of its three pages.
// Original bug: another page falls into the next entry.
#define ID_ENTRY(entry, first)                                                                                         \
    case entry:                                                                                                        \
        switch (Same(k2)) {                                                                                            \
        case 0:                                                                                                        \
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))                                         \
                return first;                                                                                          \
            else                                                                                                       \
                return first + 1;                                                                                      \
        case 1:                                                                                                        \
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))                                         \
                return first + 2;                                                                                      \
            else                                                                                                       \
                return first + 3;                                                                                      \
        case 2:                                                                                                        \
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))                                         \
                return first + 4;                                                                                      \
            else                                                                                                       \
                return first + 5;                                                                                      \
        }

int InfoMatrix_GetIdEntryState(InfoMatrix *matrix, int id, int sub)
{
    HH h(matrix, id, sub);
    int idx = InfoMatPop_GetIndex(id);
    id = h.id;
    int k2 = Same(h.sub);
    matrix = h.s;
    if (idx < 0)
        return 0x30;
    switch (id) {
        ID_ENTRY(0x24, 0);
        ID_ENTRY(0x22, 6);
        ID_ENTRY(0x29, 12);
        ID_ENTRY(0x25, 18);
        ID_ENTRY(0x23, 24);
        ID_ENTRY(0x27, 30);
        ID_ENTRY(0xE, 36);
        ID_ENTRY(0x14, 42);
    }
    return 0x30;
}

void InfoMatrix_LoadAssets(InfoMatrix *matrix)
{
    switch (matrix->state.phase) {
    case 0: {
        g_InfoMatrixFiles.records.data = 0;
        g_InfoMatrixFiles.records.size = 0;
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = 0;
            g_InfoMatrixFiles.images[i] = 0;
        }
        if (!LayoutRes_Load(s_interface_infomatrixex_0001_dat, 0x41F, (int)1) ||
            !LayoutRes_Load(s_interface_infomatrixex_0002_dat, 0x420, (int)1) ||
            !LayoutRes_Load(s_interface_infomatrixex_0003_dat, 0x421, (int)1) ||
            !LayoutRes_Load(s_interface_infomatrixex_0004_dat, 0x422, (int)1) ||
            !ResTable_Add(s_interface_infomatrixex_0001_mob, 0x420) ||
            !ResTable_Add(s_interface_infomatrixex_0002_mob, 0x421) ||
            !ResTable_Add(s_interface_infomatrixex_0003_mob, 0x422) ||
            !ResTable_Add(s_interface_infomatrixex_0004_mob, 0x423) ||
            !TexBank_Load((char *)s_interface_infomatrixex_0000_txb, 0x13D, 0)) {
            InfoMatrix_SetState(&matrix->state, InfoMatrix_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x41F) || !LayoutRes_CenterScripts(0x420) || !LayoutRes_CenterScripts(0x421) ||
            !LayoutRes_CenterScripts(0x422)) {
            InfoMatrix_SetState(&matrix->state, InfoMatrix_Unload_method, 0);
            return;
        }
        InfoMatrix_SetPhase(&matrix->state, 1);
        break;
    }
    case 1: {
        if (!FileRef_Load((Addr)s_interface_infomatrixex_msg_bin, (FileRef *)&g_InfoMatrixFiles.records,
                (Addr)&g_InfoMatrixFiles.records.size)) {
            InfoMatrix_SetState(&matrix->state, InfoMatrix_Unload_method, 0);
            break;
        }
        ScreenState *state = &matrix->state;
        FileRef_Set((PopupDialog *)&matrix->text, (Addr)g_InfoMatrixFiles.records.data, g_InfoMatrixFiles.records.size);
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = File_Load(g_InfoMatrixDataPaths[i], 0, 0, -1, 0, 0);
            g_InfoMatrixFiles.images[i] = File_Load(g_InfoMatrixTextPaths[i], 0, 0, -1, 0, 0);
        }
        for (int i = 0; i < 8; ++i)
            matrix->texts[i] = (InfoMatrixText *)g_InfoMatrixFiles.images[i];
        for (unsigned int i = 0; i < 8; ++i)
            TexBank_Load((char *)(g_InfoMatrixTexPaths[i]), i + 0x13E, 0);
        InfoMatrix_SetState(state, InfoMatrix_UpdateOpen_method, 0);
        break;
    }
    }
}

void InfoMatrix_UpdateList(InfoMatrix *screen)
{
    switch (screen->state.phase) {
    case 0:
        Layout_ClearFlags(&screen->tabLayout, g_LayoutHidden);
        Layout_ClearFlags(&screen->mainLayout, g_LayoutHidden);
        InfoMatrix_PlayPanelMotion(screen, 1);
        InfoMatrix_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (InfoMatrixEx_IsMotionStop(screen, 1))
            InfoMatrix_SetPhase(&screen->state, 2);
        break;
    case 2: {
        AssetSelection *selection = (AssetSelection *)&screen->params;
        Addr group = selection->group;
        if (MenuInput_IsCirclePressed(-1)) {
            if (InfoMatrix_IsCharaKnown(screen, group) == 1) {
                Se_Play(SE_CONFIRM);
                InfoMatrix_SelectChara(screen, (void *)group);
                InfoMatrix_SetPhase(&screen->state, 3);
            } else {
                Se_Play(SE_REFUSED);
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            InfoMatrix_SetPhase(&screen->state, 5);
            Se_Play(SE_CANCEL);
        } else {
            InfoMatrixParams next;
            next.chara = screen->params.chara;
            next.scroll = screen->params.scroll;
            next.slot = screen->params.slot;
            next.finished = screen->params.finished;
            next.fD.v = screen->params.fD.v;
            int choice = next.chara;
            int groupCount = 7;
            if (MenuInput_SelectUpDown(&choice, groupCount, 0, 1) && choice != next.chara) {
                next.chara = choice;
                screen->charaPanelState = 1;
            }
            InfoMatrix_UpdateCharaPanel(screen);
            InfoMatrix_SetParam(&screen->state, &next);
        }
        break;
    }
    case 3:
        InfoMatrix_PlayPanelMotion(screen, 3);
        InfoMatrix_SetPhase(&screen->state, 4);
        InfoMatrix_SetTabImages(screen);
        InfoMatrixEx_UpdateIcons(screen);
        break;
    case 4:
        if (InfoMatrixEx_IsMotionStop(screen, 3)) {
            InfoMatrix_SetPhase(&screen->state, 0);
            screen->openStep = 2;
        }
        break;
    case 5:
        InfoMatrix_PlayPanelMotion(screen, 2);
        InfoMatrix_SetPhase(&screen->state, 6);
        break;
    case 6:
        if (InfoMatrixEx_IsMotionStop(screen, 2))
            InfoMatrix_SetState(&screen->state, InfoMatrix_UpdateClose_method, 0);
        break;
    }
}

struct DrawEntrySurface {
    Pos2W pos;
    char p[0x10];

    union {
        int col;
        LayoutColor c;
    };

    int layer, priority, image, f30, flags;
    inline void Show();

    void SetCol(LayoutColor k) { col = k.word; }

    void SetCol2(const LayoutColor &k) { col = k.word; }

    void SetC(LayoutColor k) { c = k; }

    void SetCR(const LayoutColor &k) { c = k; }

    void SetCP(const LayoutColor *k) { c = *k; }

    void SetPos(const Pos2W &p) { pos = p; }

    void SetPos2(Pos2W p) { pos = p; }
};

inline void DrawEntrySurface::Show()
{
    flags &= ~g_SurfaceHidden;
}

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline Pos2W &operator+=(Pos2W &a, const Pos2 &b)
{
    a = a + (const Pos2W &)b;
    return a;
}

void InfoMatrix_DrawEntry(InfoMatrix *infoMatrix, const char *text1, const char *text2, const char *part1,
    const char *part2, const char *part3, const Pos2 &offset1, const Pos2 &offset2, const Pos2 &offset3, int unused,
    Surface *markArg, bool icon, bool selected)
{
    DrawEntrySurface *mark = (DrawEntrySurface *)markArg;
    if (!g_InfoMatrixEntryScaleReady) {
        g_InfoMatrixEntryScaleReady = 1;
        g_InfoMatrixEntryScale.x = 1.0f;
        g_InfoMatrixEntryScale.y = 1.0f;
    }
    if (!g_InfoMatrixEntrySmallScaleReady) {
        g_InfoMatrixEntrySmallScaleReady = 1;
        g_InfoMatrixEntrySmallScale.x = 0.9f;
        g_InfoMatrixEntrySmallScale.y = 0.9f;
    }
    if (!g_InfoMatrixEntryTextSizeReady) {
        g_InfoMatrixEntryTextSizeReady = 1;
        float width = g_DefaultTextSize;
        float height = 4.0f + width;
        g_InfoMatrixEntryTextSize.x = width;
        g_InfoMatrixEntryTextSize.y = height;
    }
    if (!g_InfoMatrixEntryTextSize2Ready) {
        g_InfoMatrixEntryTextSize2Ready = 1;
        float width = g_InfoMatrixEntryTextSize.x * g_InfoMatrixEntrySmallScale.x;
        float height = g_InfoMatrixEntryTextSize.y - 3.0f;
        g_InfoMatrixEntryTextSize2.x = width;
        g_InfoMatrixEntryTextSize2.y = height;
    }
    if (!g_InfoMatrixEntryTextSize3Ready) {
        g_InfoMatrixEntryTextSize3Ready = 1;
        float width = g_DefaultTextSize;
        float height = 12.0f + width;
        g_InfoMatrixEntryTextSize3.x = width;
        g_InfoMatrixEntryTextSize3.y = height;
    }
    if (text1 && text2 && part1 && part2 && part3) {
        Pos2W pos(0.0f, 0.0f);
        LayoutColor color;
        Layout_GetPartPos(&infoMatrix->tabLayout, Layout_FindPart(&infoMatrix->tabLayout, part1), (Vec2 *)&pos);
        pos += offset1;
        pos.x -= 8.0f;
        pos.y -= 1.0f;
        color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, part1);
        if (selected) {
            color.r = 13;
            color.g = 48;
            color.b = 72;
        } else {
            color.r = 240;
            color.g = 240;
            color.b = 240;
        }
        Text_DrawFormattedVec((const Vec2 *)&pos, (const Vec2 *)&g_InfoMatrixEntryScale,
            (const Vec2 *)&g_InfoMatrixEntryTextSize, text1, BY_LANGUAGE(28, 0x25), color.word, 1, 14, 0);
        if (icon) {
            Layout_GetPartPos(&infoMatrix->tabLayout, Layout_FindPart(&infoMatrix->tabLayout, part3), (Vec2 *)&pos);
            pos += offset3;
            color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, part3);
            mark->Show();
            mark->pos = pos;
            if (color.a >= 255)
                color.a = (int)infoMatrix->current.pulse;
            mark->SetCol2(color);
        }
        Layout_GetPartPos(&infoMatrix->tabLayout, Layout_FindPart(&infoMatrix->tabLayout, part2), (Vec2 *)&pos);
        pos += offset2;
        pos.x -= 8.0f;
        color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, part2);
        if (selected) {
            color.r = 13;
            color.g = 48;
            color.b = 72;
        } else {
            color.r = 240;
            color.g = 240;
            color.b = 240;
        }
        if (&infoMatrix->texts)
            Text_DrawFormattedVec((const Vec2 *)&pos, (const Vec2 *)&g_InfoMatrixEntrySmallScale,
                (const Vec2 *)&g_InfoMatrixEntryTextSize2, text2, BY_LANGUAGE(16, 0x43), color.word, 1, 14, 0);
    }
}

inline void Play(Layout *layout, int m)
{
    Layout_PlayMotion(layout, m, 1, 0);
}

void InfoMatrix_PlayPanelMotion(InfoMatrix *matrix, int motion)
{
    switch (motion) {
    case 0: {
        Play(&matrix->mainLayout, 0);
        Layout_SetFlags(&matrix->tabLayout, g_LayoutHidden);
        Layout_SetFlags(&matrix->layout, g_LayoutHidden);
        Layout_SetPartNamed(&matrix->mainLayout, s_main_bg, 0x134000B);
        InfoMatrixParams *infoMatrixParams = &matrix->params;
        int image = -1;
        InfoMatrix_GetCharaTexture(matrix, infoMatrixParams->chara, &image);
        InfoMatrixEx_SetCharacterImage(matrix, image);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
        break;
    }
    case 1: {
        Play(&matrix->mainLayout, 3);
        Play(&matrix->tabLayout, 1);
        Layout_SetPartNamed(&matrix->mainLayout, s_main_bg, 0x134000B);
        int image = -1;
        InfoMatrix_GetCharaTexture(matrix, 0, &image);
        InfoMatrixEx_SetCharacterImage(matrix, image);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
        break;
    }
    case 2: {
        InfoMatrixParams *infoMatrixParams = &matrix->params;
        int id = infoMatrixParams->chara;
        int image = -1;
        InfoMatrix_GetCharaTexture(matrix, id, &image);
        if (!InfoMatrix_IsCharaKnown(matrix, id))
            image = -1;
        InfoMatrixEx_SetCharacterImage(matrix, image);
        if (matrix->openedFromGame == 0) {
            Play(&matrix->mainLayout, 2);
            Play(&matrix->layout, 2);
            Play(&matrix->tabLayout, 8);
        } else {
            Play(&matrix->mainLayout, 1);
            Play(&matrix->layout, 3);
            Play(&matrix->tabLayout, 9);
        }
        break;
    }
    case 3:
        Play(&matrix->tabLayout, 2);
        break;
    case 4:
        Play(&matrix->tabLayout, 4);
        break;
    case 5:
        Play(&matrix->tabLayout, 7);
        break;
    case 6:
        Play(&matrix->tabLayout, 12);
        break;
    case 7:
        Play(&matrix->tabLayout, 11);
        break;
    case 8:
        Play(&matrix->tabLayout, 10);
        break;
    case 9:
        Play(&matrix->tabLayout, 4);
        break;
    case 10:
        Play(&matrix->tabLayout, 4);
        break;
    case 11:
        Play(&matrix->tabLayout, 3);
        break;
    case 12:
        Play(&matrix->tabLayout, 3);
        break;
    case 13:
        Play(&matrix->tabLayout, 7);
        break;
    }
}

struct Groups;

void InfoMatrix_GetTabNames(
    void *groups, int chara, int kind, char **name0, bool *lit0, char **name1, bool *lit1, char **name2, bool *lit2)
{
    unsigned int i;
    bool hasTab0 = false;
    for (i = 0; i < 27; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixRuleIds[i], chara)) {
            hasTab0 = true;
            break;
        }
    bool hasTab1 = false;
    for (i = 0; i < 6; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixTabGroups1[i], chara)) {
            hasTab1 = true;
            break;
        }
    bool hasTab2 = false;
    for (i = 0; i < 6; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixTabGroups2[i], chara)) {
            hasTab2 = true;
            break;
        }
    bool hasTab3 = false;
    for (i = 0; i < 4; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixTabGroups3[i], chara)) {
            hasTab3 = true;
            break;
        }
    switch (kind) {
    case 0: {
        REF(char) names[3] = {g_InfoMatrixTabParts[3], g_InfoMatrixTabParts[4], g_InfoMatrixTabParts[5]};
        *name0 = names[0];
        *lit0 = hasTab1;
        *name1 = names[1];
        *lit1 = hasTab2;
        *name2 = names[2];
        *lit2 = hasTab3;
        break;
    }
    case 1: {
        REF(char) names[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[4], g_InfoMatrixTabParts[5]};
        *lit0 = hasTab0;
        *name0 = names[0];
        *lit1 = hasTab2;
        *name1 = names[1];
        *lit2 = hasTab3;
        *name2 = names[2];
        break;
    }
    case 2: {
        REF(char) names[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[1], g_InfoMatrixTabParts[5]};
        *lit0 = hasTab0;
        *name0 = names[0];
        *lit1 = hasTab1;
        *name1 = names[1];
        *lit2 = hasTab3;
        *name2 = names[2];
        break;
    }
    case 3: {
        REF(char) names[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[1], g_InfoMatrixTabParts[2]};
        *lit0 = hasTab0;
        *name0 = names[0];
        *lit1 = hasTab1;
        *name1 = names[1];
        *lit2 = hasTab2;
        *name2 = names[2];
        break;
    }
    }
}

void InfoMatrix_StaticInit(void)
{
    int i;
    g_InfoMatrixFiles.records.data = 0;
    g_InfoMatrixFiles.records.size = 0;
    for (i = 0; i < 8; i++) {
        g_InfoMatrixFiles.models[i] = 0;
        g_InfoMatrixFiles.images[i] = 0;
    }
    g_InfoMatrixTextSize.x = g_DefaultTextSize;
    g_InfoMatrixTextSize.y = g_DefaultTextSize;
}

extern "C" {
StateOf<InfoMatrixParams> *InfoMatrixState_Ctor(StateOf<InfoMatrixParams> *owner)
{
    owner->state.current = InfoMatrix_NoState_method;
    owner->state.previous = InfoMatrix_NoState_method;
    owner->state.phase = 0;
    owner->params.chara = 0;
    owner->params.scroll = 0;
    owner->params.slot = 0;
    owner->params.finished = 0;
    owner->params.fD = 0;
    return owner;
}
}

void InfoMatrixState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void InfoMatrix_CallState(const void *state, void *matrix)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)matrix), state);
}

void InfoMatrix_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void InfoMatrix_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    InfoMatrix_SetStateRef(state, &copy, force);
}

void InfoMatrix_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void InfoMatrix_SetParam(void *state, const InfoMatrixParams *infoMatrixParams)
{
    if (*infoMatrixParams != ((StateOf<InfoMatrixParams> *)state)->params) {
        InfoMatrixParams *params = &((StateOf<InfoMatrixParams> *)state)->params;
        *params = *infoMatrixParams;
    }
}

bool InfoMatrix_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool InfoMatrix_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return InfoMatrix_StateRefEquals(state, &copy);
}

struct __attribute__((aligned(16))) A2 : Vec2 {};

inline int V(const LayoutColor *self)
{
    return self->word;
}

void InfoMatrix_DrawHeader(
    InfoMatrix *matrix, const char *title, const char *text, const char *titlePart, const char *textPart)
{
    if (&matrix->texts[0]) {
        if (!g_InfoMatrixHeaderScaleReady) {
            g_InfoMatrixHeaderScaleReady = 1;
            g_InfoMatrixHeaderScale.x = 1.0f;
            g_InfoMatrixHeaderScale.y = 1.0f;
        }
        if (!g_InfoMatrixHeaderSmallScaleReady) {
            g_InfoMatrixHeaderSmallScaleReady = 1;
            g_InfoMatrixHeaderSmallScale.x = 0.9f;
            g_InfoMatrixHeaderSmallScale.y = 0.9f;
        }
        if (!g_InfoMatrixHeaderTextSizeReady) {
            g_InfoMatrixHeaderTextSizeReady = 1;
            g_InfoMatrixHeaderTextSize.x = g_DefaultTextSize;
            g_InfoMatrixHeaderTextSize.y = g_DefaultTextSize + 4.0f;
        }
        if (!g_InfoMatrixHeaderDigitSizeReady) {
            g_InfoMatrixHeaderDigitSizeReady = 1;
            float width = g_InfoMatrixHeaderTextSize.x * g_InfoMatrixHeaderSmallScale.x,
                  height = g_InfoMatrixHeaderTextSize.y;
            g_InfoMatrixHeaderDigitSize.x = width;
            g_InfoMatrixHeaderDigitSize.y = height;
        }
        if (!g_InfoMatrixHeaderTallTextSizeReady) {
            g_InfoMatrixHeaderTallTextSizeReady = 1;
            g_InfoMatrixHeaderTallTextSize.x = g_DefaultTextSize;
            g_InfoMatrixHeaderTallTextSize.y = g_DefaultTextSize + 12.0f;
        }
        A2 pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        Layout_GetPartPos(&matrix->layout170, Layout_FindPart(&matrix->layout170, titlePart), &pos);
        pos.x -= g_InfoMatrixHeaderTextSize.x * 0.5f;
        LayoutColor color, unused;
        color = Layout_GetPartColorNamed(&matrix->layout170, titlePart);
        Text_DrawFormattedVec(&pos, &g_InfoMatrixHeaderScale, &g_InfoMatrixHeaderTextSize, title,
            BY_LANGUAGE(0x1C, 0x25), V(&color), 1, 0xE, 0);
        InfoMatrixParams *params = &matrix->params;
        Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, BY_LANGUAGE(429.0f, 430.0f), 1, 0xE);
        Layout_GetPartPos(&matrix->layout170, Layout_FindPart(&matrix->layout170, textPart), &pos);
        pos.x -= g_InfoMatrixHeaderTallTextSize.x * 0.5f;
        pos.y -= params->scroll * g_InfoMatrixHeaderTallTextSize.y;
        color = Layout_GetPartColorNamed(&matrix->layout170, textPart);
        color.r = 0x3F;
        color.g = 0xDE;
        color.b = 0xBD;
        Text_DrawFormattedVec(&pos, &g_InfoMatrixHeaderScale, &g_InfoMatrixHeaderTallTextSize, text,
            BY_LANGUAGE(0x1C, 0x43), color.word, 1, 0xE, 0);
        ScrollBar_SetAlphaFromColor(&matrix->scrollBar, V(&color));
        ScrollBar_Draw(&matrix->scrollBar);
        Gfx_PushScreenScissor((void *)1, (void *)0xE);
    }
}

inline void SetRes(Surface *surface, int r)
{
    Surface_SetResource(surface, r);
}

inline void Init(Surface *surface)
{
    surface->priority = 14;
    surface->enabled = 1;
    surface->flags |= g_SurfaceHidden;
}

inline void SetAlphaI(Surface *surface, int a)
{
    int color = surface->color;
    surface->color =
        ((a & 0xFF) << 24) | (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) | (color & 0xFF);
}

inline void OverrideAllPartColors(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_OverridePartColor(layout, i, color);
}

FORCE_INLINE void InitIndicatorsAndIcons(InfoMatrix *matrix, Pos2 &pos, const LayoutColor &color)
{
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_SetAllPartOffsets(&matrix->indicator1240, (const Vec2 *)&pos);
    MenuIndicator_Init(&matrix->indicator12A0);
    OverrideAllPartColors(&matrix->indicator12A0, color);
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_SetAllPartOffsets(&matrix->indicator12A0, (const Vec2 *)&pos);
    for (int i = 0; i < 8; i++) {
        Init(&matrix->charaIcons[i]);
        if (i == 0)
            SetRes(&matrix->charaIcons[i], 0x13D006F);
        else
            SetRes(&matrix->charaIcons[i], 0x13D0070);
    }
    for (int i = 0; i < 8; i++) {
        Surface *surface = &matrix->numbers[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, -1);
    }
    for (int i = 0; i < sizeof(g_InfoMatrixNumberImages) / sizeof(g_InfoMatrixNumberImages[0]); i++)
        Surface_SetResource(&matrix->numbers[i], g_InfoMatrixNumberImages[i]);
    for (int i = 0; i < 5; i++) {
        Surface *surface = &matrix->icons[i];
        surface->priority = 14;
        surface->enabled = 1;
        Surface_SetResource(surface, 0x134004B);
    }
    for (int i = 0; i < 8; i++) {
        Surface *surface = &matrix->surfaces860[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007E);
    }
    for (int i = 0; i < 13; i++) {
        Surface *surface = &matrix->surfacesAE0[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007E);
    }
    for (int i = 0; i < 3; i++) {
        Surface *surface = &matrix->surfacesEF0[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007E);
    }
    for (int i = 0; i < 3; i++) {
        Surface *surface = &matrix->surfacesFE0[i];
        surface->priority = 14;
        surface->enabled = 1;
        surface->flags |= g_SurfaceHidden;
        Surface_SetResource(surface, 0x13D007D);
    }
    matrix->matrixIcon.priority = 14;
    matrix->matrixIcon.enabled = 1;
    Surface_SetResource(&matrix->matrixIcon, 0x13D0019);
    SetAlphaI(&matrix->matrixIcon, 0);
    matrix->matrixIcon.flags &= ~g_SurfaceHidden;
    for (int i = 0; i < 3; i++) {
        Surface *surface = &matrix->surfaces1120[i];
        surface->priority = 13;
        surface->enabled = 1;
        Surface_SetResource(surface, -1);
        SetAlphaI(surface, 0);
    }
}

void InfoMatrix_UpdateOpen(InfoMatrix *matrix)
{
    Layout_Setup(&matrix->layout, 0x41F, 0x420, 0x13D, 0, true);
    Layout_SetFlags(&matrix->layout, g_LayoutHidden);
    for (int i = 0; i < sizeof(g_InfoMatrixParts) / sizeof(g_InfoMatrixParts[0]); i++)
        Layout_SetPartNamed(&matrix->layout, g_InfoMatrixParts[i].name, g_InfoMatrixParts[i].id);
    Layout_Setup(&matrix->tabLayout, 0x420, 0x421, 0x13D, 0, true);
    Layout_SetFlags(&matrix->tabLayout, g_LayoutHidden);
    for (int i = 0; i < sizeof(g_InfoMatrixTabBarParts) / sizeof(g_InfoMatrixTabBarParts[0]); i++)
        Layout_SetPartNamed(&matrix->tabLayout, g_InfoMatrixTabBarParts[i].name, g_InfoMatrixTabBarParts[i].id);
    for (int i = 0; i < sizeof(g_InfoMatrixOpenParts) / sizeof(g_InfoMatrixOpenParts[0]); i++)
        Layout_ClearPartImageNamed(&matrix->tabLayout, g_InfoMatrixOpenParts[i]);
    Layout_Setup(&matrix->mainLayout, 0x421, 0x422, 0x13D, 0, true);
    Layout_SetFlags(&matrix->mainLayout, g_LayoutHidden);
    for (int i = 0; i < sizeof(g_InfoMatrixMainParts) / sizeof(g_InfoMatrixMainParts[0]); i++)
        Layout_SetPartNamed(&matrix->mainLayout, g_InfoMatrixMainParts[i].name, g_InfoMatrixMainParts[i].id);
    Layout_Setup(&matrix->layout170, 0x422, 0x423, 0x13D, 0, true);
    Layout_SetFlags(&matrix->layout170, g_LayoutHidden);
    Layout_SetLayer(&matrix->layout170, 1);
    for (int i = 0; i < sizeof(g_InfoMatrix170Parts) / sizeof(g_InfoMatrix170Parts[0]); i++)
        Layout_SetPartNamed(&matrix->layout170, g_InfoMatrix170Parts[i].name, g_InfoMatrix170Parts[i].id);
    Pos2 p;
    LayoutColor color;
    MenuIndicator_Init(&matrix->indicator1240);
    color.word = 0;
    OverrideAllPartColors(&matrix->indicator1240, color);
    InitIndicatorsAndIcons(matrix, p, color);
    if (matrix->openedFromGame == 0) {
        matrix->openStep = 1;
        InfoMatrix_SelectChara(matrix, 0);
        InfoMatrix_UpdateLevel(matrix);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
    } else {
        matrix->openStep = 2;
        InfoMatrixParams params = matrix->params;
        if (InfoMatPop_IndexToId(matrix->startChara) != -1) {
            InfoMatrix_SelectChara(matrix, (void *)AS_POINTER(matrix->startChara));
            params.chara = matrix->startChara;
        } else
            InfoMatrix_SelectChara(matrix, 0);
        params.fD.v = true;
        InfoMatrix_SetParam(&matrix->state, &params);
        InfoMatrix_UpdateLevel(matrix);
    }
    for (int i = 0; i < 8; i++) {
        void *d = (void *)InfoMatrix_GetRules(InfoMatPop_IdToIndex(InfoMatPop_IndexToId(i)));
        if (d)
            InfoMatrix_InitGroups(&matrix->groups[i], i, (const MenuGroupData *)d);
    }
    InfoMatrix_SetState(&matrix->state, InfoMatrix_UpdateMain_method, 0);
}

static inline void WaitForDetailClose(InfoMatrix *matrix)
{
    if (matrix->tab == 0) {
        if (InfoMatrixEx_IsMotionStop(matrix, 6)) {
            matrix->openStep = 1;
            matrix->tab = 0;
            InfoMatrix_SetPhase(&matrix->state, 2);
        }
    } else if (matrix->tab == 1 || matrix->tab == 2) {
        if (InfoMatrixEx_IsMotionStop(matrix, 8)) {
            matrix->openStep = 1;
            matrix->tab = 0;
            InfoMatrix_SetPhase(&matrix->state, 2);
        }
    } else if (matrix->tab == 3) {
        if (InfoMatrixEx_IsMotionStop(matrix, 7)) {
            matrix->openStep = 1;
            matrix->tab = 0;
            InfoMatrix_SetPhase(&matrix->state, 2);
        }
    }
}

static inline void WaitForTabMotion(InfoMatrix *matrix)
{
    if (matrix->tab == 0) {
        if (InfoMatrixEx_IsMotionStop(matrix, 5))
            matrix->tabMoving = false;
    } else if (matrix->tab == 1) {
        if (InfoMatrixEx_IsMotionStop(matrix, 10))
            matrix->tabMoving = false;
    } else if (matrix->tab == 2) {
        if (InfoMatrixEx_IsMotionStop(matrix, 10))
            matrix->tabMoving = false;
    } else if (matrix->tab == 3) {
        if (InfoMatrixEx_IsMotionStop(matrix, 11))
            matrix->tabMoving = false;
    }
}

static inline void PlayTabMotion(InfoMatrix *matrix)
{
    if (matrix->tab == 0) {
        InfoMatrix_PlayPanelMotion(matrix, 5);
        matrix->tabMoving = true;
    } else if (matrix->tab == 1) {
        InfoMatrix_PlayPanelMotion(matrix, 10);
        matrix->tabMoving = true;
    } else if (matrix->tab == 2) {
        InfoMatrix_PlayPanelMotion(matrix, 10);
        matrix->tabMoving = true;
    } else if (matrix->tab == 3) {
        InfoMatrix_PlayPanelMotion(matrix, 11);
        matrix->tabMoving = true;
    }
}

static inline void OpenSlotText(InfoMatrix *matrix, InfoMatrixParams &params)
{
    ScreenState *state = &matrix->state;
    params.scroll = 0;
    InfoMatrix_SetParam(state, &params);
    Layout *layout170 = &matrix->layout170;
    Layout_ClearFlags(layout170, g_LayoutHidden);
    Layout_PlayMotion(layout170, 0, 1, 0);
    int id = 0x13D0005;
    if (params.slot == 1)
        id = 0x13D0006;
    else if (params.slot == 2)
        id = 0x13D0007;
    Layout_SetPartNamed(layout170, s_mtx_b01, id);
    InfoMatrix_SetPhase(state, 6);
}

static inline void StartDetail(InfoMatrix *matrix, InfoMatrixParams &params)
{
    ScreenState *state = &matrix->state;
    if (!params.fD) {
        InfoMatrix_SetPhase(state, 2);
    } else {
        Layout_ClearFlags(&matrix->tabLayout, g_LayoutHidden);
        Layout_ClearFlags(&matrix->mainLayout, g_LayoutHidden);
        params.fD = false;
        InfoMatrix_SetParam(state, &params);
        InfoMatrix_PlayPanelMotion(matrix, 0);
        InfoMatrix_SetPhase(state, 1);
    }
}

static inline void StartDetailClose(InfoMatrix *matrix)
{
    ScreenState *state = &matrix->state;
    if (matrix->tab == 0)
        InfoMatrix_PlayPanelMotion(matrix, 6);
    else if (matrix->tab == 1 || matrix->tab == 2)
        InfoMatrix_PlayPanelMotion(matrix, 8);
    else if (matrix->tab == 3)
        InfoMatrix_PlayPanelMotion(matrix, 7);
    InfoMatrixGroups_MarkSeen(&matrix->current);
    InfoMatrix_SetPhase(state, 4);
}

static inline void SetupDetailScrollBar(InfoMatrix *matrix, InfoMatrixParams *shown, int chara)
{
    const InfoMatrixParams *params = shown;
    if (!g_InfoMatrixDetailTextSizeReady) {
        g_InfoMatrixDetailTextSizeReady = 1;
        g_InfoMatrixDetailTextSize.x = g_DefaultTextSize;
        g_InfoMatrixDetailTextSize.y = g_DefaultTextSize + 12.0f;
    }
    int height = TextField_CalcHeight((Addr)InfoMatrix_GetText(matrix, chara, matrix->tab, params->slot), 28);
    ScrollBar_SetupEx(
        &matrix->scrollBar, 177.0f, height * g_InfoMatrixDetailTextSize.y, 0xFFBEB450, height - 7, 0xFF323232, 1, 8);
}

static inline void ResetDetailScrollBar(InfoMatrix *matrix, const InfoMatrixParams &params)
{
    if (!g_InfoMatrixDetailTextSize2Ready) {
        g_InfoMatrixDetailTextSize2Ready = 1;
        g_InfoMatrixDetailTextSize2.x = g_DefaultTextSize;
        g_InfoMatrixDetailTextSize2.y = g_DefaultTextSize + 12.0f;
    }
    int height = TextField_CalcHeight((Addr)InfoMatrix_GetText(matrix, params.chara, matrix->tab, params.slot), 28);
    ScrollBar_SetupEx(
        &matrix->scrollBar, 177.0f, height * g_InfoMatrixDetailTextSize2.y, 0xFFBEB450, height - 7, 0xFF323232, 1, 8);
}

#define HAS_RULE(rule) InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, rule, chara)
#define EITHER_RULE(slot, a, b)                                                                                        \
    case slot:                                                                                                         \
        if (HAS_RULE(a) || HAS_RULE(b))                                                                                \
            canOpen = true;                                                                                            \
        break;
#define EACH_RULE(slot, a, b)                                                                                          \
    case slot:                                                                                                         \
        if (HAS_RULE(a))                                                                                               \
            canOpen = true;                                                                                            \
        if (HAS_RULE(b))                                                                                               \
            canOpen = true;                                                                                            \
        break;

void InfoMatrix_UpdateDetail(InfoMatrix *matrix)
{
    switch (matrix->state.phase) {
    case 0: {
        InfoMatrixParams params = matrix->params;
        StartDetail(matrix, params);
        break;
    }
    case 1:
        if (InfoMatrixEx_IsMotionStop(matrix, 0)) {
            matrix->charaPanelState = 4;
            InfoMatrix_SetPhase(&matrix->state, 2);
        }
        break;
    case 2: {
        if (matrix->tabMoving == true) {
            WaitForTabMotion(matrix);
        } else if (MenuInput_IsCirclePressed(-1)) {
            int se = 7;
            void *texts = matrix->texts;
            if (texts) {
                if (matrix->viewMode == 0) {
                    if (matrix->tab != 0) {
                        bool canOpen = false;
                        InfoMatrixParams *shown = &matrix->params;
                        int chara = shown->chara;
                        switch (matrix->tab) {
                        case 1:
                            switch (shown->slot) {
                                EITHER_RULE(0, 6, 7)
                                EITHER_RULE(1, 8, 9)
                                EITHER_RULE(2, 10, 11)
                            }
                            break;
                        case 2:
                            switch (shown->slot) {
                                EACH_RULE(0, 0x15, 0x16)
                                EACH_RULE(1, 0x17, 0x18)
                                EACH_RULE(2, 0x19, 0x1A)
                            }
                            break;
                        case 3:
                            switch (shown->slot) {
                                EITHER_RULE(0, 12, 13)
                                EITHER_RULE(1, 14, 15)
                            }
                            break;
                        }
                        if (canOpen) {
                            matrix->viewMode = 1;
                            InfoMatrix_SetPhase(&matrix->state, 5);
                            se = 0x2C;
                            SetupDetailScrollBar(matrix, shown, chara);
                            Pos2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&matrix->scrollBar, &pos);
                            ScrollBar_SetAdditive(&matrix->scrollBar);
                        }
                        Se_Play(se);
                    }
                }
            }
        } else {
            if (MenuInput_IsCrossPressed(true)) {
                InfoMatrix_SetPhase(&matrix->state, 3);
            } else {
                InfoMatrix_UpdateCharaPanel(matrix);
                if (matrix->viewMode == 0) {
                    int moved = 0;
                    if (!matrix->tabMoving)
                        moved = MenuInput_SelectLeftRightShoulder(&matrix->tab, 3, 0, true, false);
                    if (moved) {
                        Se_Play(SE_SWITCH_TAB);
                        InfoMatrixParams params = matrix->params;
                        params.scroll = 0;
                        params.slot = 0;
                        InfoMatrix_SetTabImages(matrix);
                        PlayTabMotion(matrix);
                        InfoMatrix_SetParam(&matrix->state, &params);
                    }
                    if (matrix->tab != 0) {
                        const char *cursorPart = g_InfoMatrixDetailSharCsr02Part;
                        int lastSlot = 2;
                        if (matrix->tab == 3) {
                            cursorPart = g_InfoMatrixDetailSharCsr01Part;
                            lastSlot = 1;
                        }
                        InfoMatrixParams params = matrix->params;
#ifdef CCC_PORT
                        const MenuGrid grid = {8.0f, 92.0f, 290.0f, 55.0f, 1, lastSlot + 1, 0, 0};
                        MenuPointer_ReportGrid(&grid, 0, params.slot);
#endif
                        if (MenuInput_SelectUpDown(&params.slot, lastSlot, 0, true)) {
                            ResetDetailScrollBar(matrix, params);
                            Pos2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&matrix->scrollBar, &pos);
                            ScrollBar_SetAdditive(&matrix->scrollBar);
                        }
                        LayoutColor partColor = Layout_GetPartColorNamed(&matrix->tabLayout, cursorPart);
                        OverrideAllPartColors(&matrix->indicator12A0, partColor);
                        Pos2 cursorPos(0.0f, 0.0f);
                        Layout_GetPartPos(
                            &matrix->tabLayout, Layout_FindPart(&matrix->tabLayout, cursorPart), (Vec2 *)&cursorPos);
                        Layout_SetAllPartOffsets(&matrix->indicator12A0, (const Vec2 *)&cursorPos);
                        InfoMatrix_SetParam(&matrix->state, &params);
                    }
                }
            }
        }
        for (int i = 0; i < 5; i++)
            Surface_SetResource(&matrix->icons[i], -1);
        if (matrix->tab == 0)
            InfoMatrixEx_UpdateIcons(matrix);
        break;
    }
    case 3: {
        StartDetailClose(matrix);
        break;
    }
    case 4:
        WaitForDetailClose(matrix);
        break;
    case 5: {
        InfoMatrixParams params = matrix->params;
        OpenSlotText(matrix, params);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&matrix->layout170))
            InfoMatrix_SetPhase(&matrix->state, 7);
        break;
    case 7:
        if (MenuInput_IsCrossPressed(true)) {
            InfoMatrix_SetPhase(&matrix->state, 8);
        } else {
            int maxScroll = TextField_CalcHeight(InfoMatrix_GetCurrentText(matrix), 28) - 7;
            if (maxScroll < 0)
                maxScroll = 0;
            InfoMatrixParams params = matrix->params;
            int direction = MenuInput_SelectUpDown(&params.scroll, maxScroll, 0, false);
            if (direction) {
                InfoMatrix_SetParam(&matrix->state, &params);
                if (direction == 1)
                    ScrollBar_ScrollUp(&matrix->scrollBar, 1);
                else if (direction == 2)
                    ScrollBar_ScrollDown(&matrix->scrollBar, 1);
            }
        }
        break;
    case 8:
        Layout_PlayMotion(&matrix->layout170, 1, 1, 0);
        InfoMatrix_SetPhase(&matrix->state, 9);
        break;
    case 9: {
        if (Layout_IsMotionStop(&matrix->layout170)) {
            Layout_SetFlags(&matrix->layout170, g_LayoutHidden);
            matrix->viewMode = 0;
            InfoMatrix_SetPhase(&matrix->state, 2);
        }
        break;
    }
    }
}

#undef HAS_RULE
#undef EITHER_RULE
#undef EACH_RULE

#undef HAS_RULE
#undef EITHER_RULE
#undef EACH_RULE

inline int Id(const InfoMatrixParams *self)
{
    const InfoMatrixParams *infoMatrixParams = self;
    return infoMatrixParams->chara;
}

char *InfoMatrix_GetText(InfoMatrix *matrix, int chara, int tab, int slot)
{
    switch (tab) {
    case 1: {
        REF(InfoMatrixText) *texts = matrix->texts;
        if (!texts)
            return 0;
        if (slot == 0) {
            int id = Id(&matrix->params);
            int first = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 6, id);
            int second = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 7, id);
            if (first)
                return texts[chara]->pages[4];
            else if (second)
                return texts[chara]->pages[5];
        }
        if (slot == 1)
            return texts[chara]->pages[0];
        if (slot == 2)
            return texts[chara]->pages[2];
        return 0;
    }
    case 2: {
        REF(InfoMatrixText) *texts = matrix->texts;
        if (!texts)
            return 0;
        int id = Id(&matrix->params);
        if (slot == 0) {
            int first = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, id);
            int second = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 22, id);
            if (first)
                return texts[chara]->pages[6];
            else if (second)
                return texts[chara]->pages[7];
        }
        if (slot == 1) {
            int first = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, id);
            int second = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 24, id);
            if (first)
                return texts[chara]->pages[8];
            else if (second)
                return texts[chara]->pages[9];
        }
        if (slot == 2) {
            int first = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, id);
            int second = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 26, id);
            if (first)
                return texts[chara]->pages[10];
            else if (second)
                return texts[chara]->pages[11];
        }
        return 0;
    }
    case 3: {
        REF(InfoMatrixText) *texts = matrix->texts;
        if (!texts)
            return 0;
        int id = Id(&matrix->params);
        if (slot == 0) {
            int first = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 12, id);
            int second = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 13, id);
            if (first)
                return texts[chara]->pages[12];
            else if (second)
                return texts[chara]->pages[13];
        }
        if (slot == 1) {
            int first = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 14, id);
            int second = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 15, id);
            if (first)
                return texts[chara]->pages[14];
            else if (second)
                return texts[chara]->pages[15];
        }
        return 0;
    }
    }
    return 0;
}

inline void Show(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline void Hide(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

inline void SetCol(Surface *surface, int color)
{
    surface->color = color;
}

inline void SetAlpha(Surface *surface, const LayoutColor &color)
{
    surface->color = ((((int)color.word >> 24) & 0xFF) << 24) | (((surface->color >> 16) & 0xFF) << 16) |
                     (((surface->color >> 8) & 0xFF) << 8) | (surface->color & 0xFF);
}

inline void SetPartColors(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_OverridePartColor(layout, i, color);
}

inline Pos2W &operator+=(Pos2W &a, const Pos2W &b)
{
    a = a + b;
    return a;
}

inline int Rgba(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

inline int CurId(InfoMatrix *infoMatrix)
{
    const InfoMatrixParams &r = infoMatrix->params;
    return r.chara;
}

static inline void ShowCharaIcons(
    InfoMatrix *infoMatrix, InfoMatrixParams *params, const LayoutColor &color, Pos2W &pos)
{
    for (int i = 0; i < 8; i++) {
        if (InfoMatrix_IsCharaKnown(infoMatrix, i) == 1)
            Surface_SetResource(&infoMatrix->charaIcons[i], g_InfoMatrixCharaImages[i]);
        else
            Surface_SetResource(&infoMatrix->charaIcons[i], 0x13D0071);
        Show(&infoMatrix->charaIcons[i]);
        int rgba = color.word;
        if (i == params->chara)
            rgba = Rgba(0x0D, 0x30, 0x48, color.a);
        SetCol(&infoMatrix->charaIcons[i], rgba);
        (infoMatrix->charaIcons[i].pos) = pos;
        pos.y += 21.0f;
    }
}

static inline void ShowCharaNumbers(
    InfoMatrix *infoMatrix, InfoMatrixParams *params, const LayoutColor &color, Pos2W &pos)
{
    for (int i = 0; i < 8; i++) {
        Show(&infoMatrix->numbers[i]);
        int rgba = color.word;
        if (i == params->chara)
            rgba = Rgba(0x0D, 0x30, 0x48, color.a);
        SetCol(&infoMatrix->numbers[i], rgba);
        (infoMatrix->numbers[i].pos) = pos;
        pos.y += 21.0f;
    }
}

static inline void DrawThirdRuleLine(InfoMatrix *infoMatrix, int id, Pos2W &pos, LayoutColor &color)
{
    color.r = color.g = color.b = 0xF0;
    if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 8, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[2], (const Vec2 *)&pos, 0x40, 3, color.word, true);
    else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 9, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[3], (const Vec2 *)&pos, 0x40, 3, color.word, true);
}

static inline void DrawFourthRuleLine(InfoMatrix *infoMatrix, int id, Pos2W &pos, LayoutColor &color)
{
    color.r = color.g = color.b = 0xF0;
    if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 10, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[4], (const Vec2 *)&pos, 0x40, 3, color.word, true);
    else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 11, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[5], (const Vec2 *)&pos, 0x40, 3, color.word, true);
}

#define SHOW_PULSING(mark, where, base)                                                                                \
    Show(&infoMatrix->mark);                                                                                           \
    (infoMatrix->mark.pos) = where;                                                                                    \
    LayoutColor shownColor = base;                                                                                     \
    if (shownColor.a >= 0xFF)                                                                                          \
        shownColor.a = (int)infoMatrix->current.pulse;                                                                 \
    SetAlpha(&infoMatrix->mark, shownColor);

#define SHOW_PULSING(mark, where, base)                                                                                \
    Show(&infoMatrix->mark);                                                                                           \
    (infoMatrix->mark.pos) = where;                                                                                    \
    LayoutColor shownColor = base;                                                                                     \
    if (shownColor.a >= 0xFF)                                                                                          \
        shownColor.a = (int)infoMatrix->current.pulse;                                                                 \
    SetAlpha(&infoMatrix->mark, shownColor);

void InfoMatrix_Update(InfoMatrix *infoMatrix)
{
    InfoMatrix_CallState(&infoMatrix->state, infoMatrix);
    {
        Pos2W p(0.0f, CurId(infoMatrix) * 21.0f);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, s_shar_32x32_00_3, (const Vec2 *)&p);
    }
    if (infoMatrix->openStep == 2 && infoMatrix->tab != 0) {
        InfoMatrixParams params = infoMatrix->params;
        float slotHeight = 55.0f;
        if (infoMatrix->tab == 3)
            slotHeight = 71.0f;
        Pos2W p(0.0f, slotHeight * params.slot);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixSharCsr01Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixShar32x3201Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixSharCsr02Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, g_InfoMatrixShar32x3202Part, (const Vec2 *)&p);
    }
    Layout_Update(&infoMatrix->mainLayout);
    Layout_Update(&infoMatrix->layout);
    Layout_Update(&infoMatrix->tabLayout);
    Layout_Update(&infoMatrix->layout170);
    InfoMatrix_UpdatePulse(&infoMatrix->current);
    {
        LayoutColor color;
        color.word = 0;
        SetPartColors(&infoMatrix->indicator1240, color);
        SetPartColors(&infoMatrix->indicator12A0, color);
    }
    if (infoMatrix->openStep == 1) {
        float y = CurId(infoMatrix) * 21.0f;
        Addr part = Layout_FindPart(&infoMatrix->tabLayout, s_shar_csr_00_2);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        p.y += y;
        Layout_SetAllPartOffsets(&infoMatrix->indicator1240, (const Vec2 *)&p);
        LayoutColor color = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        SetPartColors(&infoMatrix->indicator1240, color);
    }
    InfoMatrixParams *shown = &infoMatrix->params;
    if (InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->surfaces860[i]);
        if (infoMatrix->openStep == 1) {
            Addr part = Layout_FindPart(&infoMatrix->tabLayout, s_font_00);
            LayoutColor color = Layout_GetPartColor(&infoMatrix->tabLayout, part);
            color.word = color.a << 24 | 0xF0F0F0;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
            p.x -= 8.0f;
            Pos2W markPos(0.0f, 0.0f);
            Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup00Part, markPos);
            LayoutColor markColor = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup00Part);
            for (int i = 0; i < 8; i++) {
                int chara = i;
                if (InfoMatrix_HasAnyGroup((UAddr)&infoMatrix->groups[i], chara)) {
                    LayoutColor shownColor = markColor;
                    if (shownColor.a >= 0xFF)
                        shownColor.a = (int)infoMatrix->current.pulse;
                    Show(&infoMatrix->surfaces860[i]);
                    (infoMatrix->surfaces860[i].pos) = markPos;
                    SetAlpha(&infoMatrix->surfaces860[i], shownColor);
                }
                int textColor = color.word;
                if (i == shown->chara)
                    textColor = Rgba(0x0D, 0x30, 0x48, color.a);
                const char *params = (const char *)InfoMatrix_GetCharaName(infoMatrix, chara);
                if (!params)
                    params = (const char *)Chunk_Find(&infoMatrix->text, 0);
                Layout_DrawText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize, params,
                    textColor, 0, 3);
                p.y += 21.0f;
                markPos.y += 21.0f;
            }
        }
        if (infoMatrix->tab == 0) {
            InfoMatrixParams params = infoMatrix->params;
            int id = params.chara;
            Pos2W textOffset(-8.0f, 0.0f);
            LayoutColor color1 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[0], (const Vec2 *)&textOffset, 0, 3,
                    color1.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 1, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[1], (const Vec2 *)&textOffset, 0, 3,
                    color1.a << 24 | 0xF0F0F0, true);
            LayoutColor color2 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 2, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[2], (const Vec2 *)&textOffset, 0, 3,
                    color2.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 3, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[3], (const Vec2 *)&textOffset, 0, 3,
                    color2.a << 24 | 0xF0F0F0, true);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 6, id)) {
                const char *params = infoMatrix->lines[0];
                bool ruby = Text_HasRuby((char *)params);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2W p(0.0f, 0.0f);
                Layout_ReadPartPos(&infoMatrix->tabLayout, nm, p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                LayoutColor color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, nm);
                color.r = color.g = color.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize,
                    params, 0x100, color.word, 0, 3);
            } else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 7, id)) {
                const char *params = infoMatrix->lines[1];
                bool ruby = Text_HasRuby((char *)params);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2W p(0.0f, 0.0f);
                Layout_ReadPartPos(&infoMatrix->tabLayout, nm, p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                LayoutColor color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, nm);
                color.r = color.g = color.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize,
                    params, 0x100, color.word, 0, 3);
            }
            {
                LayoutColor color3 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part);
                DrawThirdRuleLine(infoMatrix, id, textOffset, color3);
            }
            {
                LayoutColor color4 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part);
                DrawFourthRuleLine(infoMatrix, id, textOffset, color4);
            }
        }
    }
    {
        Addr part = Layout_FindPart(&infoMatrix->tabLayout, s_mtx_slt_02);
        LayoutColor color = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->charaIcons[i]);
        ShowCharaIcons(infoMatrix, shown, color, p);
    }
    {
        Addr part = Layout_FindPart(&infoMatrix->tabLayout, s_mtx_no_01);
        LayoutColor color = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->numbers[i]);
        ShowCharaNumbers(infoMatrix, shown, color, p);
    }
    {
        LayoutColor color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxRank00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxRank00Part, p);
        for (int i = 0; i < 5; i++) {
            (infoMatrix->icons[i].pos) = p;
            SetAlpha(&infoMatrix->icons[i], color);
            p.x += BY_LANGUAGE(59.0f, English_GetRankStep(i));
        }
    }
    {
        LayoutColor color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxCls00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxCls00Part, p);
        (infoMatrix->matrixIcon.pos) = p;
        SetAlpha(&infoMatrix->matrixIcon, color);
    }
    for (int i = 0; i < 13; i++)
        Hide(&infoMatrix->surfacesAE0[i]);
    if (infoMatrix->openStep == 2 && infoMatrix->tab == 0) {
        LayoutColor color;
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 4, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 5, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x15, (Vec2 *)&p);
            p.x -= 2.0f;
            LayoutColor shownColor = Layout_GetPartColor(&infoMatrix->tabLayout, 0x15);
            if (shownColor.a >= 0xFF)
                shownColor.a = (int)infoMatrix->current.pulse;
            Show(&infoMatrix->surfacesAE0[0]);
            (infoMatrix->surfacesAE0[0].pos) = p;
            SetAlpha(&infoMatrix->surfacesAE0[0], shownColor);
        }
        color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 0, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 1, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part, p);
            p.y += 22.0f;
            SHOW_PULSING(surfacesAE0[1], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 2, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 3, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part, p);
            SHOW_PULSING(surfacesAE0[2], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 6, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 7, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part, p);
            p.y += 49.0f;
            SHOW_PULSING(surfacesAE0[3], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 8, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 9, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 10, shown->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 11, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part, p);
            p.y += 80.0f;
            SHOW_PULSING(surfacesAE0[4], p, color)
        }
        Pos2W offset(-2.0f, 1.0f);
        Pos2W widths[3];
        color = Layout_GetPartColor(&infoMatrix->tabLayout, 0x1A);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 16, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p += offset;
            SHOW_PULSING(surfacesAE0[5], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 17, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += BY_LANGUAGE(57.0f, 90.0f);
            p += offset;
            SHOW_PULSING(surfacesAE0[6], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 18, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += BY_LANGUAGE(114.0f, 170.0f);
            p += offset;
            SHOW_PULSING(surfacesAE0[7], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 19, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += BY_LANGUAGE(171.0f, 234.0f);
            p += offset;
            SHOW_PULSING(surfacesAE0[8], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 20, shown->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += BY_LANGUAGE(228.0f, 298.0f);
            p += offset;
            SHOW_PULSING(surfacesAE0[9], p, color)
        }
        for (int i = 0; i < 3; i++) {
            widths[i].x = widths[i].y = 0.0f;
            int entry = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, shown->chara) == 1)
                entry = InfoMatrix_GetEntryState(infoMatrix, i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, shown->chara) == 1)
                entry = InfoMatrix_GetEntryState(infoMatrix, i);
            int image = -1;
            int width = 0;
            if (InfoMatrix_GetNameImage((Addr)infoMatrix, entry, &image, &width))
                widths[i].x = (float)BY_LANGUAGE(width, English_GetNameWidth(shown->chara, i, entry, width));
        }
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&infoMatrix->tabLayout, g_InfoMatrixMtxSkill00Part, pos);
        color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxSkill00Part);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 21, shown->chara)) {
            Pos2W p(pos.x, pos.y);
            SHOW_PULSING(surfacesAE0[10], p, color)
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 22, shown->chara)) {
            Pos2W p(pos.x, pos.y);
            SHOW_PULSING(surfacesAE0[10], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 23, shown->chara)) {
            Pos2W p(pos.x, pos.y);
            p += widths[0];
            SHOW_PULSING(surfacesAE0[11], p, color)
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 24, shown->chara)) {
            Pos2W p(pos.x, pos.y);
            p += widths[0];
            SHOW_PULSING(surfacesAE0[11], p, color)
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 25, shown->chara)) {
            Pos2W p(pos.x, pos.y);
            p += widths[0];
            p += widths[1];
#ifdef CCC_PORT
            if (English_HasNameLines(shown->chara))
                p.y += ENGLISH_LINE_STEP;
#endif
            SHOW_PULSING(surfacesAE0[12], p, color)
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 26, shown->chara)) {
            Pos2W p(pos.x, pos.y);
            p += widths[0];
            p += widths[1];
#ifdef CCC_PORT
            if (English_HasNameLines(shown->chara))
                p.y += ENGLISH_LINE_STEP;
#endif
            SHOW_PULSING(surfacesAE0[12], p, color)
        }
    }
    if (InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        InfoMatrixParams *tabParams = &infoMatrix->params;
        const char *name0 = 0;
        bool lit0 = false;
        const char *name1 = 0;
        bool lit1 = false;
        const char *name2 = 0;
        bool lit2 = false;
        InfoMatrix_GetTabNames(&infoMatrix->current, tabParams->chara, infoMatrix->tab, (char **)&name0, &lit0,
            (char **)&name1, &lit1, (char **)&name2, &lit2);
        Pos2W p(0.0f, 0.0f);
        LayoutColor color;
        if (lit0) {
            Layout_ReadPartPos(&infoMatrix->tabLayout, name0, p);
            color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, name0);
            SHOW_PULSING(surfacesFE0[0], p, color)
        } else
            Hide(&infoMatrix->surfacesFE0[0]);
        if (lit1) {
            Layout_ReadPartPos(&infoMatrix->tabLayout, name1, p);
            color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, name1);
            SHOW_PULSING(surfacesFE0[1], p, color)
        } else
            Hide(&infoMatrix->surfacesFE0[1]);
        if (lit2) {
            Layout_ReadPartPos(&infoMatrix->tabLayout, name2, p);
            color = Layout_GetPartColorNamed(&infoMatrix->tabLayout, name2);
            SHOW_PULSING(surfacesFE0[2], p, color)
        } else
            Hide(&infoMatrix->surfacesFE0[2]);
    }
    if (InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState(&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        InfoMatrixParams *shownParams = &infoMatrix->params;
        Addr part = Layout_FindPart(&infoMatrix->tabLayout, g_InfoMatrixMtxSkill00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        LayoutColor color = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        for (int i = 0; i < 3; i++) {
            int entry = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, shownParams->chara) == 1)
                entry = InfoMatrix_GetEntryState(infoMatrix, i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, shownParams->chara) == 1)
                entry = InfoMatrix_GetEntryState(infoMatrix, i);
            int image = -1;
            int width = 0;
            if (InfoMatrix_GetNameImage((Addr)infoMatrix, entry, &image, &width)) {
#ifdef CCC_PORT
                // The last word of the English names stands in a second line.
                if (i == 2 && English_HasNameLines(shown->chara))
                    p.y = ENGLISH_NAME_LINE;
#endif
                (infoMatrix->surfaces1120[i].pos) = p;
                Surface_SetResource(&infoMatrix->surfaces1120[i], image);
                SetAlpha(&infoMatrix->surfaces1120[i], color);
                Show(&infoMatrix->surfaces1120[i]);
                p.x += (float)BY_LANGUAGE(width, English_GetNameWidth(shown->chara, i, entry, width));
            } else
                Hide(&infoMatrix->surfaces1120[i]);
        }
    }
    MenuIndicator_Update(&infoMatrix->indicator1240);
    MenuIndicator_Update(&infoMatrix->indicator12A0);
    if (shown->finished == 1)
        InfoMatrix_Close();
}

#undef SHOW_PULSING

#undef SHOW_PULSING
