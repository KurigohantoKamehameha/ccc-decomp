#include "game/mob.h"
#include "game/dungeon_hud.h"
#include "game/save.h"
extern "C" {
extern void *g_Sound;
int DungeonLog_Pop(DungeonHud *);
void Sound_PlayVoice(void *, int, int, int, int, int);
void Mob_Play(Mob *, int, int, int);
void Mob_Update(Mob *);
void Mob_UpdateParts(void *, int, int, int);
int Sound_GetAt3State(int);
int Sound_IsChannelStarted(void *, int);
}

static inline void PlayVoice(int id, bool k)
{
    Sound_PlayVoice(g_Sound, id, 1, k, 0, 0x7F);
}

extern "C" void DungeonLog_Update(DungeonHud *s)
{
    switch (s->lineVisible) {
    case 0:
        if (!DungeonLog_Pop(s))
            break;
        if (s->lineVoice != -1 && g_Save.config.voiceEnabled)
            PlayVoice(s->lineVoice, 0);
        if (!g_Save.config.voiceEnabled && s->lineTime < 0)
            s->lineTimer = 90;
        Mob_Play(((Mob *)s->logMob), -1, 4, 0);
        s->lineVisible++;
    case 1:
        Mob_Update(((Mob *)s->logMob));
        Mob_UpdateParts(((Mob *)s->logMob)->layout, 0, 0, 0);
        if (((Mob *)s->logMob)->flags & 2) {
            s->logLineTime = 0;
            s->lineVisible++;
        }
        break;
    case 2: {
        bool waiting = false;
        int playing = Sound_GetAt3State(1);
        if (s->lineTime == -3 || s->lineTime == -2 || s->lineTime == -1 || s->logLineTime >= s->lineTime) {
            if (s->lineTimer == -1) {
                if (s->lineTime == -1 && Sound_IsChannelStarted(g_Sound, 1))
                    break;
                if (s->lineTime == -2 && (playing || Sound_IsChannelStarted(g_Sound, 1)))
                    break;
                if (s->lineTime == -3 && (playing || Sound_IsChannelStarted(g_Sound, 1)))
                    break;
                if (s->lineTime == -2) {
                    s->logLineTime = 0;
                    s->lineTime = 15;
                    break;
                }
            } else if (s->lineTimer) {
                s->lineTimer--;
                if (s->lineTime == -2 || s->lineTime == -3)
                    break;
                waiting = true;
            }
            if (DungeonLog_Pop(s)) {
                s->logLineTime = 0;
                if (s->lineVoice != -1 && g_Save.config.voiceEnabled)
                    PlayVoice(s->lineVoice, 0);
                if (!g_Save.config.voiceEnabled && s->lineTime < 0)
                    s->lineTimer = 90;
                break;
            }
            int held = 1;
            if (waiting == held)
                break;
            if (playing)
                break;
            Mob_Play(((Mob *)s->logMob), -1, 5, 0);
            s->lineVisible++;
        } else {
            int done = 0;
            if (s->lineVoice != -1) {
                switch (playing) {
                case 0:
                    if (Sound_IsChannelStarted(g_Sound, 1))
                        break;
                case 3:
                    done = 1;
                    break;
                }
            } else {
                done = 1;
            }
            if (done)
                s->logLineTime++;
        }
        break;
    }
    case 3:
        Mob_Update(((Mob *)s->logMob));
        Mob_UpdateParts(((Mob *)s->logMob)->layout, 0, 0, 0);
        if (((Mob *)s->logMob)->flags & 2) {
            s->lineVisible = 0;
            s->lineIndex = 0;
            s->lineCount = 0;
        }
        break;
    }
}
