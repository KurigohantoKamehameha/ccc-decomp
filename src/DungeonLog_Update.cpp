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

extern "C" void DungeonLog_Update(DungeonHud *dungeonHud)
{
    switch (dungeonHud->lineVisible) {
    case 0:
        if (!DungeonLog_Pop(dungeonHud))
            break;
        if (dungeonHud->lineVoice != -1 && g_Save.config.voiceEnabled)
            PlayVoice(dungeonHud->lineVoice, 0);
        if (!g_Save.config.voiceEnabled && dungeonHud->lineTime < 0)
            dungeonHud->lineTimer = 90;
        Mob_Play(((Mob *)dungeonHud->logMob), -1, 4, 0);
        dungeonHud->lineVisible++;
    case 1:
        Mob_Update(((Mob *)dungeonHud->logMob));
        Mob_UpdateParts(((Mob *)dungeonHud->logMob)->layout, 0, 0, 0);
        if (((Mob *)dungeonHud->logMob)->flags & 2) {
            dungeonHud->logLineTime = 0;
            dungeonHud->lineVisible++;
        }
        break;
    case 2: {
        bool waiting = false;
        int playing = Sound_GetAt3State(1);
        if (dungeonHud->lineTime == -3 || dungeonHud->lineTime == -2 || dungeonHud->lineTime == -1 || dungeonHud->logLineTime >= dungeonHud->lineTime) {
            if (dungeonHud->lineTimer == -1) {
                if (dungeonHud->lineTime == -1 && Sound_IsChannelStarted(g_Sound, 1))
                    break;
                if (dungeonHud->lineTime == -2 && (playing || Sound_IsChannelStarted(g_Sound, 1)))
                    break;
                if (dungeonHud->lineTime == -3 && (playing || Sound_IsChannelStarted(g_Sound, 1)))
                    break;
                if (dungeonHud->lineTime == -2) {
                    dungeonHud->logLineTime = 0;
                    dungeonHud->lineTime = 15;
                    break;
                }
            } else if (dungeonHud->lineTimer) {
                dungeonHud->lineTimer--;
                if (dungeonHud->lineTime == -2 || dungeonHud->lineTime == -3)
                    break;
                waiting = true;
            }
            if (DungeonLog_Pop(dungeonHud)) {
                dungeonHud->logLineTime = 0;
                if (dungeonHud->lineVoice != -1 && g_Save.config.voiceEnabled)
                    PlayVoice(dungeonHud->lineVoice, 0);
                if (!g_Save.config.voiceEnabled && dungeonHud->lineTime < 0)
                    dungeonHud->lineTimer = 90;
                break;
            }
            int held = 1;
            if (waiting == held)
                break;
            if (playing)
                break;
            Mob_Play(((Mob *)dungeonHud->logMob), -1, 5, 0);
            dungeonHud->lineVisible++;
        } else {
            int done = 0;
            if (dungeonHud->lineVoice != -1) {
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
                dungeonHud->logLineTime++;
        }
        break;
    }
    case 3:
        Mob_Update(((Mob *)dungeonHud->logMob));
        Mob_UpdateParts(((Mob *)dungeonHud->logMob)->layout, 0, 0, 0);
        if (((Mob *)dungeonHud->logMob)->flags & 2) {
            dungeonHud->lineVisible = 0;
            dungeonHud->lineIndex = 0;
            dungeonHud->lineCount = 0;
        }
        break;
    }
}
