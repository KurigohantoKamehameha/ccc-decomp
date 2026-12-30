#include "game/mode_select.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/mode_select_globals.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/shop.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/vec.h"

extern "C" {
extern int g_ModeEasyParts[2];
extern int g_ModeNormalParts[2];
extern int g_ModeManiacParts[2];
extern const char s_interface_modeselect_modeselect_bin[1], s_interface_modeselect_modeselect_txb[1],
    s_interface_modeselect_modeselect_00_dat[1], s_interface_modeselect_0000_mob[1], s_shar_32x32[1], s_mode_ttl02[1],
    s_shar_icon[1];
extern char s_font_00_3[1];
}

void ModeSelect_Open(void)
{
    if (g_ModeSelect != 0) {
        return;
    }
    int result = (int)Mem_New(0x200);
    if (result == 0) {
        return;
    }
    ModeSelect_Ctor(result);
}

int ModeSelect_IsOpen(void)
{
    return g_ModeSelect != 0;
}

int ModeSelect_Ctor(int menu)
{
    Task_Ctor((Task *)menu, 0);
    *(unsigned char **)(menu + 0x44) = (unsigned char *)&ModeSelect_vtable;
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

void ModeSelect_LoadAssets(ModeSelect *menu)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    menu->state = 0;

    FileBuf_Load(&menu->text, (int)s_interface_modeselect_modeselect_bin);
    TexBank_Load((char *)s_interface_modeselect_modeselect_txb, 0x105, 0);
    LayoutRes_Load(s_interface_modeselect_modeselect_00_dat, 0x4B, (int)1);
    int motion = 0x22;
    ResTable_Add(s_interface_modeselect_0000_mob, 0x22);
    Mob_MoveRootParts(LayoutRes_Get(0x4B, 1), (const Vec3A *)position);
    Mob_SetFrame(LayoutRes_Get(0x4B, 1), 0x105);
    Mob_SetPriority(LayoutRes_Get(0x4B, 1), 0xB);
    Mob_SetPartFlags(LayoutRes_Get(0x4B, 1), 0x200);
    void *layout = LayoutRes_Get(0x4B, 1);
    menu->mob = Mob_CreateOrFail(1, (Script *)layout, -1, 0, 0);
    *menu->mob->packs = motion;

    Layout *scene = &menu->indicator;
    MenuIndicator_Init(scene);
    Layout_SetPriority(scene, 0xB);
    Layout_SetLayer(scene, 0);

    int part = Mob_FindPart((menu->mob->layout), s_shar_32x32);
    if (part != -1) {
        Mob_SetPartFrame((menu->mob->layout), part, 0x134);
        Mob_SetPartImage((menu->mob->layout), part, 0, 0x134000C);
    }
    part = Mob_FindPart((menu->mob->layout), s_mode_ttl02);
    if (part != -1) {
        Mob_SetPartFrame((menu->mob->layout), part, 0x134);
        Mob_SetPartImage((menu->mob->layout), part, 0, 0x134000C);
    }
    part = Mob_FindPart((menu->mob->layout), s_shar_icon);
    if (part != -1) {
        Mob_SetPartFrame((menu->mob->layout), part, 0x134);
        Mob_SetPartImage((menu->mob->layout), part, 0, 0x1340011);
    }
}

void ModeSelect_Unload(ModeSelect *select)
{
    FileBuf_Release((FileBuffer *)&select->text);
    MenuIndicator_Release(&select->indicator);
    LayoutRes_Unload(0x4B);
    TexBank_Free(0x105);
    ResTable_Remove(0x22);
    if (!((*(int *)&select->mob) == 0)) {
        Mob_Delete((Mob *)(*(int *)&select->mob));
    }
}

void ModeSelect_Draw(ModeSelect *select)
{
    if (select->state != 30) {
        LayoutColor xc;
        int *tbl = 0;
        int n = 0, i;
        switch (select->difficulty) {
        case 0:
            tbl = g_ModeEasyParts;
            n = 2;
            break;
        case 1:
            tbl = g_ModeNormalParts;
            n = 2;
            break;
        case 2:
            tbl = g_ModeManiacParts;
            n = 2;
            break;
        }
        if (tbl) {
            for (i = 0; i < n; i++) {
                int part = Mob_FindPart((select->mob->layout), (const char *)tbl[i]);
                if (part != -1) {
                    xc = LayoutColor(Mob_GetPartColor((select->mob->layout), part));
                    xc.rgba[0] = 0xD;
                    xc.rgba[1] = 0x30;
                    xc.rgba[2] = 0x48;
                    Mob_SetPartColor((select->mob->layout), part, xc);
                }
            }
        }
        Mob_Draw((select->mob->layout), 0, 0, 0);
        MenuIndicator_Draw(&select->indicator);
        PopupDialog_Draw((PopupDialog *)((char *)&select->dialog));
        ModeSelect_DrawText(select);
    }
}

inline void tint(ModeSelect *self, LayoutColor c)
{
    for (int i = 0; i < self->indicator.partCount; i++) {
        Layout_SetPartAlpha(&self->indicator, i, c);
    }
}

void ModeSelect_DrawText(ModeSelect *card)
{
    int part = Mob_FindPart(card->mob->layout, s_font_00_3);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(card->mob->layout, part);
    tint(card, color);
    Vec2A pos;
    Mob_GetPartPos(card->mob->layout, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(x, y, scale, scale, 15, 0x12, (const char *)Chunk_Find((char *)&card->text, card->difficulty), 0,
        color.word, 0, 0x200000, 0, 0xB, 0, 0);
}

void ModeSelect_Dtor(ModeSelect *select, int f)
{
    if (select) {
        select->vtable = (void *)ModeSelect_vtable;
        ModeSelect_Unload(select);
        g_ModeSelect = 0;
        PopupDialog_Dtor(&select->dialog, 2);
        FileBuf_Dtor((int)((char *)&select->text), 2);
        Layout_Dtor(&select->indicator, 2);
        Task_Dtor((Task *)select, 0);
        if (f & 1)
            Mem_Free(select);
    }
}
