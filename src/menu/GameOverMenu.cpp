#include "game/chunk_funcs.h"
#include "game/game_over.h"
#include "game/game_over_globals.h"
#include "game/game_over_menu_funcs.h"
#include "game/layout_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pad_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/vec_copy.h"

extern "C" {
extern const char s_csr_01[1];
extern char s_cgr_01[1], s_cgr_02[1], s_csr_00[1];
}

void GameOverMenu_Update(GameOver *over)
{
    switch (over->state) {
    case 0:
        GameOverMenu_UpdateMain(over);
        break;
    case 1:
        GameOverMenu_UpdateLoad(over);
        break;
    case 2: {
        void *layout = ((char *)&over->dialog);
        PopupDialog_Update((SvtSelect *)layout);
        if (!PopupDialog_IsOpen((PopupDialog *)layout)) {
            if (!over->dialog.choice)
                over->step = 20;
            over->state = 0;
        }
        break;
    }
    }
    Mob_Update((Mob *)(*(Mob **)&over->mob));
    Mob_UpdateParts((MobLayout *)((*(Mob **)&over->mob)->layout), 0, 0, 0);
    if (over->step == 10) {
        Mob_Update((Mob *)(*(Mob **)&over->loadMob));
        Mob_UpdateParts((MobLayout *)((*(Mob **)&over->loadMob)->layout), 0, 0, 0);
    }
}

struct SaveMenu {
    char pad0[0x48];
    SaveDialogTask *slot;
};

void GameOverMenu_UpdateLoad(GameOver *screen)
{
    switch (screen->loadStep) {
    case 0:
        ((Mob *)screen->mob)->flags &= ~1u;
        ((Mob *)screen->loadMob)->flags &= ~1u;
        Mob_Play((Mob *)(int)(((Mob *)screen->mob)), -1, 4, 0);
        Mob_Play((Mob *)(int)(((Mob *)screen->loadMob)), -1, 5, 0);
        screen->loadStep = 1;
        break;
    case 1:
        if (((Mob *)screen->mob)->flags & 2) {
            SaveDialogTask_Request((SaveDialogTask *)((SaveMenu *)g_SystemDialog)->slot, 1);
            screen->loadStep = 10;
        }
        break;
    case 10:
        if (SystemDialog_IsBusy((SystemDialog *)((SaveMenu *)g_SystemDialog)))
            break;
        ((Mob *)screen->mob)->flags &= ~1u;
        ((Mob *)screen->loadMob)->flags &= ~1u;
        Mob_Play((Mob *)(int)(((Mob *)screen->mob)), -1, 4, 1);
        Mob_Play((Mob *)(int)(((Mob *)screen->loadMob)), -1, 5, 1);
        screen->loadStep = 11;
        break;
    case 11:
        if (!(((Mob *)screen->mob)->flags & 2))
            break;
        ((Mob *)screen->loadMob)->flags |= 1;
        Mob_Play((Mob *)(int)(((Mob *)screen->loadMob)), -1, 3, 0);
        if (!SaveDialog_GetResult((SaveDialog *)(char *)&((SaveMenu *)g_SystemDialog)->slot->dialog, 0)) {
            Save_LoadFromDialog();
            screen->step = 20;
        }
        screen->state = 0;
        break;
    }
}

struct Pad {
    int f[21];
    int pressed9;

    bool Hit() const { return pressed9 == 0; }
};

extern "C" {
extern Pad g_Pad;
}

inline void Voice(int id, bool lp)
{
    Sound_PlayVoice(g_Sound, id, 0, lp, 0, 0x7F);
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void Start(Mob *mob, int k)
{
    mob->flags |= 1;
    Mob_Play(mob, -1, k, 0);
}

void GameOverMenu_UpdateMain(GameOver *gameOver)
{
    switch (gameOver->step) {
    case 0:
        Mob_Play(gameOver->mob, -1, 2, 0);
        if (!Sound_IsVoicePlaying((Sound *)g_Sound, 0x2E)) {
            unsigned char z = 0;
            Sound_PlayVoice(g_Sound, 0x2E, 0, z, 0, 0x7F);
        }
        gameOver->step = 1;
        break;
    case 1:
        if (gameOver->mob->flags & 2) {
            int p = Mob_FindPart(gameOver->mob->layout, s_csr_01);
            if (p != -1)
                Mob_SetPartImage(gameOver->mob->layout, p, 0, -1);
            gameOver->mob->flags |= 1;
            Mob_Play(gameOver->mob, -1, 0, 0);
            gameOver->loadMob->flags |= 1;
            Mob_Play(gameOver->loadMob, -1, 3, 0);
            gameOver->step = 10;
        }
        break;
    case 10: {
        int ch = 0;
        int old = gameOver->choice;
        Pad *pad = &g_Pad;

        if (pad->Hit()) {
            switch (old) {
            case 0:
                gameOver->loadStep = 0;
                gameOver->state = 1;
                Play(3, false);
                g_GameOverResult = gameOver->choice;
                break;
            case 1:
                PopupDialog_SetText(&gameOver->dialog, (const char *)Chunk_Find(&gameOver->text, 0), 0);
                PopupDialog_SetMode(&gameOver->dialog, 4);
                gameOver->state = 2;
                PopupDialog_Update((SvtSelect *)&gameOver->dialog);
                Play(3, false);
                g_GameOverResult = gameOver->choice;
                break;
            }
        } else if (Pad_IsMenuRepeat((PadRepeat *)pad, 2)) {
            if (--gameOver->choice < 0)
                gameOver->choice = 1;
            ch = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)pad, 4)) {
            if (++gameOver->choice >= 2)
                gameOver->choice = 0;
            ch = 1;
        }
        if (ch && gameOver->choice != old)
            Play(2, true);
        break;
    }
    case 20:
        gameOver->step = 0x15;
        gameOver->mob->flags &= ~1;
        Mob_Play(gameOver->mob, -1, 1, 0);
        int n = Mob_GetLength(gameOver->mob);
        Sound_StopVoice((Sound *)g_Sound, 0, n);
        break;
    case 21:
        if (gameOver->mob->flags & 2)
            gameOver->flags |= 1;
        break;
    }
}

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
