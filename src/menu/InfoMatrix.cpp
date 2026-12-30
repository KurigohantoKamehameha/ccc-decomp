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

extern "C" {
extern StateOf<InfoMatrixParams> *InfoMatrixState_Ctor(StateOf<InfoMatrixParams> *s);
extern const char *g_InfoMatrixPanelParts[2];
extern const char *g_InfoMatrixPanelLevelParts[4];
extern int g_InfoMatrixMtxTab00Part;
extern int g_InfoMatrixMtxCgr00Part;
extern const char *g_InfoMatrixDataPaths[8];
extern const char *g_InfoMatrixTextPaths[8];
extern const char *g_InfoMatrixTexPaths[8];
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
extern char *g_InfoMatrixTabParts[6];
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
extern const char *g_InfoMatrixOpenParts[6];
extern const int g_InfoMatrixNumberImages[8];
extern int g_InfoMatrixDetailTextSizeReady;
extern int g_InfoMatrixDetailTextSize2Ready;
extern Pos2 g_InfoMatrixDetailTextSize;
extern Pos2 g_InfoMatrixDetailTextSize2;
extern const char *g_InfoMatrixDetailSharCsr01Part;
extern const char *g_InfoMatrixDetailSharCsr02Part;
extern const int g_InfoMatrixCharaImages[8];
extern const char *g_InfoMatrixSharCsr01Part;
extern const char *g_InfoMatrixShar32x3201Part;
extern const char *g_InfoMatrixSharCsr02Part;
extern const char *g_InfoMatrixShar32x3202Part;
extern const char *g_InfoMatrixMtxWiseup00Part;
extern const char *g_InfoMatrixFont01Part2;
extern const char *g_InfoMatrixFont02Part;
extern const char *g_InfoMatrixFont06Part;
extern const char *g_InfoMatrixFont03Part;
extern const char *g_InfoMatrixFont04Part;
extern const char *g_InfoMatrixFont05Part;
extern const char *g_InfoMatrixMtxRank00Part;
extern const char *g_InfoMatrixMtxCls00Part;
extern const char *g_InfoMatrixMtxWiseup01Part;
extern const char *g_InfoMatrixMtxSkill00Part;
extern ScreenStateFunc InfoMatrix_NoState_method;
extern const ScreenStateFunc InfoMatrix_LoadPack_method, InfoMatrix_LoadAssets_method, InfoMatrix_Unload_method,
    InfoMatrix_ReleasePack_method, InfoMatrix_Finish_method, InfoMatrix_UpdateOpen_method,
    InfoMatrix_UpdateClose_method, InfoMatrix_UpdateMain_method;
extern char s_pack_infomatrixex[1], s_pack_infomatrixex_pak[];
extern const char s_interface_infomatrixex_0001_dat[1], s_interface_infomatrixex_0002_dat[1],
    s_interface_infomatrixex_0003_dat[1], s_interface_infomatrixex_0004_dat[1], s_interface_infomatrixex_0001_mob[1],
    s_interface_infomatrixex_0002_mob[1], s_interface_infomatrixex_0003_mob[1], s_interface_infomatrixex_0004_mob[1],
    s_interface_infomatrixex_0000_txb[1], s_interface_infomatrixex_msg_bin[1], s_main_bg[1], s_mtx_b01[1],
    s_shar_32x32_00_3[1], s_shar_csr_00_2[1], s_font_00[1], s_mtx_slt_02[1], s_mtx_no_01[1];
}

int InfoMatrix_CheckRule(MenuGroupData *data, int id, int selection)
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

bool InfoMatrix_Open(int a, int b)
{
    if (!g_InfoMatrix) {
        struct InfoMatrixParams *infoMatrixParams = 0;
        struct InfoMatrixParams *created = (struct InfoMatrixParams *)Mem_New(0x6260);
        if (created) {
            InfoMatrix_Init((InfoMatrix *)created, a, b);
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

int InfoMatrix_Get(void)
{
    return (int)g_InfoMatrix;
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

int InfoMatrix_GetRulesById(int arg0)
{
    int r0 = InfoMatPop_IdToIndex(arg0);
    int r1 = InfoMatrix_GetRules(r0);
    return r1;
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

    Rules *volatile saved = rules;
    int key = InfoMatPop_GetIndex(id);
    int priority = InfoMatrix_CheckRule((MenuGroupData *)saved, 4, key);
    Rules *next = saved;
    if (priority) {
        return 2;
    }
    if (InfoMatrix_CheckRule((MenuGroupData *)next, 5, key)) {
        return 1;
    }
    return 0;
}

struct S1 {
    char pad0[0x8];
    int rules[1];
};

int InfoMatrix_GetRules(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 8) == 0) {
        return 0;
    }
    return ((S1 *)&g_InfoMatrixFiles)->rules[p0];
}

bool InfoMatrix_GetNameImage(int a, int i, int *part, int *w)
{
    if (i < 0)
        return 0;
    switch (i) {
    case 0:
    case 1:
        *part = 0x13D008E;
        *w = 0x6D;
        return 1;
    case 2:
    case 3:
        *part = 0x13D0065;
        *w = 0x60;
        return 1;
    case 4:
    case 5:
        *part = 0x13D0058;
        *w = 0x53;
        return 1;
    case 6:
    case 7:
        *part = 0x13D0053;
        *w = 0x46;
        return 1;
    case 8:
    case 9:
        *part = 0x13D0059;
        *w = 0x53;
        return 1;
    case 10:
    case 11:
        *part = 0x13D0096;
        *w = 0xB0;
        return 1;
    case 12:
    case 13:
        *part = 0x13D005A;
        *w = 0x53;
        return 1;
    case 14:
    case 15:
        *part = 0x13D008F;
        *w = 0x6D;
        return 1;
    case 16:
    case 17:
        *part = 0x13D0066;
        *w = 0x60;
        return 1;
    case 18:
    case 19:
        *part = 0x13D006C;
        *w = 0x7A;
        return 1;
    case 20:
    case 21:
        *part = 0x13D0067;
        *w = 0x60;
        return 1;
    case 22:
    case 23:
        *part = 0x13D005B;
        *w = 0x53;
        return 1;
    case 24:
    case 25:
        *part = 0x13D0090;
        *w = 0x6D;
        return 1;
    case 26:
    case 27:
        *part = 0x13D0093;
        *w = 0x7A;
        return 1;
    case 28:
    case 29:
        *part = 0x13D004C;
        *w = 0x39;
        return 1;
    case 30:
    case 31:
        *part = 0x13D0091;
        *w = 0x6D;
        return 1;
    case 32:
    case 33:
        *part = 0x13D0068;
        *w = 0x60;
        return 1;
    case 35:
        *part = 0x13D005C;
        *w = 0x53;
        return 1;
    case 34:
        *part = 0x13D005D;
        *w = 0x53;
        return 1;
    case 36:
    case 37:
        *part = 0x13D005E;
        *w = 0x53;
        return 1;
    case 38:
    case 39:
        *part = 0x13D0069;
        *w = 0x60;
        return 1;
    case 40:
    case 41:
        *part = 0x13D0092;
        *w = 0x6D;
        return 1;
    case 42:
    case 43:
        *part = 0x13D0094;
        *w = 0x7A;
        return 1;
    case 44:
    case 45:
        *part = 0x13D0054;
        *w = 0x46;
        return 1;
    case 46:
    case 47:
        *part = 0x13D008D;
        *w = 0x60;
        return 1;
    case 48:
        *part = 0x13D0052;
        *w = 0x46;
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

void InfoMatrix_Dispose(InfoMatrix *matrix, unsigned int param_2)
{
    if (matrix != 0) {
        matrix->vtable = &InfoMatrix_vtable;
        ScrollBar_Dtor(&matrix->scrollBar, 2);
        __vec_delete((char *)matrix->groups, 8, 0x810, InfoMatrixGroups_Dtor, 0, 0);
        InfoMatrixGroups_Dtor((int)((char *)&matrix->current), 2);
        InfoMatrixRules_Dtor((char *)matrix->rules, 2);
        FileBuf_Dtor((int)((char *)&matrix->text), 2);
        Layout_Dtor((Layout *)(int)&matrix->indicator12A0, 2);
        Layout_Dtor((Layout *)(int)&matrix->indicator1240, 2);
        InfoMatrixState_Dtor((char *)&matrix->state, 2);
        __vec_delete((char *)matrix->surfaces1120, 3, 0x50, Surface_Dtor, 0, 0);
        Surface_Dtor(&matrix->matrixIcon, 2);
        __vec_delete((char *)matrix->surfacesFE0, 3, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->surfacesEF0, 3, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->surfacesAE0, 0xd, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->surfaces860, 8, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->icons, 5, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->numbers, 8, 0x50, Surface_Dtor, 0, 0);
        __vec_delete((char *)matrix->charaIcons, 8, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete((Layout *)(int)&matrix->layout170, 2);
        Layout_Delete((Layout *)(int)&matrix->mainLayout, 2);
        Layout_Delete((Layout *)(int)&matrix->tabLayout, 2);
        Layout_Delete((Layout *)(int)&matrix->layout, 2);
        Task_Dtor((Task *)matrix, 0);
        if ((param_2 & 1) != 0) {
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
    int iVar1;

    iVar1 = matrix->openStep;
    if (iVar1 < 2) {
        if (iVar1 > 0) {
            InfoMatrix_UpdateList(matrix);
            return;
        }
    } else if (iVar1 < 3) {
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
    Pak_Release((int)((&s_pack_infomatrixex_pak)));
    InfoMatrix_SetState(&matrix->state, InfoMatrix_Finish_method, 0);
}

extern "C" void InfoMatrix_Finish(InfoMatrix *matrix)
{
    InfoMatrixParams t = matrix->params;
    t.finished = 1;
    InfoMatrix_SetParam(&matrix->state, &t);
}

typedef struct D {
    int d[0x5EC / 4];
} D;

void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id)
{
    D *d = (D *)InfoMatrix_GetRules(InfoMatrix_GetRulesId(matrix, (int)id));
    if (d)
        (*(D *)&matrix->rules) = *d;
    InfoMatrix_InitGroups(&matrix->current, (int)id, (const MenuGroupData *)((D *)&matrix->rules));
    InfoMatrixEx_UpdateSurface(matrix, id);
}

void InfoMatrix_UpdateCharaPanel(InfoMatrix *matrix)
{
    int *cur = &matrix->params.chara;
    if (matrix->charaPanelState == 1) {
        Layout_ClearFlags(&matrix->layout, g_LayoutHidden);
        Layout_PlayMotion(&matrix->layout, 2, 0, 0);
        matrix->charaPanelState = 2;
        bool on = InfoMatrix_GetCharaName(matrix, *cur) != 0;
        for (unsigned int i = 0; i < 2; i++)
            Layout_ShowPartNamed(&matrix->layout, g_InfoMatrixPanelParts[i], on);
    }
    if (Layout_IsMotionStopAt(&matrix->layout, 2) && matrix->charaPanelState == 2) {
        matrix->charaPanelState = 3;
    } else if (matrix->charaPanelState == 3) {
        InfoMatPop_IndexToId(*cur);
        if (InfoMatrix_IsCharaKnown(matrix, *cur))
            matrix->charaPanelState = 4;
    } else if (matrix->charaPanelState == 4) {
        InfoMatrix_UpdateLevel(matrix);
        matrix->charaPanelState = 5;
        Layout_PlayMotion(&matrix->layout, 1, 1, 0);
        Layout_ClearFlags(&matrix->layout, g_LayoutHidden);
        bool on = InfoMatrix_GetCharaName(matrix, *cur) != 0;
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&matrix->layout, g_InfoMatrixPanelLevelParts[i], on);
        int id = *cur;
        int image = -1;
        InfoMatrix_GetCharaTexture(matrix, id, &image);
        if (!InfoMatrix_IsCharaKnown(matrix, id))
            image = -1;
        InfoMatrixEx_SetCharacterImage(matrix, image);
    } else if (Layout_IsMotionStopAt(&matrix->layout, 1) && matrix->charaPanelState == 5) {
        matrix->charaPanelState = 0;
    }
}

void InfoMatrix_GetCharaTexture(InfoMatrix *infoMatrix, int i, int *out)
{
    int new_var;
    int v = -1;
    if ((i >= 0) && (i <= (new_var = 7))) {
        new_var = i;
        v = (new_var + 0x13E) << 16;
    }
    *out = v;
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
            Layout_SetPartNamed(
                &matrix->tabLayout, (const char *)g_InfoMatrixMtxTab00Part, g_InfoMatrixTabImages.images[matrix->tab]);
            Layout_SetPartNamed(&matrix->tabLayout, (const char *)g_InfoMatrixMtxCgr00Part,
                g_InfoMatrixCategoryImages.images[matrix->tab]);
        }
    }
}

unsigned int InfoMatrix_IsCharaKnown(InfoMatrix *matrix, unsigned int chara)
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

int InfoMatrix_GetRulesId(InfoMatrix *infoMatrix, int p1)
{
    return p1;
}

unsigned int InfoMatrix_GetCharaName(InfoMatrix *matrix, int chara)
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
    unsigned int name = 0;
    if (InfoMatPop_GetFlagTables(chara, (unsigned int *)flags, (unsigned int *)&flags[6])) {
        int hiddenFlag = flags[0] - 1;
        if (Flag_Get(flags[0]))
            name = (unsigned int)Chunk_Find((int *)&matrix->text, chara * 2 + 1);
        else if (Flag_Get(hiddenFlag))
            name = (unsigned int)Chunk_Find((int *)&matrix->text, chara * 2);
    }
    return name;
}

int InfoMatrix_GetEntryState(InfoMatrix *matrix, int sub)
{
    if (sub < 0 || sub >= 3)
        return 0x30;
    InfoMatrixParams *params = &matrix->params;
    return InfoMatrix_GetIdEntryState(matrix, InfoMatPop_IndexToId(*(int *)params), sub);
}

int InfoMatrix_GetCurrentText(void *sArg)
{
    InfoMatrix *infoMatrix = (InfoMatrix *)sArg;
    if (infoMatrix->viewMode == 1) {
        InfoMatrixParams *infoMatrixParams = &infoMatrix->params;
        return (int)InfoMatrix_GetText(infoMatrix, infoMatrixParams->chara, infoMatrix->tab, infoMatrixParams->slot);
    }
    return 0;
}

int InfoMatrix_UpdateLevel(InfoMatrix *matrix)
{
    int result = InfoMatrix_GetLevel(matrix->params.chara);
    matrix->level = result;
    return result;
}

void InfoMatrix_InitGroups(MenuGroups *groups, int id, const MenuGroupData *data)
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

unsigned int InfoMatrix_HasAnyGroup(unsigned int groups, unsigned int index)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    do {
        iVar1 = InfoMatrixEx_HasAvailableGroup((MenuGroups *)((unsigned int *)groups), iVar2, index);
        iVar2 = iVar2 + 1;
        if (iVar1 != 0) {
            return 1;
        }
    } while (iVar2 < 0x1b);
    return 0;
}

struct O {
    char p[0x214];
    float pulse;
    float pulseStep;
};

void InfoMatrix_UpdatePulse(void *oArg)
{
    O *o = (O *)oArg;
    float v;
    o->pulse += o->pulseStep;
    v = o->pulse;
    if (!(v < 255.0f)) {
        o->pulseStep = -o->pulseStep;
        o->pulse = 255.0f;
    } else if (v <= 0.0f) {
        o->pulseStep = -o->pulseStep;
        o->pulse = 0.0f;
    }
}

struct HH {
    int sub, id;
    InfoMatrix *s;

    HH(InfoMatrix *a, int b, int c) : sub(c), id(b), s(a) {}
};

inline int Same(int v)
{
    int k = v;
    if (k != v)
        k = 0;
    return k;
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
    case 0x24:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 0;
            else
                return 1;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 2;
            else
                return 3;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 4;
            else
                return 5;
        }
    case 0x22:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 6;
            else
                return 7;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 8;
            else
                return 9;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 10;
            else
                return 11;
        }
    case 0x29:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 12;
            else
                return 13;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 14;
            else
                return 15;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 16;
            else
                return 17;
        }
    case 0x25:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 18;
            else
                return 19;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 20;
            else
                return 21;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 22;
            else
                return 23;
        }
    case 0x23:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 24;
            else
                return 25;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 26;
            else
                return 27;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 28;
            else
                return 29;
        }
    case 0x27:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 30;
            else
                return 31;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 32;
            else
                return 33;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 34;
            else
                return 35;
        }
    case 0xE:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 36;
            else
                return 37;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 38;
            else
                return 39;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 40;
            else
                return 41;
        }
    case 0x14:
        switch (Same(k2)) {
        case 0:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, idx))
                return 42;
            else
                return 43;
        case 1:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, idx))
                return 44;
            else
                return 45;
        case 2:
            if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, idx))
                return 46;
            else
                return 47;
        }
    }
    return 0x30;
}

void InfoMatrix_LoadAssets(InfoMatrix *menu)
{
    switch (menu->state.phase) {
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
            InfoMatrix_SetState(&menu->state, InfoMatrix_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x41F) || !LayoutRes_CenterScripts(0x420) || !LayoutRes_CenterScripts(0x421) ||
            !LayoutRes_CenterScripts(0x422)) {
            InfoMatrix_SetState(&menu->state, InfoMatrix_Unload_method, 0);
            return;
        }
        InfoMatrix_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        if (!FileRef_Load((int)s_interface_infomatrixex_msg_bin, (FileRef *)&g_InfoMatrixFiles.records,
                (int)&g_InfoMatrixFiles.records.size)) {
            InfoMatrix_SetState(&menu->state, InfoMatrix_Unload_method, 0);
            break;
        }
        ScreenState *sequence = &menu->state;
        FileRef_Set((PopupDialog *)&menu->text, (int)g_InfoMatrixFiles.records.data, g_InfoMatrixFiles.records.size);
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = File_Load((g_InfoMatrixDataPaths[i]), 0, 0, -1, 0, 0);
            g_InfoMatrixFiles.images[i] = File_Load((g_InfoMatrixTextPaths[i]), 0, 0, -1, 0, 0);
        }
        for (int i = 0; i < 8; ++i)
            menu->texts[i] = (InfoMatrixText *)g_InfoMatrixFiles.images[i];
        for (unsigned int i = 0; i < 8; ++i)
            TexBank_Load((char *)(g_InfoMatrixTexPaths[i]), i + 0x13E, 0);
        InfoMatrix_SetState(sequence, InfoMatrix_UpdateOpen_method, 0);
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
        int group = selection->group;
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
    void Show();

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

void InfoMatrix_DrawEntry(InfoMatrix *s, const char *text1, const char *text2, const char *part1, const char *part2,
    const char *part3, const Pos2 &off1, const Pos2 &off2, const Pos2 &off3, int unused, Surface *surfArg, bool icon,
    bool sel)
{
    DrawEntrySurface *surf = (DrawEntrySurface *)surfArg;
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
        float w = g_DefaultTextSize;
        float h = 4.0f + w;
        g_InfoMatrixEntryTextSize.x = w;
        g_InfoMatrixEntryTextSize.y = h;
    }
    if (!g_InfoMatrixEntryTextSize2Ready) {
        g_InfoMatrixEntryTextSize2Ready = 1;
        float w = g_InfoMatrixEntryTextSize.x * g_InfoMatrixEntrySmallScale.x;
        float h = g_InfoMatrixEntryTextSize.y - 3.0f;
        g_InfoMatrixEntryTextSize2.x = w;
        g_InfoMatrixEntryTextSize2.y = h;
    }
    if (!g_InfoMatrixEntryTextSize3Ready) {
        g_InfoMatrixEntryTextSize3Ready = 1;
        float w = g_DefaultTextSize;
        float h = 12.0f + w;
        g_InfoMatrixEntryTextSize3.x = w;
        g_InfoMatrixEntryTextSize3.y = h;
    }
    if (text1 && text2 && part1 && part2 && part3) {
        Pos2W pos(0.0f, 0.0f);
        LayoutColor c;
        Layout_GetPartPos(&s->tabLayout, Layout_FindPart((Layout *)(&s->tabLayout), part1), (Vec2 *)&pos);
        pos += off1;
        pos.x -= 8.0f;
        pos.y -= 1.0f;
        c = Layout_GetPartColorNamed(&s->tabLayout, part1);
        if (sel) {
            c.r = 13;
            c.g = 48;
            c.b = 72;
        } else {
            c.r = 240;
            c.g = 240;
            c.b = 240;
        }
        Text_DrawFormattedVec((const Vec2 *)&pos, (const Vec2 *)&g_InfoMatrixEntryScale,
            (const Vec2 *)&g_InfoMatrixEntryTextSize, text1, 28, c.word, 1, 14, 0);
        if (icon) {
            Layout_GetPartPos(&s->tabLayout, Layout_FindPart((Layout *)(&s->tabLayout), part3), (Vec2 *)&pos);
            pos += off3;
            c = Layout_GetPartColorNamed(&s->tabLayout, part3);
            surf->Show();
            surf->pos = pos;
            if (c.a >= 255)
                c.a = (int)s->current.pulse;
            surf->SetCol2(c);
        }
        Layout_GetPartPos(&s->tabLayout, Layout_FindPart((Layout *)(&s->tabLayout), part2), (Vec2 *)&pos);
        pos += off2;
        pos.x -= 8.0f;
        c = Layout_GetPartColorNamed(&s->tabLayout, part2);
        if (sel) {
            c.r = 13;
            c.g = 48;
            c.b = 72;
        } else {
            c.r = 240;
            c.g = 240;
            c.b = 240;
        }
        if ((char *)&s->texts)
            Text_DrawFormattedVec((const Vec2 *)&pos, (const Vec2 *)&g_InfoMatrixEntrySmallScale,
                (const Vec2 *)&g_InfoMatrixEntryTextSize2, text2, 16, c.word, 1, 14, 0);
    }
}

inline void Play(Layout *layout, int m)
{
    Layout_PlayMotion(layout, m, 1, 0);
}

void InfoMatrix_PlayPanelMotion(InfoMatrix *matrix, int step)
{
    switch (step) {
    case 0: {
        Play(&matrix->mainLayout, 0);
        Layout_SetFlags(&matrix->tabLayout, g_LayoutHidden);
        Layout_SetFlags(&matrix->layout, g_LayoutHidden);
        Layout_SetPartNamed(&matrix->mainLayout, s_main_bg, 0x134000B);
        InfoMatrixParams *infoMatrixParams = (&matrix->params);
        int img = -1;
        InfoMatrix_GetCharaTexture(matrix, infoMatrixParams->chara, &img);
        InfoMatrixEx_SetCharacterImage(matrix, img);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
        break;
    }
    case 1: {
        Play(&matrix->mainLayout, 3);
        Play(&matrix->tabLayout, 1);
        Layout_SetPartNamed(&matrix->mainLayout, s_main_bg, 0x134000B);
        int img = -1;
        InfoMatrix_GetCharaTexture(matrix, 0, &img);
        InfoMatrixEx_SetCharacterImage(matrix, img);
        matrix->charaPanelState = 3;
        InfoMatrix_UpdateCharaPanel(matrix);
        break;
    }
    case 2: {
        InfoMatrixParams *infoMatrixParams = (&matrix->params);
        int id = infoMatrixParams->chara;
        int img = -1;
        InfoMatrix_GetCharaTexture(matrix, id, &img);
        if (!InfoMatrix_IsCharaKnown(matrix, id))
            img = -1;
        InfoMatrixEx_SetCharacterImage(matrix, img);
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
    void *groups, int idx, int kind, char **n0, bool *b0, char **n1, bool *b1, char **n2, bool *b2)
{
    unsigned int i;
    bool all = false;
    for (i = 0; i < 27; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixRuleIds[i], idx)) {
            all = true;
            break;
        }
    bool a = false;
    for (i = 0; i < 6; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixTabGroups1[i], idx)) {
            a = true;
            break;
        }
    bool b = false;
    for (i = 0; i < 6; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixTabGroups2[i], idx)) {
            b = true;
            break;
        }
    bool c = false;
    for (i = 0; i < 4; i++)
        if (InfoMatrixEx_SelectAvailableGroup((MenuGroups *)((Groups *)groups), g_InfoMatrixTabGroups3[i], idx)) {
            c = true;
            break;
        }
    switch (kind) {
    case 0:
        char *n[3] = {g_InfoMatrixTabParts[3], g_InfoMatrixTabParts[4], g_InfoMatrixTabParts[5]};
        *n0 = n[0];
        *b0 = a;
        *n1 = n[1];
        *b1 = b;
        *n2 = n[2];
        *b2 = c;
        break;
    case 1: {
        char *n[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[4], g_InfoMatrixTabParts[5]};
        *b0 = all;
        *n0 = n[0];
        *b1 = b;
        *n1 = n[1];
        *b2 = c;
        *n2 = n[2];
        break;
    }
    case 2: {
        char *n[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[1], g_InfoMatrixTabParts[5]};
        *b0 = all;
        *n0 = n[0];
        *b1 = a;
        *n1 = n[1];
        *b2 = c;
        *n2 = n[2];
        break;
    }
    case 3: {
        char *n[3] = {g_InfoMatrixTabParts[0], g_InfoMatrixTabParts[1], g_InfoMatrixTabParts[2]};
        *b0 = all;
        *n0 = n[0];
        *b1 = a;
        *n1 = n[1];
        *b2 = b;
        *n2 = n[2];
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
StateOf<InfoMatrixParams> *InfoMatrixState_Ctor(StateOf<InfoMatrixParams> *s)
{
    s->state.current = InfoMatrix_NoState_method;
    s->state.previous = InfoMatrix_NoState_method;
    s->state.phase = 0;
    s->params.chara = 0;
    s->params.scroll = 0;
    s->params.slot = 0;
    s->params.finished = 0;
    s->params.fD = 0;
    return s;
}
}

void InfoMatrixState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void InfoMatrix_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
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

void InfoMatrix_DrawHeader(InfoMatrix *matrix, const char *t0, const char *t1, const char *n0, const char *n1)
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
            float x = g_InfoMatrixHeaderTextSize.x * g_InfoMatrixHeaderSmallScale.x, y = g_InfoMatrixHeaderTextSize.y;
            g_InfoMatrixHeaderDigitSize.x = x;
            g_InfoMatrixHeaderDigitSize.y = y;
        }
        if (!g_InfoMatrixHeaderTallTextSizeReady) {
            g_InfoMatrixHeaderTallTextSizeReady = 1;
            g_InfoMatrixHeaderTallTextSize.x = g_DefaultTextSize;
            g_InfoMatrixHeaderTallTextSize.y = g_DefaultTextSize + 12.0f;
        }
        A2 pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        Layout_GetPartPos(&matrix->layout170, Layout_FindPart(&matrix->layout170, n0), &pos);
        pos.x -= g_InfoMatrixHeaderTextSize.x * 0.5f;
        LayoutColor c, d;
        c = Layout_GetPartColorNamed(&matrix->layout170, n0);
        Text_DrawFormattedVec(&pos, &g_InfoMatrixHeaderScale, &g_InfoMatrixHeaderTextSize, t0, 0x1C, V(&c), 1, 0xE, 0);
        InfoMatrixParams *sub = &matrix->params;
        Gfx_PushScissorRect(15.0f, 47.0f, 190.0f, 429.0f, 1, 0xE);
        Layout_GetPartPos(&matrix->layout170, Layout_FindPart(&matrix->layout170, n1), &pos);
        pos.x -= g_InfoMatrixHeaderTallTextSize.x * 0.5f;
        pos.y -= sub->scroll * g_InfoMatrixHeaderTallTextSize.y;
        c = Layout_GetPartColorNamed(&matrix->layout170, n1);
        c.r = 0x3F;
        c.g = 0xDE;
        c.b = 0xBD;
        Text_DrawFormattedVec(
            &pos, &g_InfoMatrixHeaderScale, &g_InfoMatrixHeaderTallTextSize, t1, 0x1C, c.word, 1, 0xE, 0);
        ScrollBar_SetAlphaFromColor(&matrix->scrollBar, V(&c));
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
    int v = surface->color;
    surface->color = ((a & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void OverrideAllPartColors(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_OverridePartColor(layout, i, color);
}

FORCE_INLINE void InitIndicatorsAndIcons(InfoMatrix *matrix, Pos2 &p, const LayoutColor &c)
{
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_SetAllPartOffsets(&matrix->indicator1240, (const Vec2 *)&p);
    MenuIndicator_Init(&matrix->indicator12A0);
    OverrideAllPartColors(&matrix->indicator12A0, c);
    p.x = 0.0f;
    p.y = 0.0f;
    Layout_SetAllPartOffsets(&matrix->indicator12A0, (const Vec2 *)&p);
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
    LayoutColor c;
    MenuIndicator_Init(&matrix->indicator1240);
    c.word = 0;
    OverrideAllPartColors(&matrix->indicator1240, c);
    InitIndicatorsAndIcons(matrix, p, c);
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
            InfoMatrix_SelectChara(matrix, (void *)matrix->startChara);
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
    Layout *l = &matrix->layout170;
    Layout_ClearFlags(l, g_LayoutHidden);
    Layout_PlayMotion(l, 0, 1, 0);
    int id = 0x13D0005;
    if (params.slot == 1)
        id = 0x13D0006;
    else if (params.slot == 2)
        id = 0x13D0007;
    Layout_SetPartNamed(l, s_mtx_b01, id);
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

static inline void SetupDetailScrollBar(InfoMatrix *matrix, InfoMatrixParams *shown, int k)
{
    const InfoMatrixParams *t = shown;
    if (!g_InfoMatrixDetailTextSizeReady) {
        g_InfoMatrixDetailTextSizeReady = 1;
        g_InfoMatrixDetailTextSize.x = g_DefaultTextSize;
        g_InfoMatrixDetailTextSize.y = g_DefaultTextSize + 12.0f;
    }
    int h1 = TextField_CalcHeight((int)InfoMatrix_GetText(matrix, k, matrix->tab, t->slot), 28);
    ScrollBar_SetupEx(
        &matrix->scrollBar, 177.0f, h1 * g_InfoMatrixDetailTextSize.y, 0xFFBEB450, h1 - 7, 0xFF323232, 1, 8);
}

static inline void ResetDetailScrollBar(InfoMatrix *matrix, const InfoMatrixParams &params)
{
    if (!g_InfoMatrixDetailTextSize2Ready) {
        g_InfoMatrixDetailTextSize2Ready = 1;
        g_InfoMatrixDetailTextSize2.x = g_DefaultTextSize;
        g_InfoMatrixDetailTextSize2.y = g_DefaultTextSize + 12.0f;
    }
    int h1 = TextField_CalcHeight((int)InfoMatrix_GetText(matrix, params.chara, matrix->tab, params.slot), 28);
    ScrollBar_SetupEx(
        &matrix->scrollBar, 177.0f, h1 * g_InfoMatrixDetailTextSize2.y, 0xFFBEB450, h1 - 7, 0xFF323232, 1, 8);
}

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
            void *obj = matrix->texts;
            if (obj) {
                if (matrix->viewMode == 0) {
                    if (matrix->tab != 0) {
                        bool ok = false;
                        InfoMatrixParams *shown = &matrix->params;
                        int k = shown->chara;
                        switch (matrix->tab) {
                        case 1:
                            switch (shown->slot) {
                            case 0:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 6, k) ||
                                    InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 7, k))
                                    ok = true;
                                break;
                            case 1:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 8, k) ||
                                    InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 9, k))
                                    ok = true;
                                break;
                            case 2:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 10, k) ||
                                    InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 11, k))
                                    ok = true;
                                break;
                            }
                            break;
                        case 2:
                            switch (shown->slot) {
                            case 0:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 0x15, k))
                                    ok = true;
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 0x16, k))
                                    ok = true;
                                break;
                            case 1:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 0x17, k))
                                    ok = true;
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 0x18, k))
                                    ok = true;
                                break;
                            case 2:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 0x19, k))
                                    ok = true;
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 0x1A, k))
                                    ok = true;
                                break;
                            }
                            break;
                        case 3:
                            switch (shown->slot) {
                            case 0:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 12, k) ||
                                    InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 13, k))
                                    ok = true;
                                break;
                            case 1:
                                if (InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 14, k) ||
                                    InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 15, k))
                                    ok = true;
                                break;
                            }
                            break;
                        }
                        if (ok) {
                            matrix->viewMode = 1;
                            InfoMatrix_SetPhase(&matrix->state, 5);
                            se = 0x2C;
                            SetupDetailScrollBar(matrix, shown, k);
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
                    int mv = 0;
                    if (!matrix->tabMoving)
                        mv = MenuInput_SelectLeftRightShoulder(&matrix->tab, 3, 0, true, false);
                    if (mv) {
                        Se_Play(SE_SWITCH_TAB);
                        InfoMatrixParams params = matrix->params;
                        params.scroll = 0;
                        params.slot = 0;
                        InfoMatrix_SetTabImages(matrix);
                        PlayTabMotion(matrix);
                        InfoMatrix_SetParam(&matrix->state, &params);
                    }
                    if (matrix->tab != 0) {
                        const char *nm = g_InfoMatrixDetailSharCsr02Part;
                        int cnt = 2;
                        if (matrix->tab == 3) {
                            nm = g_InfoMatrixDetailSharCsr01Part;
                            cnt = 1;
                        }
                        InfoMatrixParams params = matrix->params;
                        if (MenuInput_SelectUpDown(&params.slot, cnt, 0, true)) {
                            ResetDetailScrollBar(matrix, params);
                            Pos2 pos(452.0f, 58.0f);
                            ScrollBar_SetPos(&matrix->scrollBar, &pos);
                            ScrollBar_SetAdditive(&matrix->scrollBar);
                        }
                        LayoutColor c = Layout_GetPartColorNamed(&matrix->tabLayout, nm);
                        OverrideAllPartColors(&matrix->indicator12A0, c);
                        Pos2 p(0.0f, 0.0f);
                        Layout_GetPartPos(&matrix->tabLayout, Layout_FindPart(&matrix->tabLayout, nm), (Vec2 *)&p);
                        Layout_SetAllPartOffsets(&matrix->indicator12A0, (const Vec2 *)&p);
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
            int m = TextField_CalcHeight(InfoMatrix_GetCurrentText(matrix), 28) - 7;
            if (m < 0)
                m = 0;
            InfoMatrixParams params = matrix->params;
            int r = MenuInput_SelectUpDown(&params.scroll, m, 0, false);
            if (r) {
                InfoMatrix_SetParam(&matrix->state, &params);
                if (r == 1)
                    ScrollBar_ScrollUp(&matrix->scrollBar, 1);
                else if (r == 2)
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

inline int Id(const InfoMatrixParams *self)
{
    const InfoMatrixParams *infoMatrixParams = self;
    return infoMatrixParams->chara;
}

char *InfoMatrix_GetText(InfoMatrix *matrix, int i, int n, int m)
{
    switch (n) {
    case 1:
        InfoMatrixText **texts = matrix->texts;
        if (!texts)
            return 0;
        if (m == 0) {
            int id = Id(&matrix->params);
            int a = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 6, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 7, id);
            if (a)
                return texts[i]->pages[4];
            else if (b)
                return texts[i]->pages[5];
        }
        if (m == 1)
            return texts[i]->pages[0];
        if (m == 2)
            return texts[i]->pages[2];
        return 0;
    case 2: {
        InfoMatrixText **texts = matrix->texts;
        if (!texts)
            return 0;
        int id = Id(&matrix->params);
        if (m == 0) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 21, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 22, id);
            if (a)
                return texts[i]->pages[6];
            else if (b)
                return texts[i]->pages[7];
        }
        if (m == 1) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 23, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 24, id);
            if (a)
                return texts[i]->pages[8];
            else if (b)
                return texts[i]->pages[9];
        }
        if (m == 2) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 25, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 26, id);
            if (a)
                return texts[i]->pages[10];
            else if (b)
                return texts[i]->pages[11];
        }
        return 0;
    }
    case 3: {
        InfoMatrixText **texts = matrix->texts;
        if (!texts)
            return 0;
        int id = Id(&matrix->params);
        if (m == 0) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 12, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 13, id);
            if (a)
                return texts[i]->pages[12];
            else if (b)
                return texts[i]->pages[13];
        }
        if (m == 1) {
            int a = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 14, id);
            int b = InfoMatrix_CheckRule((MenuGroupData *)matrix->rules, 15, id);
            if (a)
                return texts[i]->pages[14];
            else if (b)
                return texts[i]->pages[15];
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

inline void SetCol(Surface *surface, int c)
{
    surface->color = c;
}

inline void SetAlpha(Surface *surface, const LayoutColor &c)
{
    surface->color = ((((int)c.word >> 24) & 0xFF) << 24) | (((surface->color >> 16) & 0xFF) << 16) |
                     (((surface->color >> 8) & 0xFF) << 8) | (surface->color & 0xFF);
}

inline void SetPartColors(Layout *layout, LayoutColor c)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_OverridePartColor(layout, i, c);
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

static inline void ShowCharaIcons(InfoMatrix *infoMatrix, InfoMatrixParams *sb, const LayoutColor &c, Pos2W &p)
{
    for (int i = 0; i < 8; i++) {
        if (InfoMatrix_IsCharaKnown(infoMatrix, i) == 1)
            Surface_SetResource(&infoMatrix->charaIcons[i], g_InfoMatrixCharaImages[i]);
        else
            Surface_SetResource(&infoMatrix->charaIcons[i], 0x13D0071);
        Show(&infoMatrix->charaIcons[i]);
        int col = c.word;
        if (i == sb->chara)
            col = Rgba(0x0D, 0x30, 0x48, c.a);
        SetCol(&infoMatrix->charaIcons[i], col);
        (*(Pos2W *)&infoMatrix->charaIcons[i].pos) = p;
        p.y += 21.0f;
    }
}

static inline void ShowCharaNumbers(InfoMatrix *infoMatrix, InfoMatrixParams *sb, const LayoutColor &c, Pos2W &p)
{
    for (int i = 0; i < 8; i++) {
        Show(&infoMatrix->numbers[i]);
        int col = c.word;
        if (i == sb->chara)
            col = Rgba(0x0D, 0x30, 0x48, c.a);
        SetCol(&infoMatrix->numbers[i], col);
        (*(Pos2W *)&infoMatrix->numbers[i].pos) = p;
        p.y += 21.0f;
    }
}

static inline void DrawThirdRuleLine(InfoMatrix *infoMatrix, int id, Pos2W &v, LayoutColor &c3)
{
    c3.r = c3.g = c3.b = 0xF0;
    if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 8, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[2], (const Vec2 *)&v, 0x40, 3, c3.word, true);
    else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 9, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[3], (const Vec2 *)&v, 0x40, 3, c3.word, true);
}

static inline void DrawFourthRuleLine(InfoMatrix *infoMatrix, int id, Pos2W &v, LayoutColor &c4)
{
    c4.r = c4.g = c4.b = 0xF0;
    if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 10, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[4], (const Vec2 *)&v, 0x40, 3, c4.word, true);
    else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 11, id))
        Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part, (const Vec2 *)&g_InfoMatrixTextSize,
            infoMatrix->lines[5], (const Vec2 *)&v, 0x40, 3, c4.word, true);
}

void InfoMatrix_Update(InfoMatrix *infoMatrix)
{
    InfoMatrix_CallState(&infoMatrix->state, infoMatrix);
    {
        Pos2W p(0.0f, CurId(infoMatrix) * 21.0f);
        Layout_SetPartOffsetNamed(&infoMatrix->tabLayout, s_shar_32x32_00_3, (const Vec2 *)&p);
    }
    if (infoMatrix->openStep == 2 && infoMatrix->tab != 0) {
        InfoMatrixParams t = infoMatrix->params;
        float h = 55.0f;
        if (infoMatrix->tab == 3)
            h = 71.0f;
        Pos2W p(0.0f, h * t.slot);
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
        LayoutColor c;
        c.word = 0;
        SetPartColors(&infoMatrix->indicator1240, c);
        SetPartColors(&infoMatrix->indicator12A0, c);
    }
    if (infoMatrix->openStep == 1) {
        float y = CurId(infoMatrix) * 21.0f;
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_shar_csr_00_2);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        p.y += y;
        Layout_SetAllPartOffsets(&infoMatrix->indicator1240, (const Vec2 *)&p);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        SetPartColors(&infoMatrix->indicator1240, c);
    }
    InfoMatrixParams *sb = &infoMatrix->params;
    if (InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->surfaces860[i]);
        if (infoMatrix->openStep == 1) {
            int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_font_00);
            LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
            c.word = c.a << 24 | 0xF0F0F0;
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
            p.x -= 8.0f;
            Pos2W q(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup00Part), (Vec2 *)&q);
            LayoutColor e = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup00Part);
            for (int i = 0; i < 8; i++) {
                int k = i;
                if (InfoMatrix_HasAnyGroup((unsigned int)&infoMatrix->groups[i], k)) {
                    LayoutColor d = e;
                    if (d.a >= 0xFF)
                        d.a = (int)infoMatrix->current.pulse;
                    Show(&infoMatrix->surfaces860[i]);
                    (*(Pos2W *)&infoMatrix->surfaces860[i].pos) = q;
                    SetAlpha(&infoMatrix->surfaces860[i], d);
                }
                int col = c.word;
                if (i == sb->chara)
                    col = Rgba(0x0D, 0x30, 0x48, c.a);
                const char *t = (const char *)InfoMatrix_GetCharaName(infoMatrix, k);
                if (!t)
                    t = (const char *)Chunk_Find(&infoMatrix->text, 0);
                Layout_DrawText(
                    &infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize, t, col, 0, 3);
                p.y += 21.0f;
                q.y += 21.0f;
            }
        }
        if (infoMatrix->tab == 0) {
            InfoMatrixParams t = infoMatrix->params;
            int id = t.chara;
            Pos2W v(-8.0f, 0.0f);
            LayoutColor c1 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[0], (const Vec2 *)&v, 0, 3,
                    c1.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 1, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont01Part2,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[1], (const Vec2 *)&v, 0, 3,
                    c1.a << 24 | 0xF0F0F0, true);
            LayoutColor c2 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 2, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[2], (const Vec2 *)&v, 0, 3,
                    c2.a << 24 | 0xF0F0F0, true);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 3, id))
                Layout_DrawTextNamed(&infoMatrix->tabLayout, g_InfoMatrixFont02Part,
                    (const Vec2 *)&g_InfoMatrixTextSize, infoMatrix->head[3], (const Vec2 *)&v, 0, 3,
                    c2.a << 24 | 0xF0F0F0, true);
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 6, id)) {
                const char *t = infoMatrix->lines[0];
                bool ruby = Text_HasRuby((char *)t);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2W p(0.0f, 0.0f);
                Layout_GetPartPos(
                    &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), nm), (Vec2 *)&p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, nm);
                c.r = c.g = c.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize,
                    t, 0x100, c.word, 0, 3);
            } else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 7, id)) {
                const char *t = infoMatrix->lines[1];
                bool ruby = Text_HasRuby((char *)t);
                const char *nm = ruby ? g_InfoMatrixFont06Part : g_InfoMatrixFont03Part;
                Pos2W p(0.0f, 0.0f);
                Layout_GetPartPos(
                    &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), nm), (Vec2 *)&p);
                p.x += -8.0f;
                if (ruby)
                    p.y += -2.0f;
                LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, nm);
                c.r = c.g = c.b = 0xF0;
                Layout_DrawFormattedText(&infoMatrix->tabLayout, (const Vec2 *)&p, (const Vec2 *)&g_InfoMatrixTextSize,
                    t, 0x100, c.word, 0, 3);
            }
            {
                LayoutColor c3 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont04Part);
                DrawThirdRuleLine(infoMatrix, id, v, c3);
            }
            {
                LayoutColor c4 = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixFont05Part);
                DrawFourthRuleLine(infoMatrix, id, v, c4);
            }
        }
    }
    {
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_mtx_slt_02);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->charaIcons[i]);
        ShowCharaIcons(infoMatrix, sb, c, p);
    }
    {
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), s_mtx_no_01);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        for (int i = 0; i < 8; i++)
            Hide(&infoMatrix->numbers[i]);
        ShowCharaNumbers(infoMatrix, sb, c, p);
    }
    {
        LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxRank00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout,
            Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxRank00Part), (Vec2 *)&p);
        for (int i = 0; i < 5; i++) {
            (*(Pos2W *)&infoMatrix->icons[i].pos) = p;
            SetAlpha(&infoMatrix->icons[i], c);
            p.x += 59.0f;
        }
    }
    {
        LayoutColor c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxCls00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout,
            Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxCls00Part), (Vec2 *)&p);
        (*(Pos2W *)&infoMatrix->matrixIcon.pos) = p;
        SetAlpha(&infoMatrix->matrixIcon, c);
    }
    for (int i = 0; i < 13; i++)
        Hide(&infoMatrix->surfacesAE0[i]);
    if (infoMatrix->openStep == 2 && infoMatrix->tab == 0) {
        LayoutColor c;
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 4, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 5, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x15, (Vec2 *)&p);
            p.x -= 2.0f;
            LayoutColor d = Layout_GetPartColor(&infoMatrix->tabLayout, 0x15);
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            Show(&infoMatrix->surfacesAE0[0]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[0].pos) = p;
            SetAlpha(&infoMatrix->surfacesAE0[0], d);
        }
        c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxWiseup01Part);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 0, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 1, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            p.y += 22.0f;
            Show(&infoMatrix->surfacesAE0[1]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[1].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[1], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 2, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 3, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            Show(&infoMatrix->surfacesAE0[2]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[2].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[2], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 6, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 7, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            p.y += 49.0f;
            Show(&infoMatrix->surfacesAE0[3]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[3].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[3], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 8, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 9, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 10, sb->chara) ||
            InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 11, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout,
                Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxWiseup01Part), (Vec2 *)&p);
            p.y += 80.0f;
            Show(&infoMatrix->surfacesAE0[4]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[4].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[4], d);
        }
        Pos2W off(-2.0f, 1.0f);
        Pos2W arr[3];
        c = Layout_GetPartColor(&infoMatrix->tabLayout, 0x1A);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 16, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p += off;
            Show(&infoMatrix->surfacesAE0[5]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[5].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[5], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 17, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 57.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[6]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[6].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[6], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 18, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 114.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[7]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[7].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[7], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 19, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 171.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[8]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[8].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[8], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 20, sb->chara)) {
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(&infoMatrix->tabLayout, 0x1A, (Vec2 *)&p);
            p.x += 228.0f;
            p += off;
            Show(&infoMatrix->surfacesAE0[9]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[9].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[9], d);
        }
        for (int i = 0; i < 3; i++) {
            arr[i].x = arr[i].y = 0.0f;
            int n = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, sb->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, sb->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            int a = -1;
            int b = 0;
            if (InfoMatrix_GetNameImage((int)infoMatrix, n, &a, &b))
                arr[i].x = (float)b;
        }
        Pos2W pos(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout,
            Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxSkill00Part), (Vec2 *)&pos);
        c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, g_InfoMatrixMtxSkill00Part);
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 21, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            Show(&infoMatrix->surfacesAE0[10]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[10].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[10], d);
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 22, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            Show(&infoMatrix->surfacesAE0[10]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[10].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[10], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 23, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            Show(&infoMatrix->surfacesAE0[11]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[11].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[11], d);
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 24, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            Show(&infoMatrix->surfacesAE0[11]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[11].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[11], d);
        }
        if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 25, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            p += arr[1];
            Show(&infoMatrix->surfacesAE0[12]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[12].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[12], d);
        } else if (InfoMatrixEx_SelectAvailableGroup(&infoMatrix->current, 26, sb->chara)) {
            Pos2W p(pos.x, pos.y);
            p += arr[0];
            p += arr[1];
            Show(&infoMatrix->surfacesAE0[12]);
            (*(Pos2W *)&infoMatrix->surfacesAE0[12].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesAE0[12], d);
        }
    }
    if (InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        InfoMatrixParams *sd = &infoMatrix->params;
        const char *n1 = 0;
        bool b1 = false;
        const char *n2 = 0;
        bool b2 = false;
        const char *n3 = 0;
        bool b3 = false;
        InfoMatrix_GetTabNames(
            &infoMatrix->current, sd->chara, infoMatrix->tab, (char **)&n1, &b1, (char **)&n2, &b2, (char **)&n3, &b3);
        Pos2W p(0.0f, 0.0f);
        LayoutColor c;
        if (b1) {
            Layout_GetPartPos(
                &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), n1), (Vec2 *)&p);
            c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, n1);
            Show(&infoMatrix->surfacesFE0[0]);
            (*(Pos2W *)&infoMatrix->surfacesFE0[0].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesFE0[0], d);
        } else
            Hide(&infoMatrix->surfacesFE0[0]);
        if (b2) {
            Layout_GetPartPos(
                &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), n2), (Vec2 *)&p);
            c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, n2);
            Show(&infoMatrix->surfacesFE0[1]);
            (*(Pos2W *)&infoMatrix->surfacesFE0[1].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesFE0[1], d);
        } else
            Hide(&infoMatrix->surfacesFE0[1]);
        if (b3) {
            Layout_GetPartPos(
                &infoMatrix->tabLayout, Layout_FindPart((Layout *)(&infoMatrix->tabLayout), n3), (Vec2 *)&p);
            c = Layout_GetPartColorNamed(&infoMatrix->tabLayout, n3);
            Show(&infoMatrix->surfacesFE0[2]);
            (*(Pos2W *)&infoMatrix->surfacesFE0[2].pos) = p;
            LayoutColor d = c;
            if (d.a >= 0xFF)
                d.a = (int)infoMatrix->current.pulse;
            SetAlpha(&infoMatrix->surfacesFE0[2], d);
        } else
            Hide(&infoMatrix->surfacesFE0[2]);
    }
    if (InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateOpen_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateMain_method) ||
        InfoMatrix_IsState((ScreenState *)&infoMatrix->state, InfoMatrix_UpdateClose_method)) {
        InfoMatrixParams *sc = &infoMatrix->params;
        int part = Layout_FindPart((Layout *)(&infoMatrix->tabLayout), g_InfoMatrixMtxSkill00Part);
        Pos2W p(0.0f, 0.0f);
        Layout_GetPartPos(&infoMatrix->tabLayout, part, (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColor(&infoMatrix->tabLayout, part);
        for (int i = 0; i < 3; i++) {
            int n = 0x30;
            if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x15 + i * 2, sc->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            else if (InfoMatrix_CheckRule((MenuGroupData *)infoMatrix->rules, 0x16 + i * 2, sc->chara) == 1)
                n = InfoMatrix_GetEntryState((InfoMatrix *)((signed char *)infoMatrix), i);
            int a = -1;
            int b = 0;
            if (InfoMatrix_GetNameImage((int)infoMatrix, n, &a, &b)) {
                (*(Pos2W *)&infoMatrix->surfaces1120[i].pos) = p;
                Surface_SetResource(&infoMatrix->surfaces1120[i], a);
                SetAlpha(&infoMatrix->surfaces1120[i], c);
                Show(&infoMatrix->surfaces1120[i]);
                p.x += (float)b;
            } else
                Hide(&infoMatrix->surfaces1120[i]);
        }
    }
    MenuIndicator_Update(&infoMatrix->indicator1240);
    MenuIndicator_Update(&infoMatrix->indicator12A0);
    if (sb->finished == 1)
        InfoMatrix_Close();
}
