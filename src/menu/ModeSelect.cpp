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
#include "game/res_table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/vec.h"

extern "C" {
int PopupDialog_CtorEx(int param_1, unsigned int param_2, unsigned int param_3);
extern int g_ModeEasyParts[2];
extern int g_ModeNormalParts[2];
extern int g_ModeManiacParts[2];
void PopupDialog_Draw(void *);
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
    PopupDialog_CtorEx(menu + 0xc0, 2, 1);
    *(unsigned int *)(menu + 0x48) = 0;
    *(unsigned int *)(menu + 500) = 1;
    Task_AddChild((Task *)g_RootTask, (Task *)menu);
    ModeSelect_LoadAssets((ModeSelect *)menu);
    g_ModeSelect = (ModeSelect *)menu;
    return menu;
}

typedef struct Display {
    int field0;
    void *mob;
    char pad8[0x14];
    int *motion;
} Display;

void ModeSelect_LoadAssets(ModeSelect *menu)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    menu->state = 0;

    FileBuf_Load(&menu->text, (int)s_interface_modeselect_modeselect_bin);
    TexBank_Load((char *)s_interface_modeselect_modeselect_txb, 0x105, 0);
    LayoutRes_Load(s_interface_modeselect_modeselect_00_dat, 0x4B, (void *)1);
    int motion = 0x22;
    ResTable_Add(s_interface_modeselect_0000_mob, 0x22);
    Mob_MoveRootParts(LayoutRes_Get(0x4B, 1), (const Vec3A *)position);
    Mob_SetFrame(LayoutRes_Get(0x4B, 1), 0x105);
    Mob_SetPriority(LayoutRes_Get(0x4B, 1), 0xB);
    Mob_SetPartFlags(LayoutRes_Get(0x4B, 1), 0x200);
    void *layout = LayoutRes_Get(0x4B, 1);
    menu->mob = Mob_CreateOrFail(1, (Script *)layout, -1, 0, 0);
    *((Display *)menu->mob)->motion = motion;

    Layout *scene = &menu->indicator;
    MenuIndicator_Init(scene);
    Layout_SetPriority(scene, 0xB);
    Layout_SetLayer(scene, 0);

    int part = Mob_FindPart((Script *)(((Display *)menu->mob)->mob), s_shar_32x32);
    if (part != -1) {
        Mob_SetPartFrame((Script *)(((Display *)menu->mob)->mob), part, 0x134);
        Mob_SetPartImage((Script *)(((Display *)menu->mob)->mob), part, 0, 0x134000C);
    }
    part = Mob_FindPart((Script *)(((Display *)menu->mob)->mob), s_mode_ttl02);
    if (part != -1) {
        Mob_SetPartFrame((Script *)(((Display *)menu->mob)->mob), part, 0x134);
        Mob_SetPartImage((Script *)(((Display *)menu->mob)->mob), part, 0, 0x134000C);
    }
    part = Mob_FindPart((Script *)(((Display *)menu->mob)->mob), s_shar_icon);
    if (part != -1) {
        Mob_SetPartFrame((Script *)(((Display *)menu->mob)->mob), part, 0x134);
        Mob_SetPartImage((Script *)(((Display *)menu->mob)->mob), part, 0, 0x1340011);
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

struct Lay {
    int f0;
    void *mob;
};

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
                int part = Mob_FindPart((Script *)(((Lay *)select->mob)->mob), (const char *)tbl[i]);
                if (part != -1) {
                    xc = LayoutColor(Mob_GetPartColor((Script *)(((Lay *)select->mob)->mob), part));
                    xc.rgba[0] = 0xD;
                    xc.rgba[1] = 0x30;
                    xc.rgba[2] = 0x48;
                    Mob_SetPartColor((Script *)(((Lay *)select->mob)->mob), part, xc);
                }
            }
        }
        Mob_Draw((Script *)(((Lay *)select->mob)->mob), 0, 0, 0);
        MenuIndicator_Draw(&select->indicator);
        PopupDialog_Draw(((char *)&select->dialog));
        ModeSelect_DrawText(select);
    }
}

struct Card {
    char pad[0x48];
    Mob *frame;
    char pad4C[4];
    Layout layout;
    char chunk[0x1F4 - 0xB0];
    int textId;

    void tint(LayoutColor c)
    {
        for (int i = 0; i < layout.partCount; i++) {
            Layout_SetPartAlpha(&layout, i, c);
        }
    }
};

void ModeSelect_DrawText(ModeSelect *card)
{
    int part = Mob_FindPart(((Card *)card)->frame->layout, s_font_00_3);
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(((Card *)card)->frame->layout, part);
    ((Card *)card)->tint(color);
    Vec2A pos;
    Mob_GetPartPos(((Card *)card)->frame->layout, part, &pos);
    float x = pos.x;
    float y = pos.y;
    const float scale = 1.0f;
    Text_Draw(x, y, 15, 0x12, (const char *)Chunk_Find(((Card *)card)->chunk, ((Card *)card)->textId), 0, color.word,
        scale, scale, 0, 0x200000, 0, 0xB, 0, 0);
}
