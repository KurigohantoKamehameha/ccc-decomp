#include "game/mob.h"
#include "game/dungeon_hud.h"
typedef struct Save { char pad00[0x44]; int f44; } Save;
extern "C" {
extern Save g_Save;
extern void *g_Sound;
int DungeonLog_Pop(DungeonHud *);
void Sound_PlayVoice(void *, int, int, int, int, int);
void Mob_Play(Mob *, int, int, int);
void Mob_Update(Mob *);
void Mob_UpdateParts(void *, int, int, int);
int func_088160E0(int);
int Sound_IsChannelStarted(void *, int);
}
static inline void PlayVoice(int id, bool k)
{
    Sound_PlayVoice(g_Sound, id, 1, k, 0, 0x7F);
}
extern "C" void DungeonLog_Update(DungeonHud *s)
{
    switch (s->f13A4) {
    case 0:
        if (!DungeonLog_Pop(s)) break;
        if (s->f13B8 != -1 && g_Save.f44) PlayVoice(s->f13B8, 0);
        if (!g_Save.f44 && s->f139C < 0) s->f13A0 = 90;
        Mob_Play(((Mob *)s->mob), -1, 4, 0);
        s->f13A4++;
    case 1:
        Mob_Update(((Mob *)s->mob));
        Mob_UpdateParts(((Mob *)s->mob)->layout, 0, 0, 0);
        if (((Mob *)s->mob)->flags & 2) {
            s->f1394 = 0;
            s->f13A4++;
        }
        break;
    case 2: {
        bool waiting = false;
        int playing = func_088160E0(1);
        if (s->f139C == -3 || s->f139C == -2 || s->f139C == -1 || s->f1394 >= s->f139C) {
            if (s->f13A0 == -1) {
                if (s->f139C == -1 && Sound_IsChannelStarted(g_Sound, 1)) break;
                if (s->f139C == -2 && (playing || Sound_IsChannelStarted(g_Sound, 1))) break;
                if (s->f139C == -3 && (playing || Sound_IsChannelStarted(g_Sound, 1))) break;
                if (s->f139C == -2) {
                    s->f1394 = 0;
                    s->f139C = 15;
                    break;
                }
            } else if (s->f13A0) {
                s->f13A0--;
                if (s->f139C == -2 || s->f139C == -3) break;
                waiting = true;
            }
            if (DungeonLog_Pop(s)) {
                s->f1394 = 0;
                if (s->f13B8 != -1 && g_Save.f44) PlayVoice(s->f13B8, 0);
                if (!g_Save.f44 && s->f139C < 0) s->f13A0 = 90;
                break;
            }
            int held = 1;
            if (waiting == held) break;
            if (playing) break;
            Mob_Play(((Mob *)s->mob), -1, 5, 0);
            s->f13A4++;
        } else {
            int done = 0;
            if (s->f13B8 != -1) {
                switch (playing) {
                case 0:
                    if (Sound_IsChannelStarted(g_Sound, 1)) break;
                case 3:
                    done = 1;
                    break;
                }
            } else {
                done = 1;
            }
            if (done) s->f1394++;
        }
        break;
    }
    case 3:
        Mob_Update(((Mob *)s->mob));
        Mob_UpdateParts(((Mob *)s->mob)->layout, 0, 0, 0);
        if (((Mob *)s->mob)->flags & 2) {
            s->f13A4 = 0;
            s->f13B0 = 0;
            s->f13B4 = 0;
        }
        break;
    }
}
