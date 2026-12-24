#include "game/mob.h"
#include "game/game_over.h"

struct Pad {
    int f[21];
    int pressed9;

    bool Hit() const { return pressed9 == 0; }
};

extern "C" {
extern Pad g_Pad;
extern void *g_Sound;
extern int g_GameOverResult;
extern const char s_csr_01[1];
void Mob_Play(Mob *, int, int, int);
int Sound_IsVoicePlaying(void *, int);
int Sound_PlayVoice(void *, int, int, unsigned char, int, int);
int Mob_FindPart(void *, const char *);
void Mob_SetPartImage(void *, int, int, int);
void Sound_PlaySeIndex(void *, int, bool, int, int, int);
const char *Chunk_Find(void *, int);
void PopupDialog_SetText(void *, const char *, int);
void PopupDialog_SetMode(void *, int);
void PopupDialog_Update(void *);
bool Pad_IsMenuRepeat(Pad *, int);
int Mob_GetLength(Mob *);
void Sound_StopVoice(void *, int, int);
}

inline void Voice(int id, bool lp)
{
    Sound_PlayVoice(g_Sound, id, 0, lp, 0, 0x7F);
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void Start(Mob *m, int k)
{
    m->flags |= 1;
    Mob_Play(m, -1, k, 0);
}

extern "C" void GameOverMenu_UpdateMain(GameOver *gameOver)
{
    switch (gameOver->step) {
    case 0:
        Mob_Play(gameOver->mob, -1, 2, 0);
        if (!Sound_IsVoicePlaying(g_Sound, 0x2E)) {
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
                PopupDialog_SetText(&gameOver->dialog, Chunk_Find(&gameOver->text, 0), 0);
                PopupDialog_SetMode(&gameOver->dialog, 4);
                gameOver->state = 2;
                PopupDialog_Update(&gameOver->dialog);
                Play(3, false);
                g_GameOverResult = gameOver->choice;
                break;
            }
        } else if (Pad_IsMenuRepeat(pad, 2)) {
            if (--gameOver->choice < 0)
                gameOver->choice = 1;
            ch = 1;
        } else if (Pad_IsMenuRepeat(pad, 4)) {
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
        Sound_StopVoice(g_Sound, 0, n);
        break;
    case 21:
        if (gameOver->mob->flags & 2)
            gameOver->flags |= 1;
        break;
    }
}
