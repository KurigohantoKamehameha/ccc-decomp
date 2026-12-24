#include "game/rng.h"
#include "game/title_screen.h"

struct Ent {
    int id, start, end;
    unsigned char stop;
    int f10;
};

struct S {
    char p[0x48];
    int state, step;
    char q[8];
    int idleTimer, bgm;
    Mob *mob, *menuMob;
    char r[0xC];
    Effect *effects[6];
    char t[0x1C];
    int blinkFrame, effectFrame;
};

extern "C" {
extern const Ent g_TitleEffects[6];
void Title_UpdateMenu(S *);
void Title_UpdateLoadSave(S *);
void Title_CheckInstall(S *);
Effect *EffectSystem_Create(int, bool);
void Effect_RequestEnd(Effect *);
void Effect_Delete(Effect *);
void Mob_Update(Mob *);
void Mob_UpdateParts(void *, int, int, int);
void Title_DrawPressStart(S *);
}

extern "C" void Title_Update(void *titleArg)
{
    S *title = (S *)titleArg;
    switch (title->state) {
    case 0:
        Title_UpdateMenu(title);
        break;
    case 1:
        Title_UpdateLoadSave(title);
        break;
    case 2:
        Title_CheckInstall(title);
        break;
    }
    if (title->state == 0) {
        if (title->effectFrame == 0)
            EffectSystem_Create(0x203234E, 1);
        for (unsigned int i = 0; i < 6; i++) {
            if (title->effectFrame == g_TitleEffects[i].start && !title->effects[i]) {
                title->effects[i] = EffectSystem_Create(g_TitleEffects[i].id, 1);
                if (i == 5)
                    title->effects[i]->flags |= 0x4000;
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
    Mob_UpdateParts(title->mob->layout, 0, 0, 0);
    if (!(title->state == 1 || title->state == 2)) {
        Mob_Update(title->menuMob);
        Mob_UpdateParts(title->menuMob->layout, 0, 0, 0);
        Title_DrawPressStart(title);
    }
    if (++title->blinkFrame == 0x28)
        title->blinkFrame = 0;
    if (title->menuMob && (title->menuMob->flags & 0x40))
        title->effectFrame = 0;
}
