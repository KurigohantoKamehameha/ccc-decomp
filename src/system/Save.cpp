#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit.h"
#include "game/binder_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_entry_globals.h"
#include "game/chara_param_funcs.h"
#include "game/config_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/inventory_funcs.h"
#include "game/level_funcs.h"
#include "game/libc_funcs.h"
#include "game/master_param_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/play_time_funcs.h"
#include "game/save_config_funcs.h"
#include "game/save_funcs.h"
#include "game/save_globals.h"
#include "game/servant_param_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_vars.h"
#include "game/system_dialog_globals.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/actor_kinds.h"
#ifdef CCC_PORT
#include "quick_save.h"
#endif

extern "C" {
extern int g_SnapshotMasterParams;
extern int g_SnapshotAbilities;
extern int g_SnapshotSkills;
extern int g_Flags[256];
extern int g_Vars[256];
extern const int g_NewGamePlusFlags[258];
extern const unsigned long long g_PlayTimeStep;
extern const unsigned long long g_PlayTimeMax;
extern char g_DefaultFamilyName[UNSIZED];
extern char g_DefaultGivenName[UNSIZED];
extern char D_089A7AF8[UNSIZED];
}

void Save_SetPlayer(int profile)
{
    if (profile == -1) {
        g_Save.playerId = 13;
    } else {
        g_Save.playerId = profile != 0;
    }
    Var_Set(VAR_PLAYER_ID, g_Save.playerId);
    if (g_Save.playerId == 0) {
        Inventory_SetCount(0x1D, 0, 1);
        Inventory_SetCount(0x1E, 0, 0);
    } else if (g_Save.playerId == 1) {
        Inventory_SetCount(0x1D, 0, 0);
        Inventory_SetCount(0x1E, 0, 1);
    }
    int chosenProfile = 0;
    if (profile != -1) {
        chosenProfile = profile;
    }
    g_Save.playerProfile = chosenProfile;
    Addr paramIndex = CharaParam_FindIndex(g_Save.playerId);
    MasterParam_Copy((MasterParam *)&g_Save.masterId, paramIndex);
    if (g_Save.equip0Category != -1) {
        Inventory_SetCount(g_Save.equip0Category, g_Save.equip0Id, 1);
    }
    if (g_Save.equip1Category != -1) {
        Inventory_SetCount(g_Save.equip1Category, g_Save.equip1Id, 1);
    }
    g_Save.nextExp = Level_GetNextExp(1);
}

void Save_SetServant(int id)
{
    Save *save = &g_Save;
    save->servantId = id;
    save->chosenServantId = id;
    void *paramIndex = (void *)CharaParam_FindIndex(id);
    ServantParam_Copy((ServantParam *)save->servantParam, (UAddr)paramIndex, save->servantLevel);
    Save_RecalcParams(save->servantLevel);
    Save_FillServantHpMp();
}

void Save_SnapshotParams(void)
{
    g_Save.newParamPoints = 0;
    memcpy(&g_SnapshotMasterParams, &g_Save.masterId, 0x16);
    memcpy(&g_SnapshotServantParam, g_Save.servantParam, 0x6C);
    memcpy(&g_SnapshotAbilities, g_Save.padB0, 0x14);
    if (1) {
        ServantSkill_List(&g_SnapshotSkills, 0);
    }
}

int Save_SelectByPlayer(int id)
{
    if (id == -1)
        return -1;
    if (g_Save.playerProfile == 1 && ((id >> 16) & 0xFFFF))
        return (id >> 16) & 0xFFFF;
    return id & 0xFFFF;
}

void Save_SetObjective(int objective)
{
    g_Save.objective = objective;
}

void Save_Reset(void)
{
    int defaultId;
    memset(&g_Save, 0, 0x67410);
    Config_SetDefaults();
    g_Save.f7C = 1;
    g_Save.f6C = -1;
    g_Save.playerId = -1;
    g_Save.servantId = -1;
    g_Save.costumePart0 = 1;
    g_Save.costumePart1 = 1;
    g_Save.costumePart2 = 1;
    g_Save.glassColor = 0;
    g_Save.legColor = 0;
    g_Save.accessoryFlags = 0;
    g_Save.accessoryFlags2 = 0;
    defaultId = 1;
    g_Save.totalExp = 0;
    g_Save.nextExp = Level_GetNextExp(1);
    g_Save.playerId = defaultId;
    g_Save.playerOutfit = defaultId;
    g_Save.servantId = CHARA_SABER;
    g_Save.servantCostume = defaultId;
    g_Save.chosenServantId = CHARA_SABER;
    g_Save.chosenServantCostume = defaultId;
    Var_Set(VAR_PLAYER_OUTFIT, defaultId);
    Var_Set(VAR_SERVANT_COSTUME, g_Save.servantCostume);
    Var_Set(VAR_SERVANT_ID, defaultId = g_Save.servantId);
}

void Save_SetDifficulty(int difficulty)
{
    if (difficulty < 0) {
        return;
    }
    if ((difficulty < 3) == 0) {
        return;
    }
    g_Save.config.difficulty = difficulty;
}

int Save_GetDifficulty(void)
{
    return g_Save.config.difficulty;
}

inline void SetA(void *s, int v)
{
    Sound_SetBgmLevel((Sound *)s, v);
}

inline void SetB(void *s, unsigned char v)
{
    Sound_SetVoiceLevel((Sound *)s, v);
}

void Save_ApplyLoaded(void)
{
    g_GameState.flags = 0;
    if (g_Save.startFlags & SAVE_START_NEW_GAME_PLUS) {
        g_Save.startFlags &= ~SAVE_START_NEW_GAME_PLUS;
        Save_StartNewGamePlus();
        g_GameState.nextArea = 0x47;
    } else if (SAVE_START_AT_AREA & g_Save.startFlags) {
        g_GameState.nextArea = g_Save.resumeArea;
        g_GameState.entryPoint = g_Save.resumeEntryPoint;
    } else
        g_GameState.nextArea = g_Save.checkpointArea;
    g_GameState.fC = -1;
    SetA(g_Sound, (unsigned char)g_Save.config.bgmVolume);
    SetB(g_Sound, g_Save.config.voiceVolume);
    if (g_Save.startFlags & SAVE_START_AT_POSITION)
        g_GameState.flags |= GAME_RESUME_POSITION;
    g_Save.startFlags &= ~(SAVE_START_AT_POSITION | SAVE_START_AT_AREA);
    Binder_UseSavedData(g_Save.config.useSavedData != 0);
}

struct S1;
struct S2;

struct S1 {
    char pad0[0x48];
    REF(S2) saveDialog;
};

struct S2 {
    char pad0[0x48];
    int info;
};

void Save_LoadFromDialog(void)
{
    memcpy(&g_Save, (const void *)AS_POINTER(((S1 *)g_SystemDialog)->saveDialog->info + 8), 0x67410);
    Save_ApplyLoaded();
#ifdef CCC_PORT
    QuickSave_NoteLoaded();
#endif
}

inline int Fix(int v)
{
    int r = -1;
    if (v >= 0)
        r = v;
    return r;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

void Save_SetResumePoint(int mode, int area, int entryPoint)
{
    g_Save.startFlags &= ~(SAVE_START_AT_POSITION | SAVE_START_AT_AREA | SAVE_START_NEW_GAME_PLUS);
    g_Save.resumeArea = Fix(area);
    g_Save.resumeEntryPoint = Fix(entryPoint);
    switch (mode) {
    case RESUME_AT_AREA:
        g_Save.resumeX = 0;
        g_Save.resumeY = 0;
        g_Save.resumeZ = 0;
        g_Save.resumeYaw = 0;
        g_ResumePosX = 0;
        g_PartnerResumeY = 0;
        g_ResumePosZ = 0;
        g_HasResumePoint = 0;
        g_Save.startFlags |= SAVE_START_AT_AREA;
        break;
    case RESUME_AT_POSITION: {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
        Actor *partner = Actor_FindByKind(ACTOR_KIND_SERVANT);
        if (actor) {
            g_Save.resumeX = actor->position.x;
            g_Save.resumeY = actor->position.y;
            g_Save.resumeZ = actor->position.z;
            g_Save.resumeYaw = Actor_GetYaw(actor);
            g_Save.startFlags |= SAVE_START_AT_POSITION;
        }
        if (partner) {
            g_ResumePosX = partner->position.x;
            g_PartnerResumeY = partner->position.y;
            g_ResumePosZ = partner->position.z;
            g_HasResumePoint = 1;
        }
        break;
    }
    case RESUME_CLEARED:
        g_Save.clearCount++;
        g_Save.clearCount = Clamp(g_Save.clearCount, 0, 9999);
        g_Save.startFlags |= SAVE_START_NEW_GAME_PLUS;
        Flag_Set(FLAG_GAME_CLEARED, 1);
        Flag_Set(0x7F, 1);
        switch (*((short *)&g_Save.servantParam)) {
        case CHARA_SABER:
            Flag_Set(FLAG_CLEARED_WITH_SABER, 1);
            Var_Set(VAR_SABER_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        case CHARA_ARCHER:
            Flag_Set(FLAG_CLEARED_WITH_ARCHER, 1);
            Var_Set(VAR_ARCHER_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        case CHARA_CASTER:
            Flag_Set(FLAG_CLEARED_WITH_CASTER, 1);
            Var_Set(VAR_CASTER_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        case CHARA_GILGAMESH:
            Flag_Set(FLAG_CLEARED_WITH_GILGAMESH, 1);
            Var_Set(VAR_GILGAMESH_CLEAR_LEVEL, g_Save.servantLevel);
            break;
        }
        if (Flag_Get(0x65))
            Flag_Set(0x77, 1);
        else if (Flag_Get(0x64))
            Flag_Set(0x76, 1);
        if (g_Save.playerProfile == CHARA_MAN)
            Flag_Set(FLAG_CLEARED_AS_MAN, 1);
        else
            Flag_Set(FLAG_CLEARED_AS_WOMAN, 1);
        break;
    }
}

void Save_FillMasterMp(void)
{
    g_Save.masterMp = g_Save.masterMaxMp;
}

void Save_FillServantHpMp(void)
{
    g_Save.servantHp = g_Save.servantMaxHp;
    g_Save.servantMp = g_Save.servantMaxMp;
}

void Save_RecalcParams(int level)
{
    CharaParam_SetLevel(level, (Addr)g_Save.servantParam, (CharaParamView *)&g_Save.masterId);
}

struct Ls {
    REF(BattleUnit) u[4];
};

inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

int Save_StepLevelUp(int *exp, int *level)
{
    if (*level >= 99)
        return 0;
    int step = 10;
    if (g_Save.nextExp < 10 || *exp < 10) {
        int minExp = Min(g_Save.nextExp, *exp);
        step += minExp;
        step -= 10;
    }
    g_Save.nextExp -= step;
    *exp -= step;
    int leveledUp = g_Save.nextExp <= 0;
    if (leveledUp) {
        ++*level;
        g_Save.paramPoints += 3;
        g_Save.newParamPoints += 3;
        g_Save.nextExp = Level_GetNextExp(*level);
        Battle *battle = Battle_Get();
        if (battle) {
            Ls &l = (*(Ls *)battle->units);
            BattleUnit *unit = l.u[2];
            if (unit) {
                Chara_SetLevel(unit->actor, *level);
                Save_RecalcParams(*level);
            }
        }
        Save_FillMasterMp();
        Save_FillServantHpMp();
    }
    return leveledUp;
}

void Save_StartNewGamePlus(void)
{
    char enemyKills[0x1B8];
    InvSlot items[0x180];
    SaveConfig config;
    int flags[256];
    int vars[256];
    char names[3][12];
    int pairs[2];
    int flagIds[258];
    int varIds[4];
    int i;
    memset(flags, 0, 0x400);
    memset(vars, 0, 0x400);
    long long stamp = g_Save.playTime;
    int money = g_Save.money;
    int clearCount = g_Save.clearCount;
    memcpy(&config, &g_Save.config, 0x1C);
    memcpy(enemyKills, g_Save.enemyKills, 0x1B8);
    memcpy(items, g_Save.inv, 0xC00);
    memcpy(flagIds, g_NewGamePlusFlags, 0x408);
    for (i = 0; i < 258; i++) {
        if (Flag_Get(flagIds[i])) {
            int flagId = flagIds[i];
            int wordIndex = flagId / 32;
            int bit = flagId % 32;
            flags[wordIndex] |= 1 << bit;
        }
    }
    varIds[0] = VAR_SABER_CLEAR_LEVEL;
    varIds[1] = VAR_ARCHER_CLEAR_LEVEL;
    varIds[2] = VAR_CASTER_CLEAR_LEVEL;
    varIds[3] = VAR_GILGAMESH_CLEAR_LEVEL;
    for (i = 0; i < 4; i++)
        vars[varIds[i]] = Var_Get(varIds[i]);
    strcpy(names[0], g_Save.familyName);
    strcpy(names[1], g_Save.givenName);
    strcpy(names[2], g_Save.nickName);
    int playerProfile = g_Save.playerProfile;
    memset(&g_Save, 0, 0x67410);
    g_Save.money = money;
    g_Save.clearCount = clearCount;
    g_Save.playTime = stamp;
    memcpy(&g_Save.config, &config, 0x1C);
    memcpy(g_Save.enemyKills, enemyKills, 0x1B8);
    memcpy(g_Flags, flags, 0x400);
    memcpy(g_Vars, vars, 0x400);
    strcpy(g_Save.familyName, names[0]);
    strcpy(g_Save.givenName, names[1]);
    strcpy(g_Save.nickName, names[2]);
    g_Save.playerProfile = playerProfile;
    Inventory_CarryOver(g_Save.inv, items);
    pairs[0] = 0x650002;
    pairs[1] = 0x660000;
    for (i = 0; i < 2; i++)
        Inventory_SetCount(pairs[i] >> 16, pairs[i] & 0xFFFF, 0);
    Save_SetPlayer(-1);
    g_Save.playerId = -1;
    g_Save.servantId = -1;
    g_Save.chapter = 3;
}

void MessageSpeed_GetRates(int *outFirst, int *outSecond)
{
    int first = 4, second = 2;
    switch (g_Save.config.messageSpeed) {
    case MESSAGE_SLOW:
        first = 8;
        second = 4;
        break;
    case MESSAGE_NORMAL:
        first = 4;
        second = 2;
        break;
    case MESSAGE_FAST:
        first = 2;
        second = 1;
        break;
    case MESSAGE_INSTANT:
        first = 0;
        second = 0;
        break;
    }
    if (outFirst)
        *outFirst = first;
    if (outSecond)
        *outSecond = second;
}

void PlayTime_Tick(void)
{
    g_Save.playTime += g_PlayTimeStep;
    if (g_Save.playTime > g_PlayTimeMax)
        g_Save.playTime = g_PlayTimeMax;
}

void SaveConfig_SetDefaults(SaveConfig *saveConfig)
{
    volatile unsigned int difficulty;
    unsigned long voiceVolume;
    int enabled;
    voiceVolume = 10;
    enabled = 1;
    difficulty = enabled;
    saveConfig->messageSpeed = MESSAGE_FAST;
    saveConfig->voiceEnabled = enabled;
    saveConfig->bgmVolume = 7;
    saveConfig->voiceVolume = voiceVolume;
    saveConfig->cameraReversed = 0;
    saveConfig->difficulty = difficulty;
    saveConfig->useSavedData = 0;
}

void Config_SetDefaults(void)
{
    SaveConfig config;
    SaveConfig_SetDefaults(&config);
    g_Save.config = config;
}

void Save_InitNew(void)
{
    Save_Reset();
    Save_SetPlayer(-1);
    g_Save.playerId = 1;
    g_Save.playerOutfit = 0;
    g_Save.servantId = CHARA_SABER;
    g_Save.servantCostume = 0;
    {
        UAddr paramIndex = CharaParam_FindIndex(g_Save.servantId);
        ServantParam_Copy((ServantParam *)&g_Save.servantParam, paramIndex, -1);
    }
    sprintf(g_Save.familyName, g_DefaultFamilyName);
    sprintf(g_Save.givenName, BY_LANGUAGE(g_DefaultGivenName, English_GetText(0x08A29B2C)));
    sprintf(g_Save.nickName, D_089A7AF8);
    g_GameState.flags = 0;
    g_GameState.nextArea = -1;
    g_GameState.fC = -1;
}
