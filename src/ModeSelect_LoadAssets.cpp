#include "game/layout.h"
#include "game/mode_select.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob_funcs.h"
#include "game/mode_select_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct Display
{
    int field0;
    void *mob;
    char pad8[0x14];
    int *motion;
} Display;

extern const char s_interface_modeselect_modeselect_bin[1], s_interface_modeselect_modeselect_txb[1],
    s_interface_modeselect_modeselect_00_dat[1], s_interface_modeselect_0000_mob[1];
extern const char s_shar_32x32[1], s_mode_ttl02[1], s_shar_icon[1];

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
}
