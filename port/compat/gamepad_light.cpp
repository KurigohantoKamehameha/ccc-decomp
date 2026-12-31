#include "gamepad_light.h"

#include "../platform/platform.h"
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/save.h"

// Without a Servant: the cherry blossoms of the title
static const int USUAL = 0xFF3C78;
// Nearly defeated is less than one part of this many.
static const int DANGER = 4;
// How long one breath takes, and how dark it gets, in parts of 256
static const int BREATH_STEPS = 40;
static const int DARKEST = 40;

static int GetColor()
{
    switch (g_Save.chosenServantId) {
    case CHARA_SABER:
        return 0xFF0A14;
    case CHARA_ARCHER:
        return 0xFF5000;
    case CHARA_CASTER:
        return 0x2828FF;
    case CHARA_GILGAMESH:
        return 0xFFA000;
    }
    return USUAL;
}

static int Darken(int color, int part)
{
    const int red = (color >> 16) * part >> 8;
    const int green = (color >> 8 & 0xFF) * part >> 8;
    const int blue = (color & 0xFF) * part >> 8;
    return red << 16 | green << 8 | blue;
}

static bool IsInDanger()
{
    const Battle *battle = g_Battle;
    if (battle && battle->units[0] && battle->units[0]->actor)
        return Chara_GetHp(battle->units[0]->actor) * DANGER < Chara_GetMaxHp(battle->units[0]->actor);
    return g_Save.chosenServantId && g_Save.servantHp * DANGER < g_Save.servantMaxHp;
}

void GamepadLight_Update(void)
{
    static int step;
    int part = 256;
    if (IsInDanger()) {
        const int half = BREATH_STEPS / 2;
        const int way = step < half ? half - step : step - half;
        part = DARKEST + (256 - DARKEST) * way / half;
        step = (step + 1) % BREATH_STEPS;
    } else {
        step = 0;
    }
    Platform_SetLight(Darken(GetColor(), part));
}
