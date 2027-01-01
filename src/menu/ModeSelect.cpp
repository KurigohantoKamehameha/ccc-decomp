#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/mode_select.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_parts.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/mode_select_globals.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/shop.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern int g_ModeEasyParts[2];
extern int g_ModeNormalParts[2];
extern int g_ModeManiacParts[2];
extern const char s_interface_modeselect_modeselect_bin[UNSIZED], s_interface_modeselect_modeselect_txb[UNSIZED],
    s_interface_modeselect_modeselect_00_dat[UNSIZED], s_interface_modeselect_0000_mob[UNSIZED], s_shar_32x32[UNSIZED],
    s_mode_ttl02[UNSIZED], s_shar_icon[UNSIZED], s_shar_csr[UNSIZED];
extern char s_font_00_3[UNSIZED];
}

void ModeSelect_Open(void)
{
    if (g_ModeSelect != 0) {
        return;
    }
    Addr result = (Addr)Mem_New(0x200);
    if (result == 0) {
        return;
    }
    ModeSelect_Ctor(result);
}

int ModeSelect_IsOpen(void)
{
    return g_ModeSelect != 0;
}

Addr ModeSelect_Ctor(Addr menu)
{
    Task_Ctor((Task *)menu, 0);
    *(REF(unsigned char) *)(menu + 0x44) = (unsigned char *)&ModeSelect_vtable;
    Layout_Ctor((Layout *)(menu + 0x50));
    FileBuf_Ctor((FileRef *)(unsigned int *)(menu + 0xb0));
    PopupDialog_CtorEx((PopupDialog *)(menu + 0xc0), 2, 1);
    *(int *)(menu + 0x48) = 0;
    *(int *)(menu + 500) = 1;
    Task_AddChild(g_RootTask, (Task *)menu);
    ModeSelect_LoadAssets((ModeSelect *)menu);
    g_ModeSelect = (ModeSelect *)menu;
    return menu;
}

void ModeSelect_LoadAssets(ModeSelect *select)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    select->state = 0;

    FileBuf_Load(&select->text, (Addr)s_interface_modeselect_modeselect_bin);
    TexBank_Load((char *)s_interface_modeselect_modeselect_txb, 0x105, 0);
    LayoutRes_Load(s_interface_modeselect_modeselect_00_dat, 0x4B, (int)1);
    int pack = 0x22;
    ResTable_Add(s_interface_modeselect_0000_mob, 0x22);
    Mob_MoveRootParts(LayoutRes_Get(0x4B, 1), (const Vec3A *)position);
    Mob_SetFrame(LayoutRes_Get(0x4B, 1), 0x105);
    Mob_SetPriority(LayoutRes_Get(0x4B, 1), 0xB);
    Mob_SetPartFlags(LayoutRes_Get(0x4B, 1), 0x200);
    void *layout = LayoutRes_Get(0x4B, 1);
    select->mob = Mob_CreateOrFail(1, (Script *)layout, -1, 0, 0);
    *select->mob->packs = pack;

    Layout *indicator = &select->indicator;
    MenuIndicator_Init(indicator);
    Layout_SetPriority(indicator, 0xB);
    Layout_SetLayer(indicator, 0);

    int part = Mob_FindPart(select->mob->layout, s_shar_32x32);
    if (part != -1) {
        Mob_SetPartFrame(select->mob->layout, part, 0x134);
        Mob_SetPartImage(select->mob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(select->mob->layout, s_mode_ttl02);
    if (part != -1) {
        Mob_SetPartFrame(select->mob->layout, part, 0x134);
        Mob_SetPartImage(select->mob->layout, part, 0, 0x134000C);
    }
    part = Mob_FindPart(select->mob->layout, s_shar_icon);
    if (part != -1) {
        Mob_SetPartFrame(select->mob->layout, part, 0x134);
        Mob_SetPartImage(select->mob->layout, part, 0, 0x1340011);
    }
}

void ModeSelect_Unload(ModeSelect *select)
{
    FileBuf_Release((FileBuffer *)&select->text);
    MenuIndicator_Release(&select->indicator);
    LayoutRes_Unload(0x4B);
    TexBank_Free(0x105);
    ResTable_Remove(0x22);
    if (!((select->mob) == 0)) {
        Mob_Delete(select->mob);
    }
}

void ModeSelect_Draw(ModeSelect *select)
{
    if (select->state != 30) {
        LayoutColor color;
        int *parts = 0;
        int count = 0, i;
        switch (select->difficulty) {
        case 0:
            parts = g_ModeEasyParts;
            count = 2;
            break;
        case 1:
            parts = g_ModeNormalParts;
            count = 2;
            break;
        case 2:
            parts = g_ModeManiacParts;
            count = 2;
            break;
        }
        if (parts) {
            for (i = 0; i < count; i++) {
                int part = Mob_FindPart(select->mob->layout, (const char *)AS_POINTER(parts[i]));
                if (part != -1) {
                    color = LayoutColor(Mob_GetPartColor(select->mob->layout, part));
                    color.rgba[0] = 0xD;
                    color.rgba[1] = 0x30;
                    color.rgba[2] = 0x48;
                    Mob_SetPartColor(select->mob->layout, part, color);
                }
            }
        }
        Mob_Draw(select->mob->layout, 0, 0, 0);
        MenuIndicator_Draw(&select->indicator);
        PopupDialog_Draw(&select->dialog);
        ModeSelect_DrawText(select);
    }
}

inline void tint(ModeSelect *self, LayoutColor color)
{
    for (int i = 0; i < self->indicator.partCount; i++) {
        Layout_SetPartAlpha(&self->indicator, i, color);
    }
}

void ModeSelect_DrawText(ModeSelect *select)
{
    int part = Mob_FindPart(select->mob->layout, s_font_00_3);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(select->mob->layout, part);
    tint(select, color);
    Vec2A pos;
    Mob_GetPartPos(select->mob->layout, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(x, y, scale, scale, 15, 0x12, (const char *)Chunk_Find((char *)&select->text, select->difficulty), 0,
        color.word, 0, 0x200000, 0, 0xB, 0, 0);
}

void ModeSelect_Dtor(ModeSelect *select, int flags)
{
    if (select) {
        select->vtable = ModeSelect_vtable;
        ModeSelect_Unload(select);
        g_ModeSelect = 0;
        PopupDialog_Dtor(&select->dialog, 2);
        FileBuf_Dtor((Addr)&select->text, 2);
        Layout_Dtor(&select->indicator, 2);
        Task_Dtor((Task *)select, 0);
        if (flags & 1)
            Mem_Free(select);
    }
}

inline bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void Add(Pos3W &out, Pos3W &a, Pos3W &b)
{
    Pos3W sum;
    Vfpu_Vec3Add(&sum, &a, &b);
    out = Pos3W(sum.x, sum.y, sum.z);
}

void ModeSelect_Update(ModeSelect *modeSelect)
{
    switch (modeSelect->state) {
    case 0:
        Mob_Play(modeSelect->mob, -1, 1, 0);
        modeSelect->state = 10;
    case 10:
        if (modeSelect->mob->flags & MOB_ENDED) {
            if (!g_Save.clearCount) {
                modeSelect->state = 11;
            } else {
                modeSelect->state = 20;
                PopupDialog_SetMode(&modeSelect->dialog, 1);
                PopupDialog_SetText(
                    (PopupDialog *)&modeSelect->dialog, (const char *)Chunk_Find(&modeSelect->text, 3), 0);
            }
        }
        break;
    case 11: {
        int moved = 0;
#ifdef CCC_PORT
        MenuPointer_ReportList(modeSelect, modeSelect->difficulty, 3, modeSelect->difficulty, 3);
#endif
        if (IsPressed(PAD_CIRCLE)) {
            Save_SetDifficulty(modeSelect->difficulty);
            Mob_Play(modeSelect->mob, -1, 0, 0);
            modeSelect->state = 12;
            Play(3, false);
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_UP)) {
            if (--modeSelect->difficulty < 0)
                modeSelect->difficulty = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_DOWN)) {
            if (++modeSelect->difficulty >= 3)
                modeSelect->difficulty = 0;
            moved = 1;
        }
        if (moved)
            Play(2, true);
    } break;
    case 12:
        if (modeSelect->mob->flags & MOB_ENDED) {
            modeSelect->done = 1;
            modeSelect->state = 30;
            return;
        }
        break;
    case 20:
        if (!PopupDialog_IsOpen(&modeSelect->dialog)) {
            modeSelect->state = 21;
            PopupDialog_SetMode(&modeSelect->dialog, 2);
            PopupDialog_SetText((PopupDialog *)&modeSelect->dialog, (const char *)Chunk_Find(&modeSelect->text, 4), 0);
        }
        break;
    case 21:
        if (!PopupDialog_IsOpen(&modeSelect->dialog))
            modeSelect->state = 11;
        break;
    case 30:
        return;
    }
    Mob_Update(modeSelect->mob);
    Mob_UpdateParts((MobLayout *)modeSelect->mob->layout, 0, 0, 0);
    Pos3W rowOffset(0.0f, modeSelect->difficulty * 21.0f, 0.0f);
    int part = Mob_FindPart(modeSelect->mob->layout, s_shar_csr);
    if (part != -1) {
        Pos3W pos(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(modeSelect->mob->layout, part, &pos);
        Add(pos, pos, rowOffset);
        Mob_SetPartPos(modeSelect->mob->layout, part, &pos);
    }
    part = Mob_FindPart(modeSelect->mob->layout, s_shar_32x32);
    if (part != -1) {
        Pos3W pos(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(modeSelect->mob->layout, part, &pos);
        Add(pos, pos, rowOffset);
        Mob_SetPartPos(modeSelect->mob->layout, part, &pos);
    }
    MenuIndicator_Update(&modeSelect->indicator);
    PopupDialog_Update((SvtSelect *)&modeSelect->dialog);
    int last = Mob_FindPart(modeSelect->mob->layout, s_shar_csr);
    if (last != -1) {
        LayoutColor partColor = Mob_GetPartColor(modeSelect->mob->layout, last);
        SetAllPartAlpha(&modeSelect->indicator, partColor);
        Pos3W cursorPos;
        Mob_GetPartPos(modeSelect->mob->layout, last, &cursorPos);
        Pos2W indicatorPos(cursorPos.x, cursorPos.y);
        *(Pos2W *)&modeSelect->indicator.pos = indicatorPos;
    }
}
