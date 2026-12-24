#include "game/vec.h"
#include "game/layout.h"
#include "game/main_menu.h"
#include "game/part_id.h"
#include "game/file_buf_funcs.h"
#include "game/gauge_funcs.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/selection_parts.h"
#include "game/surface_funcs.h"

extern "C" {
extern const char *D_08A2933C, *D_08A29364;
extern const char *const g_MainMenuGaugeImages[3];
extern int D_089BB8A8;
extern const PartId D_089B793C[11];
extern const char s_shar_no_01_00[1], s_shar_no_00_00[1], s_shar_no_00_02[1], s_shar_no_00_01[1],
    s_interface_mainmenu_help_bin[1], s_main_hp[1], s_main_mp_00[1], s_main_mp_01[1], s_main_hp_gate[1],
    s_main_master_lv[1], s_main_no_00_00[1], s_main_no_00_01[1], s_main_money[1], s_shar_ppt[1];
}

inline void Init(Surface *f, int id)
{
    Surface_SetResource(f, id);
    f->priority = 14;
    f->enabled = 1;
}

void MainMenu_SetupLayouts(MainMenu *menu)
{
    Layout_Setup(&menu->mainLayout, 0x41C, 0x41C, 0x12C, 1, 1);
    Layout_SetVar(&menu->mainLayout, 0, (int)MainMenu_DrawCallback);
    Layout_SetPart(&menu->mainLayout, 0, 0x134000B);
    Layout_SetFlags(&menu->mainLayout, (unsigned int)D_08A2933C);
    Vec2A a, b;
    a.x = 86.0f;
    a.y = 5.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    Vec2A *pb = &b;
    for (int i = 0; i < 3; i++)
        Gauge_Setup(&menu->gauges[i], (const Vec2W *)&a, pb, (int)g_MainMenuGaugeImages[i], 1, 14, 1.0f);
    Layout_Setup(&menu->textLayout, 0x41D, 0x41D, 0x12C, 1, 1);
    Init(&menu->partnerImage, -1);
    Init(&menu->playerImage, -1);
    Init(&menu->sgImage, -1);
    menu->sgImage.flags |= D_089BB8A8;
    for (int i = 0; i < 3; i++)
        Init(&menu->slashes[i], 0x1340020);
    PartId parts[11];
    memcpy(parts, D_089B793C, sizeof(parts));
    for (unsigned int i = 0; i < 11; i++)
        Layout_SetPartNamed(&menu->mainLayout, parts[i].name, parts[i].id);
    const char *hide[4] = {s_shar_no_01_00, s_shar_no_00_00, s_shar_no_00_02, s_shar_no_00_01};
    for (unsigned int i = 0; i < 4; i++)
        Layout_ShowPartNamed(&menu->mainLayout, hide[i], false);
    Layout_SetFlags(&menu->mainLayout, (unsigned int)D_08A29364);
    MainMenu_InitWidgets((Layout *)menu);
    FileBuf_Load(&menu->text, (int)s_interface_mainmenu_help_bin);
    const char *names[10] = {s_main_hp, s_main_mp_00, s_main_mp_01, s_main_hp_gate, s_main_master_lv, s_main_no_00_00,
        s_main_no_00_01, s_main_money, s_shar_no_01_00, s_shar_ppt};
    for (unsigned int i = 0; i < 10; i++) {
        const char *n = names[i];
        Layout_SetPartPriority(&menu->mainLayout, Layout_FindPart(&menu->mainLayout, n),
            Layout_GetPartPriorityNamed(&menu->mainLayout, n) + 1);
    }
}
