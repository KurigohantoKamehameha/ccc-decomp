#include "game/save.h"

#include "game/layout.h"
#include "game/sg.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"
#include "game/chara_ids.h"

extern "C" {

Layout *Sg_GetEntryLayout(Sg *screen, int kind)
{
    if (!((int *)&g_SgFiles)[2])
        return 0;
    if (kind == 6) {
        switch (g_Save.chosenServantId) {
        case CHARA_SABER: {
            Layout *base = ((Layout *)&screen->items);
            return base + 8;
        }
        case CHARA_ARCHER: {
            Layout *base = ((Layout *)&screen->items);
            return base + 9;
        }
        case CHARA_CASTER: {
            Layout *base = ((Layout *)&screen->items);
            return base + 10;
        }
        case CHARA_GILGAMESH: {
            Layout *base = ((Layout *)&screen->items);
            return base + 11;
        }
        }
    } else {
        switch (kind) {
        case 0: {
            Layout *base = ((Layout *)&screen->items);
            return base + 0;
        }
        case 1: {
            Layout *base = ((Layout *)&screen->items);
            return base + 1;
        }
        case 2: {
            Layout *base = ((Layout *)&screen->items);
            return base + 2;
        }
        case 3: {
            Layout *base = ((Layout *)&screen->items);
            return base + 3;
        }
        case 4: {
            Layout *base = ((Layout *)&screen->items);
            return base + 4;
        }
        case 5: {
            Layout *base = ((Layout *)&screen->items);
            return base + 5;
        }
        case 7: {
            Layout *base = ((Layout *)&screen->items);
            return base + 6;
        }
        case 8: {
            Layout *base = ((Layout *)&screen->items);
            return base + 7;
        }
        }
    }
    return 0;
}
}
