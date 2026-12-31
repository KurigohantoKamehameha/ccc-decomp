#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/system_dialog.h"
#include "game/save_dialog_task.h"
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
#include "game/pad_buttons.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern const char s_csr_01[UNSIZED];
extern char s_cgr_01[UNSIZED], s_cgr_02[UNSIZED], s_csr_00[UNSIZED];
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
        void *layout = &over->dialog;
        PopupDialog_Update((SvtSelect *)layout);
        if (!PopupDialog_IsOpen((PopupDialog *)layout)) {
            if (!over->dialog.choice)
                over->step = 20;
            over->state = 0;
        }
        break;
    }
    }
    Mob_Update(over->mob);
    Mob_UpdateParts((MobLayout *)((*(REF(Mob) *)&over->mob)->layout), 0, 0, 0);
    if (over->step == 10) {
        Mob_Update(over->loadMob);
        Mob_UpdateParts((MobLayout *)((*(REF(Mob) *)&over->loadMob)->layout), 0, 0, 0);
    }
}

void GameOverMenu_UpdateLoad(GameOver *screen)
{
    switch (screen->loadStep) {
    case 0:
        screen->mob->flags &= ~1u;
        screen->loadMob->flags &= ~1u;
        Mob_Play((Mob *)(Addr)(((Mob *)screen->mob)), -1, 4, 0);
        Mob_Play((Mob *)(Addr)(((Mob *)screen->loadMob)), -1, 5, 0);
        screen->loadStep = 1;
        break;
    case 1:
        if (screen->mob->flags & MOB_ENDED) {
            SaveDialogTask_Request(g_SystemDialog->saveDialog, 1);
            screen->loadStep = 10;
        }
        break;
    case 10:
        if (SystemDialog_IsBusy(g_SystemDialog))
            break;
        screen->mob->flags &= ~1u;
        screen->loadMob->flags &= ~1u;
        Mob_Play((Mob *)(Addr)(((Mob *)screen->mob)), -1, 4, 1);
        Mob_Play((Mob *)(Addr)(((Mob *)screen->loadMob)), -1, 5, 1);
        screen->loadStep = 11;
        break;
    case 11:
        if (!(screen->mob->flags & MOB_ENDED))
            break;
        screen->loadMob->flags |= MOB_LOOPS;
        Mob_Play((Mob *)(Addr)(((Mob *)screen->loadMob)), -1, 3, 0);
        if (!SaveDialog_GetResult(&g_SystemDialog->saveDialog->dialog, 0)) {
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

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void GameOverMenu_UpdateMain(GameOver *gameOver)
{
    switch (gameOver->step) {
    case 0:
        Mob_Play(gameOver->mob, -1, 2, 0);
        if (!Sound_IsVoicePlaying(g_Sound, 0x2E)) {
            unsigned char resume = 0;
            Sound_PlayVoice(g_Sound, 0x2E, 0, resume, 0, 0x7F);
        }
        gameOver->step = 1;
        break;
    case 1:
        if (gameOver->mob->flags & MOB_ENDED) {
            int part = Mob_FindPart(gameOver->mob->layout, s_csr_01);
            if (part != -1)
                Mob_SetPartImage(gameOver->mob->layout, part, 0, -1);
            gameOver->mob->flags |= MOB_LOOPS;
            Mob_Play(gameOver->mob, -1, 0, 0);
            gameOver->loadMob->flags |= MOB_LOOPS;
            Mob_Play(gameOver->loadMob, -1, 3, 0);
            gameOver->step = 10;
        }
        break;
    case 10: {
        int moved = 0;
        int oldChoice = gameOver->choice;
        Pad *pad = &g_Pad;

#ifdef CCC_PORT
        MenuPointer_ReportList(gameOver, gameOver->choice, 2, gameOver->choice, 2);
#endif
        if (pad->Hit()) {
            switch (oldChoice) {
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
        } else if (Pad_IsMenuRepeat((PadRepeat *)pad, PAD_UP)) {
            if (--gameOver->choice < 0)
                gameOver->choice = 1;
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)pad, PAD_DOWN)) {
            if (++gameOver->choice >= 2)
                gameOver->choice = 0;
            moved = 1;
        }
        if (moved && gameOver->choice != oldChoice)
            Play(2, true);
        break;
    }
    case 20: {
        gameOver->step = 0x15;
        gameOver->mob->flags &= ~MOB_LOOPS;
        Mob_Play(gameOver->mob, -1, 1, 0);
        int length = Mob_GetLength(gameOver->mob);
        Sound_StopVoice(g_Sound, 0, length);
        break;
    }
    case 21:
        if (gameOver->mob->flags & MOB_ENDED)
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
    LayoutColor partColor;
    Vec3Copy pos;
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
        partColor = Mob_GetPartColor(gameOver->mob->layout, part);
        partColor.rgba[0] = 0xD;
        partColor.rgba[1] = 0x30;
        partColor.rgba[2] = 0x48;
        Mob_SetPartColor(gameOver->mob->layout, part, partColor);
    }
    Mob_Draw(gameOver->mob->layout, 0, 0, 0);
    if (gameOver->step == 10) {
        int part2 = Mob_FindPart(gameOver->mob->layout, s_csr_00);
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        Vec3Copy *result = &pos;
        if (part2 != -1)
            GetPos(gameOver->mob, result, part2);
        Mob_Draw(gameOver->loadMob->layout, pos.x, pos.y + gameOver->choice * 20, 0);
#ifdef CCC_PORT
        // The place is the upper left corner of the symbol, which is 16 wide and high.
        MenuPointer_ReportMark(pos.x + 8, pos.y + gameOver->choice * 20 + 8);
#endif
    }
    if (gameOver->state >= 1 && gameOver->state == 2)
        PopupDialog_Draw(&gameOver->dialog);
}
