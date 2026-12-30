#include "game/mob.h"
#include "game/effect.h"
#include "game/rng.h"
#include "game/title_screen.h"
#include "game/title_funcs.h"
#include "game/effect_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

struct Ent {
    int id, start, end;
    unsigned char stop;
    int f10;
};

extern "C" {
extern const Ent g_TitleEffects[6];
Effect *EffectSystem_Create(int, bool);
}

void Title_Update(void *titleArg)
{
    Title *title = (Title *)titleArg;
    switch (title->state) {
    case 0:
        Title_UpdateMenu(title);
        break;
    case 1:
        Title_UpdateLoadSave((Title *)title);
        break;
    case 2:
        Title_CheckInstall((Title *)title);
        break;
    }
    if (title->state == 0) {
        if (title->effectFrame == 0)
            EffectSystem_Create(0x203234E, 1);
        for (unsigned int i = 0; i < 6; i++) {
            if (title->effectFrame == g_TitleEffects[i].start && !title->effects[i]) {
                title->effects[i] = EffectSystem_Create(g_TitleEffects[i].id, 1);
                if (i == 5)
                    title->effects[i]->flags |= EFFECT_DRAWN_BACK;
                break;
            }
        }
        for (unsigned int i = 0; i < 6; i++) {
            if (title->effectFrame == g_TitleEffects[i].end && title->effects[i]) {
                if (g_TitleEffects[i].stop) {
                    Effect_RequestEnd(title->effects[i]);
                    title->effects[i] = 0;
                } else {
                    Effect_Delete(title->effects[i]);
                    title->effects[i] = 0;
                }
            }
        }
        title->effectFrame++;
    }
    if (title->step != 0x32 && title->idleTimer && --title->idleTimer == 0) {
        Rng g;
        title->idleTimer = g.Next() % 150 + 250;
    }
    Mob_Update(title->mob);
    Mob_UpdateParts((MobLayout *)title->mob->layout, 0, 0, 0);
    if (!(title->state == 1 || title->state == 2)) {
        Mob_Update(title->menuMob);
        Mob_UpdateParts((MobLayout *)title->menuMob->layout, 0, 0, 0);
        Title_DrawPressStart((Title *)title);
    }
    if (++title->blinkFrame == 0x28)
        title->blinkFrame = 0;
    if (title->menuMob && (title->menuMob->flags & MOB_JUST_LOOPED))
        title->effectFrame = 0;
}
