#include "game/text_funcs.h"
#include "game/cha_data_funcs.h"
#include "game/chunk_funcs.h"
#include "game/dungeon_hud.h"
#include "game/dungeon_log_funcs.h"
#include "game/event_funcs.h"
#include "game/game_flags.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"

extern "C" {
extern char s_dungeon_log_fmt[];
}

void DungeonLog_Push(
    DungeonHud *hud, int speaker, const char *text, int voice, int time, int face, int unused, int unused2)
{
    int i = hud->logWrite;
    hud->logSpeakers[i] = speaker;
    hud->logFaces[i] = face;
    strcpy(hud->logText[i], text);
    i = hud->logWrite;
    hud->logVoices[i] = voice;
    hud->logTimes[i] = (time & voice) == -1 ? 90 : time;
    {
        int next = i + 1;
        hud->logCount++;
        hud->logWrite = next & 0x1F;
    }
}

int DungeonLog_Pop(DungeonHud *dungeonHud)
{
    int i;
    if (!dungeonHud->logCount)
        return 0;
    i = (dungeonHud->logWrite - dungeonHud->logCount) & 31;
    if (dungeonHud->logTimes[i] == -3 && Event_IsActive())
        return 0;
    if (dungeonHud->logSpeakers[i] == -1) {
        strcpy(dungeonHud->lines[dungeonHud->lineIndex], dungeonHud->logText[i]);
        dungeonHud->lineIndex = (dungeonHud->lineIndex + 1) & 1;
        dungeonHud->lineCount++;
        dungeonHud->lineCount = dungeonHud->lineCount < 4 ? dungeonHud->lineCount : 3;
    } else {
        dungeonHud->lineIndex = 0;
        dungeonHud->lineCount = 1;
        strcpy(dungeonHud->lines[0], dungeonHud->logText[i]);
    }
    dungeonHud->lineSpeaker = dungeonHud->logSpeakers[i];
    dungeonHud->lineFace = dungeonHud->logFaces[i];
    DungeonLog_SetCharaFace(dungeonHud, dungeonHud->lineSpeaker, dungeonHud->lineFace);
    dungeonHud->lineTime = dungeonHud->logTimes[i];
    dungeonHud->lineTimer = -1;
    dungeonHud->lineVoice = Save_SelectByPlayer(dungeonHud->logVoices[i]);
    dungeonHud->logCount--;
    return 1;
}

void DungeonLog_Clear(DungeonHud *dungeonHud)
{
    dungeonHud->logWrite = 0;
    dungeonHud->logLineTime = 0;
    dungeonHud->lineVisible = 0;
    dungeonHud->logCount = 0;
    dungeonHud->lineSpeaker = 0;
    dungeonHud->lineIndex = 0;
    dungeonHud->lineCount = 0;
    dungeonHud->lineTime = -1;
    dungeonHud->lineTimer = -1;
}

void DungeonLog_Draw(DungeonHud *dungeonHud)
{
    if ((((int)g_GameState.flags) & GAME_FIELD_ACTIVE) && dungeonHud->lineVisible) {
        int i, n;
        MobPart *part;
        Mob_Draw(dungeonHud->logMob->layout, 0.0f, 0.0f, 0);
        part = ((MobPart *)((MobLayout *)((Mob *)dungeonHud->logMob)->layout)->parts);
        part[3].frame = -1;
        part += 3;
        n = dungeonHud->lineSpeaker != -1 ? 1 : 2;
        for (i = 0; i < n; i++) {
            int j = i;
            if (dungeonHud->lineCount == 3)
                j = (dungeonHud->lineIndex - i) & 1;
            if (dungeonHud->lines[j][0]) {
                Text_Draw(part->mtx[12], part->mtx[13] + (float)(i * 17) + 8.0f, part->baseScaleX, part->baseScaleY,
                    0xF, 0x16, dungeonHud->lines[j], 0, part->color.word, part->blend, 0x200000,
                    dungeonHud->logMob->layout->layer, part->priority, 0, 0);
            }
        }
    }
}

typedef struct Log {
    char p0[0x164];
    char chunk[0x15F0 - 0x164];
    char msg[32][0x81];
    int ids[32];
    int f2690;
    int head;
    int f2698;
    int count;
} Log;

void DungeonLog_PushCharaMsg(DungeonHud *hud, int id, int unused)
{
    Log *log = (Log *)hud;
    sprintf(log->msg[log->head], s_dungeon_log_fmt, ChaData_Text0(id), Chunk_Find(log->chunk, 0));
    log->ids[log->head] = Skill_GetIcon(id);
    log->head++;
    log->count++;
    log->head &= 0x1F;
}

static inline void PlayVoice(int id, bool k)
{
    Sound_PlayVoice(g_Sound, id, 1, k, 0, 0x7F);
}

void DungeonLog_Update(DungeonHud *dungeonHud)
{
    switch (dungeonHud->lineVisible) {
    case 0:
        if (!DungeonLog_Pop(dungeonHud))
            break;
        if (dungeonHud->lineVoice != -1 && g_Save.config.voiceEnabled)
            PlayVoice(dungeonHud->lineVoice, 0);
        if (!g_Save.config.voiceEnabled && dungeonHud->lineTime < 0)
            dungeonHud->lineTimer = 90;
        Mob_Play(dungeonHud->logMob, -1, 4, 0);
        dungeonHud->lineVisible++;
    case 1:
        Mob_Update(dungeonHud->logMob);
        Mob_UpdateParts((MobLayout *)(((Mob *)dungeonHud->logMob)->layout), 0, 0, 0);
        if (dungeonHud->logMob->flags & MOB_ENDED) {
            dungeonHud->logLineTime = 0;
            dungeonHud->lineVisible++;
        }
        break;
    case 2: {
        bool waiting = false;
        int playing = Sound_GetAt3State(1);
        if (dungeonHud->lineTime == -3 || dungeonHud->lineTime == -2 || dungeonHud->lineTime == -1 ||
            dungeonHud->logLineTime >= dungeonHud->lineTime) {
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
            Mob_Play(dungeonHud->logMob, -1, 5, 0);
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
        Mob_Update(dungeonHud->logMob);
        Mob_UpdateParts((MobLayout *)(((Mob *)dungeonHud->logMob)->layout), 0, 0, 0);
        if (dungeonHud->logMob->flags & MOB_ENDED) {
            dungeonHud->lineVisible = 0;
            dungeonHud->lineIndex = 0;
            dungeonHud->lineCount = 0;
        }
        break;
    }
}

static inline void PickSakuraFace(int &s2, int &s1)
{
    s2 = 0x2D7;
    {
        int v = Var_Get(VAR_SAKURA_COSTUME);
        if (v == 1) {
            s1 = 1;
        } else if (v == 2 || v == 3) {
            s1 = 2;
        }
    }
}

#define COSTUME_FACES(first)                                                                                           \
    switch (g_Save.chosenServantCostume) {                                                                             \
    case 0:                                                                                                            \
        image = first;                                                                                                 \
        break;                                                                                                         \
    case 1:                                                                                                            \
        image = first + 1;                                                                                             \
        break;                                                                                                         \
    case 2:                                                                                                            \
        image = first + 2;                                                                                             \
        break;                                                                                                         \
    case 3:                                                                                                            \
        image = first + 3;                                                                                             \
        break;                                                                                                         \
    case 4:                                                                                                            \
        image = first + 4;                                                                                             \
        break;                                                                                                         \
    }

void DungeonLog_SetCharaFace(DungeonHud *dungeonHud, int charaId, int unused)
{
    int image = -1;
    int frame = 0;
    switch (charaId) {
    case 0x24:
        image = 0x2BC;
        break;
    case 0x26:
        image = 0x2BC;
        break;
    case 0x12:
        switch (g_Save.chosenServantCostume) {
        case 0:
            image = 0x2BD;
            break;
        case 1:
            image = 0x2BE;
            break;
        case 2:
            image = 0x2BF;
            break;
        case 3:
            image = 0x2C0;
            break;
        case 4:
            image = 0x2C1;
            break;
        }
        break;
    case 0x7:
        image = 0x2C2;
        break;
    case 0x1E:
        image = 0x2C3;
        break;
    case 0x14:
        switch (g_Save.chosenServantCostume) {
        case 0:
            image = 0x2C4;
            break;
        case 1:
            image = 0x2C5;
            break;
        case 2:
            image = 0x2C6;
            break;
        case 3:
            image = 0x2C7;
            break;
        case 4:
            image = 0x2C8;
            break;
        }
        break;
    case 0x9:
        image = 0x2C9;
        break;
    case 0x27:
        image = 0x2CA;
        break;
    case 0xB:
        image = 0x2CB;
        break;
    case 0x6:
        image = 0x2CC;
        break;
    case 0x23:
        image = 0x2CD;
        break;
    case 0x11:
        switch (g_Save.chosenServantCostume) {
        case 0:
            image = 0x2CE;
            break;
        case 1:
            image = 0x2CF;
            break;
        case 2:
            image = 0x2D0;
            break;
        case 3:
            image = 0x2D1;
            break;
        case 4:
            image = 0x2D2;
            break;
        }
        break;
    case 0x22:
        image = 0x2D3;
        break;
    case 0x3:
        image = 0x2D4;
        break;
    case 0x2:
        image = 0x2D5;
        if (Var_Get(VAR_RIN_COSTUME) == 1) {
            frame = 1;
        }
        break;
    case 0x18:
        image = 0x2D6;
        break;
    case 0x98:
        PickSakuraFace(image, frame);
        break;
    case 0x19:
        image = 0x2D8;
        break;
    case 0x4:
        image = 0x2D9;
        break;
    case 0x13:
        switch (g_Save.chosenServantCostume) {
        case 0:
            image = 0x2DA;
            break;
        case 1:
            image = 0x2DB;
            break;
        case 2:
            image = 0x2DC;
            break;
        case 3:
            image = 0x2DD;
            break;
        case 4:
            image = 0x2DE;
            break;
        }
        break;
    case 0xF:
        image = 0x2DF;
        break;
    }
    if (image != -1) {
        int packed = (image << 16) | frame;
        Mob_SetPartFrame(dungeonHud->logMob->layout, 1, packed >> 16);
        Mob_SetPartFrame(dungeonHud->logMob->layout, 2, packed >> 16);
        Mob_SetPartImage(dungeonHud->logMob->layout, 1, 0, packed);
        Mob_SetPartImage(dungeonHud->logMob->layout, 2, 0, packed);
    }
}

#undef COSTUME_FACES
