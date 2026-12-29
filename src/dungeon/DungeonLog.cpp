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
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);
extern char D_089BBD50[];
}

void DungeonLog_Push(DungeonHud *dungeonHud, int p1, const char *p2, int z3, int a4, int p5, int arg6, int arg7)
{
    int idx = dungeonHud->logWrite;
    dungeonHud->logSpeakers[idx] = p1;
    dungeonHud->logFaces[idx] = p5;
    strcpy(dungeonHud->logText[idx], p2);
    idx = dungeonHud->logWrite;
    dungeonHud->logVoices[idx] = z3;
    dungeonHud->logTimes[idx] = ((a4 & z3) == -1) ? 0x5A : a4;
    {
        int next = idx + 1;
        dungeonHud->logCount++;
        dungeonHud->logWrite = next & 0x1F;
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
        Mob_Draw((Script *)((MobLayout *)((Mob *)dungeonHud->logMob)->layout), 0.0f, 0.0f, 0);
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
                    0xF, 0x16, (const char *)dungeonHud->lines[j], 0, part->color.word, part->blend, 0x200000,
                    ((MobLayout *)((Mob *)dungeonHud->logMob)->layout)->layer, part->priority, 0, 0);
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

void DungeonLog_PushCharaMsg(void *lArg, int id, int arg2)
{
    Log *l = (Log *)lArg;
    sprintf(l->msg[l->head], D_089BBD50, ChaData_Text0(id), Chunk_Find((int *)l->chunk, 0));
    l->ids[l->head] = Skill_GetIcon(id);
    l->head++;
    l->count++;
    l->head &= 0x1F;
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
        Mob_Play(((Mob *)dungeonHud->logMob), -1, 4, 0);
        dungeonHud->lineVisible++;
    case 1:
        Mob_Update(((Mob *)dungeonHud->logMob));
        Mob_UpdateParts((MobLayout *)(((Mob *)dungeonHud->logMob)->layout), 0, 0, 0);
        if (((Mob *)dungeonHud->logMob)->flags & 2) {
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
        Mob_UpdateParts((MobLayout *)(((Mob *)dungeonHud->logMob)->layout), 0, 0, 0);
        if (((Mob *)dungeonHud->logMob)->flags & 2) {
            dungeonHud->lineVisible = 0;
            dungeonHud->lineIndex = 0;
            dungeonHud->lineCount = 0;
        }
        break;
    }
}

void DungeonLog_SetCharaFace(DungeonHud *dungeonHud, int a1, int arg2)
{
    int s2 = -1;
    int s1 = 0;
    switch (a1) {
    case 0x24:
        s2 = 0x2BC;
        break;
    case 0x26:
        s2 = 0x2BC;
        break;
    case 0x12:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2BD;
            break;
        case 1:
            s2 = 0x2BE;
            break;
        case 2:
            s2 = 0x2BF;
            break;
        case 3:
            s2 = 0x2C0;
            break;
        case 4:
            s2 = 0x2C1;
            break;
        }
        break;
    case 0x7:
        s2 = 0x2C2;
        break;
    case 0x1E:
        s2 = 0x2C3;
        break;
    case 0x14:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2C4;
            break;
        case 1:
            s2 = 0x2C5;
            break;
        case 2:
            s2 = 0x2C6;
            break;
        case 3:
            s2 = 0x2C7;
            break;
        case 4:
            s2 = 0x2C8;
            break;
        }
        break;
    case 0x9:
        s2 = 0x2C9;
        break;
    case 0x27:
        s2 = 0x2CA;
        break;
    case 0xB:
        s2 = 0x2CB;
        break;
    case 0x6:
        s2 = 0x2CC;
        break;
    case 0x23:
        s2 = 0x2CD;
        break;
    case 0x11:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2CE;
            break;
        case 1:
            s2 = 0x2CF;
            break;
        case 2:
            s2 = 0x2D0;
            break;
        case 3:
            s2 = 0x2D1;
            break;
        case 4:
            s2 = 0x2D2;
            break;
        }
        break;
    case 0x22:
        s2 = 0x2D3;
        break;
    case 0x3:
        s2 = 0x2D4;
        break;
    case 0x2:
        s2 = 0x2D5;
        if (Var_Get(VAR_RIN_COSTUME) == 1) {
            s1 = 1;
        }
        break;
    case 0x18:
        s2 = 0x2D6;
        break;
    case 0x98:
        s2 = 0x2D7;
        {
            int v = Var_Get(VAR_SAKURA_COSTUME);
            if (v == 1) {
                s1 = 1;
            } else if (v == 2 || v == 3) {
                s1 = 2;
            }
        }
        break;
    case 0x19:
        s2 = 0x2D8;
        break;
    case 0x4:
        s2 = 0x2D9;
        break;
    case 0x13:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2DA;
            break;
        case 1:
            s2 = 0x2DB;
            break;
        case 2:
            s2 = 0x2DC;
            break;
        case 3:
            s2 = 0x2DD;
            break;
        case 4:
            s2 = 0x2DE;
            break;
        }
        break;
    case 0xF:
        s2 = 0x2DF;
        break;
    }
    if (s2 != -1) {
        int packed = (s2 << 16) | s1;
        Mob_SetPartFrame(((struct Mob *)dungeonHud->logMob)->layout, 1, packed >> 16);
        Mob_SetPartFrame(((struct Mob *)dungeonHud->logMob)->layout, 2, packed >> 16);
        Mob_SetPartImage(((struct Mob *)dungeonHud->logMob)->layout, 1, 0, packed);
        Mob_SetPartImage(((struct Mob *)dungeonHud->logMob)->layout, 2, 0, packed);
    }
}
