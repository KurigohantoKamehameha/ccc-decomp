#include "game/layout_funcs.h"
#include "game/vec_copy.h"
#include "game/mob.h"
#include "game/game_over.h"
#include "game/game_over_menu_funcs.h"
#include "game/popup_dialog_funcs.h"

extern "C" {
extern char s_cgr_01[1], s_cgr_02[1], s_csr_00[1];

inline void GetPos(Mob *mob, Vec3Copy *position, int part)
{
    Mob_GetPartPos(mob->layout, part, position);
}

void GameOverMenu_Draw(GameOver *gameOver)
{
    LayoutColor c;
    Vec3Copy p;
    int part = -1;
    switch (gameOver->choice) {
    case 0:
        part = Mob_FindPart(gameOver->mob->layout, s_cgr_01);
        break;
    case 1:
        part = Mob_FindPart(gameOver->mob->layout, s_cgr_02);
        break;
    }
    if (part > -1) {
        c = Mob_GetPartColor(gameOver->mob->layout, part);
        c.rgba[0] = 0xD;
        c.rgba[1] = 0x30;
        c.rgba[2] = 0x48;
        Mob_SetPartColor(gameOver->mob->layout, part, c);
    }
    Mob_Draw(gameOver->mob->layout, 0, 0, 0);
    if (gameOver->step == 10) {
        int id = Mob_FindPart(gameOver->mob->layout, s_csr_00);
        p.x = 0;
        p.y = 0;
        p.z = 0;
        Vec3Copy *result = &p;
        if (id != -1)
            GetPos(gameOver->mob, result, id);
        Mob_Draw(gameOver->loadMob->layout, p.x, p.y + gameOver->choice * 20, 0);
    }
    if (gameOver->state >= 1 && gameOver->state == 2)
        PopupDialog_Draw(&gameOver->dialog);
}
}
