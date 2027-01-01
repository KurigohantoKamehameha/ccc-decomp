#include "jump.h"

#include "../platform.h"

#include "game/pak_funcs.h"
#include "game/svt_select_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/actor.h"
#include "game/chara_ids.h"
#include "game/battle.h"
#include "game/battle_cmd_funcs.h"
#include "game/battle_unit.h"
#include "game/chara_funcs.h"
#include "game/actor_flags.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/battle_param.h"
#include "game/block_heap.h"
#include "game/chara_id_funcs.h"
#include "game/event.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/field_scene.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"
#include "game/item_param.h"
#include "game/name_entry_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/battle_funcs.h"
#include "game/script_funcs.h"
#include "game/script_globals.h"
#include "game/script_op_funcs.h"
#include "game/shop_funcs.h"
#include "game/var_funcs.h"
#include "game/story_flags.h"
#include "game/story_vars.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *s_Areas = "";
static const char *s_Runs;
static bool s_IsWinning;
static bool s_IsHiding;
static bool s_HasItems;
static bool s_UsesSkills;
static const char *s_Flags;
static const char *s_Battles = "";

#define FREE_SCRIPT 31
#define SHOP_LOADING 120
#define FIRST_SKILL_CMD 21
#define SKILL_SLOTS 12
#define SKILL_COUNT 530
#define MAX_SCENES 256
#define MAX_STORY_SCENES 1024
#define MAX_STORY_NOTES 2048
#define STORY_IDLE_FRAMES 120
#define LOST_FRAMES 200000
#define MAX_VISITS 2
#define MAX_SAME_ANSWERS 1
#define MAX_REPLAYS 3
#define REMOVE_EFFECT 0x6F1E
#define CHOICE_WAITS 10
#define MAX_LOSSES 8
#define NEW_GAME_AREA 71
#define FLAG_CLEARED_SERVANT_ROUTE 0x76
#define FLAG_CLEARED_CCC 0x77
#define GIVEN_ITEMS 3
#define IDLE_FRAMES 600
#define PACK_FRAMES 100
// The credits are the longest command, with about seven minutes.
#define STUCK_FRAMES 18000
static const int TALK_WAIT_FRAMES = 1200;
// From here on the story has dressed the servant in an outfit that has files of its own.
#define ENDING_PROGRESS 7551
#define ENDING_COSTUME 3
// And from here on Rin is no longer in the school uniform.
#define LATE_PROGRESS 5000

static int s_Scenes[MAX_SCENES];
static int s_ScenePlaces[MAX_SCENES];
static int s_SceneCommands[MAX_SCENES];
static int s_SceneCount;
static int s_SceneStart;
static int s_MovieStart, s_Movie, s_ShopStart;
static int s_SelectStart;
static int s_Servant;
static int s_ServantLevel = 1;
static int s_Enemy = -1;
static int s_Progress = -1;
static int s_Scene;
static unsigned int s_EventPlace;
// The place is part of the area's own script, such as a conversation, and not of an event.
static bool s_IsTalk;
static int s_IdleFrames;
static int s_Answer = -1;
static int s_Money;

struct StoryScene {
    int area;
    int scene;
    int progress;
    int visits;
    int losses;
    bool isPlayed;
};
static StoryScene s_Story[MAX_STORY_SCENES];
static int s_StoryCount;
static StoryScene *s_LastScene;

struct StoryNote {
    int progress;
    bool isFlag;
    int id;
    int value;
};
static StoryNote s_Notes[MAX_STORY_NOTES];
static int s_NoteCount;
static bool s_WasAsked;
static int s_NotesDone;
static int s_ClearCount;
static int s_StoryStart;
static bool s_IsStoryOver;

static void ReadStory(const char *path)
{
    FILE *file = fopen(path, "r");
    while (file && s_StoryCount < MAX_STORY_SCENES) {
        StoryScene *next = &s_Story[s_StoryCount];
        if (fscanf(file, "%d %d %d", &next->area, &next->scene, &next->progress) != 3)
            break;
        s_StoryCount++;
    }
    if (file)
        fclose(file);
}

static void ReadNotes(const char *path)
{
    FILE *file = fopen(path, "r");
    char kind;
    while (file && s_NoteCount < MAX_STORY_NOTES) {
        StoryNote *next = &s_Notes[s_NoteCount];
        if (fscanf(file, "%d %c %d %d", &next->progress, &kind, &next->id, &next->value) != 4)
            break;
        next->isFlag = kind == 'f';
        s_NoteCount++;
    }
    if (file)
        fclose(file);
}

void Jump_ReadArguments(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++) {
        s_IsWinning |= !strcmp(argv[i], "--win");
        s_UsesSkills |= !strcmp(argv[i], "--skills");
        s_IsHiding |= !strcmp(argv[i], "--hidden");
        s_HasItems |= !strcmp(argv[i], "--items");
    }
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--area"))
            s_Areas = argv[i + 1];
        else if (!strcmp(argv[i], "--flag"))
            s_Flags = argv[i + 1];
        else if (!strcmp(argv[i], "--run"))
            s_Runs = argv[i + 1];
        else if (!strcmp(argv[i], "--battle"))
            s_Battles = argv[i + 1];
        else if (!strcmp(argv[i], "--servant"))
            sscanf(argv[i + 1], "%d:%d", &s_Servant, &s_ServantLevel);
        else if (!strcmp(argv[i], "--enemy"))
            s_Enemy = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--progress"))
            s_Progress = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--answer"))
            s_Answer = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--money"))
            s_Money = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--story"))
            ReadStory(argv[i + 1]);
        else if (!strcmp(argv[i], "--story-notes"))
            ReadNotes(argv[i + 1]);
        else if (!strcmp(argv[i], "--story-from"))
            s_StoryStart = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--scene"))
            sscanf(argv[i + 1], "%d:%d", &s_SceneStart, &s_Scene);
        else if (!strcmp(argv[i], "--event"))
            sscanf(argv[i + 1], "%d:%x", &s_SceneStart, &s_EventPlace);
        else if (!strcmp(argv[i], "--talk"))
            s_IsTalk = sscanf(argv[i + 1], "%d:%x", &s_SceneStart, &s_EventPlace) == 2;
        else if (!strcmp(argv[i], "--select"))
            s_SelectStart = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--shop"))
            s_ShopStart = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "--movie"))
            sscanf(argv[i + 1], "%d:%d", &s_MovieStart, &s_Movie);
    }
}

static Actor *FindEnemy(void)
{
    Actor *actor;
    for (int i = 0; (actor = Actor_GetAt(i)) != 0; i++) {
        if (CharaId_IsEnemy(actor->id))
            return actor;
    }
    return 0;
}

static const char *Next(const char *at)
{
    at = strchr(at, ',');
    return at ? at + 1 : 0;
}

// Some scenes first take the effects off a character whom they are about to replace.
static int FindCleanup(const int *words, int start)
{
    for (int i = start - 1; i >= 0 && i > start - 10; i--) {
        if (words[i] == REMOVE_EFFECT)
            return FindCleanup(words, i);
    }
    return start;
}

// The scripts prepare a scene with a few commands, which begin with number 0 of the save commands.
static int FindStart(const int *words, int scene)
{
    for (int i = scene; i >= 0 && i > scene - 40; i--) {
        if ((unsigned int)words[i] <= 0xFF && (void *)g_ScriptOpGroups[words[i]] == (void *)ScriptOp_Save)
            return FindCleanup(words, i);
    }
    return scene;
}

// A scene is opened by a command with its place in the script, followed by one that waits for its end.
static void FindScenes(FieldScene *field)
{
    char path[64];
    int size = 0;
    snprintf(path, sizeof(path), "field_new/%03d/0000.dat", field->areaId);
    const int *words = (const int *)File_Load(path, 0, &size, -1, 0, 0);
    for (int i = 0; words && i + 2 < size / 4 && s_SceneCount < MAX_SCENES; i++) {
        int place = words[i + 1];
        bool isKnown = false;
        if ((unsigned int)words[i] > 0xFF || g_ScriptOpGroups[words[i]] != ScriptOp_Event)
            continue;
        if (place <= 0 || place >= size || place % 4 || words[i + 2] != words[i] + 0x100)
            continue;
        for (int k = 0; k < s_SceneCount; k++)
            isKnown |= s_ScenePlaces[k] == place;
        if (isKnown)
            continue;
        s_ScenePlaces[s_SceneCount] = place;
        s_SceneCommands[s_SceneCount] = i;
        s_Scenes[s_SceneCount++] = FindStart(words, i) * 4;
    }
    File_Free((void *)words);
}

static void GoTo(int area, int entry)
{
    Field_RequestArea(area, entry);
    Field_ChangeArea(area);
}

// A scene that stays at one command for minutes is waiting for something that never comes.
static bool IsStuck(int frame)
{
    static int *s_Command;
    static int s_Frame;
    char text[120];
    Event *event = (Event *)Event_Get();
    int *command = event ? event->script.pc : 0;
    if (command != s_Command || Battle_Get()) {
        s_Command = command;
        s_Frame = frame;
    }
    if (!command || frame - s_Frame < STUCK_FRAMES)
        return false;
    snprintf(text, sizeof(text), "test: stuck at %X: %X %X %X %X", (int)((char *)command - event->script.base), command[0],
        command[1], command[2], command[3]);
    Platform_Log(text);
    Actor *actor;
    for (int i = 0; (actor = Actor_GetAt(i)) != 0; i++) {
        snprintf(text, sizeof(text), "test: character %d: flags %X, state %X, motion %X, moving %d", actor->id, actor->flags,
            actor->stateFlags, actor->motionSet ? actor->motionSet->flags : 0, actor->moving);
        Platform_Log(text);
    }
    return true;
}

// The area has hidden everyone who is not there according to the story so far, which a jump leaves out.
static void ShowCast(void)
{
    Actor *actor;
    for (int i = 0; (actor = Actor_GetAt(i)) != 0; i++) {
        if ((actor->flags & ACTOR_UNLINKED) && (actor->id < CHARA_SABER || actor->id > CHARA_GILGAMESH))
            ActorMgr_Link(actor);
    }
}

// Opens the scene to which a place belongs, but lets it begin at that place.
static void BeginAtPlace(FieldScene *field, int place)
{
    s_Scene = 0;
    for (int i = 1; i < s_SceneCount; i++) {
        const bool isBetter = s_ScenePlaces[i] <= place && s_ScenePlaces[i] > s_ScenePlaces[s_Scene];
        if (isBetter || s_ScenePlaces[s_Scene] > place)
            s_Scene = i;
    }
    if (s_SceneCount)
        ((int *)(char *)field->script.base)[s_SceneCommands[s_Scene] + 1] = place;
}

// Whether the conversation still goes on
static bool IsTalking(FieldScene *field, int frame)
{
    static bool s_WasTalking;
    static const int *s_Command;
    static int s_Frame;
    char text[80];
    if (!s_IsTalk)
        return false;
    const Script *sub = &((Script *)field->script.subs)[FREE_SCRIPT];
    const bool isTalking = sub->pc != 0;
    if (isTalking != s_WasTalking) {
        snprintf(text, sizeof(text), "test: conversation %s at frame %d", isTalking ? "begins" : "ends", frame);
        Platform_Log(text);
    }
    s_WasTalking = isTalking;
    if (sub->pc != s_Command) {
        s_Command = sub->pc;
        s_Frame = frame;
    } else if (isTalking && frame - s_Frame == TALK_WAIT_FRAMES) {
        snprintf(text, sizeof(text), "test: conversation waits at %X: %X %X %X", (int)((char *)sub->pc - sub->base), sub->pc[0],
            sub->pc[1], sub->pc[2]);
        Platform_Log(text);
    }
    return isTalking;
}

static int PlayScene(int frame)
{
    char text[80];
    FieldScene *field = (FieldScene *)Field_Get();
    if (frame == s_SceneStart) {
        if (field)
            FindScenes(field);
        if (field && s_EventPlace && !s_IsTalk)
            BeginAtPlace(field, s_EventPlace);
        snprintf(text, sizeof(text), "test: scene %d of %d", s_Scene, s_SceneCount);
        Platform_Log(text);
        if (s_Scene >= s_SceneCount)
            return 0;
        // Some areas start their scene by themselves when the story has come that far.
        if (Event_Get()) {
            Platform_Log("test: a scene is already playing");
        } else {
            if (!s_IsHiding)
                ShowCast();
            Script_PrepareSubAt(&field->script, FREE_SCRIPT, s_IsTalk ? (int)s_EventPlace : s_Scenes[s_Scene]);
        }
    }
    if (!field || field->state != FIELD_STATE_RUNNING || Event_Get() || Battle_Get() || IsTalking(field, frame))
        s_IdleFrames = 0;
    if (IsStuck(frame))
        return 0;
    if (++s_IdleFrames < IDLE_FRAMES)
        return 1;
    snprintf(text, sizeof(text), "test: over at frame %d in area %d", frame, field->areaId);
    Platform_Log(text);
    return 0;
}

// Something wrote past the end of its memory when the words before the next block have changed.
static void CheckHeap(int frame, int id)
{
    static bool s_IsDamaged[HEAP_CRI + 1];
    char text[160];
    BlockHeap *heap = (BlockHeap *)Heap_Get(id);
    BlockHeapBlock *last = 0;
    if (!heap || !heap->size || s_IsDamaged[id])
        return;
    for (BlockHeapBlock *block = heap->head.next; block != &heap->head; last = block, block = block->next) {
        bool isGood = block->magic == 0xB3;
        // SaveDialog_SetupSave copies 8 bytes too many, which only reaches the first of these words.
        for (int i = 1; i < 4; i++)
            isGood &= block->guard[i] == 0xCDCDCDCD;
        if (isGood)
            continue;
        s_IsDamaged[id] = true;
        snprintf(text, sizeof(text), "test: heap %d damaged at frame %d after %p: %s", id, frame, (void *)last,
            last ? last->name : "the start");
        Platform_Log(text);
        return;
    }
}

static void RunScript(int frame)
{
    for (const char *at = s_Runs; at && *at; at = Next(at)) {
        int when;
        unsigned int place;
        char text[60];
        FieldScene *field = (FieldScene *)Field_Get();
        if (sscanf(at, "%d:%x", &when, &place) < 2 || when != frame || !field)
            continue;
        snprintf(text, sizeof(text), "test: script of area %d at %X", field->areaId, place);
        Platform_Log(text);
        ShowCast();
        Script_PrepareSubAt(&field->script, FREE_SCRIPT, place);
    }
}

// The next number from the last one on for which the unit's script has code.
static int NextIn(const int *places, int count, int last)
{
    for (int i = 1; i <= count; i++) {
        int next = (last + i) % count;
        if (places[next])
            return next;
    }
    return -1;
}

static void LogSkill(BattleUnit *unit, int skill, const char *who)
{
    char text[60];
    snprintf(text, sizeof(text), "test: %s %d uses skill %d", who, unit->actor->id, skill);
    Platform_Log(text);
}

// Every attack of the player becomes the next skill, and the master uses the next code cast.
static void UseSkills(Battle *battle)
{
    static int s_Slot, s_Cast, s_LastSkill, s_LastCast;
    BattleUnit *servant = battle->unitArray.u[0], *master = battle->unitArray.u[2], *enemy = battle->unitArray.u[1];
    BattleSide *side = &battle->side[0];
    if (!servant || !servant->actor || !enemy || !enemy->actor || !servant->skills)
        return;
    battle->undying[0] = battle->undying[1] = 1;
    Chara_SetHp(servant->actor, Chara_GetMaxHp(servant->actor));
    Chara_SetMp(servant->actor, Chara_GetMaxMp(servant->actor));
    Chara_SetHp(enemy->actor, Chara_GetMaxHp(enemy->actor));
    for (int i = 0; i < 6; i++) {
        if (side->cmd[i] < BATTLE_CMD_ATTACK || side->cmd[i] > BATTLE_CMD_GUARD)
            continue;
        do
            s_Slot = (s_Slot + 1) % SKILL_SLOTS;
        while (s_Slot && Chara_GetSkill(servant->actor, s_Slot, 1, 0) == -1);
        if (Chara_GetSkill(servant->actor, s_Slot, 1, 0) == -1)
            continue;
        side->cmd[i] = FIRST_SKILL_CMD + s_Slot;
        side->freeCmds[i] = 1;
    }
    if (master && master->skills && side->support.kind == -1 && side->cmd[5]) {
        s_Cast = NextIn((const int *)master->skills, SKILL_COUNT, s_Cast);
        side->support.kind = ACTION_SOURCE_SKILL;
        side->support.skill = s_Cast;
        side->supportAction = (battle->actionIdx + 1) % 6;
    }
    if (servant->skill != s_LastSkill && servant->skill >= 0)
        LogSkill(servant, servant->skill, "servant");
    s_LastSkill = servant->skill;
    if (master && master->support.source.skill != s_LastCast) {
        s_LastCast = master->support.source.skill;
        LogSkill(master, s_LastCast, "master");
    }
}

// Tells who fights and how it ended.
static void LogBattle(int frame)
{
    static bool s_WasOpen;
    char text[100];
    Battle *battle = (Battle *)Battle_Get();
    if (battle && !s_WasOpen) {
        snprintf(text, sizeof(text), "test: battle of %d, %d against %d, %d at frame %d", battle->slotIds[0],
            battle->slotIds[2], battle->slotIds[1], battle->slotIds[3], frame);
        Platform_Log(text);
    } else if (!battle && s_WasOpen) {
        snprintf(text, sizeof(text), "test: battle over at frame %d, outcome %d, progress %d", frame, Field_GetBattleParam().outcome,
            Var_Get(VAR_STORY_PROGRESS));
        Platform_Log(text);
    }
    if (battle && s_UsesSkills)
        UseSkills(battle);
    if (battle && s_IsWinning) {
        BattleUnit *enemy = battle->unitArray.u[1];
        if (enemy && enemy->actor && Chara_GetHp(enemy->actor) > 1)
            Chara_SetHp(enemy->actor, 1);
    }
    s_WasOpen = battle != 0;
}

// The scenes note who has joined and what is open. A run that leaves steps of the story out has to make up for that.
static void AddNotes(int progress)
{
    if (progress < s_NotesDone)
        s_NotesDone = 0;
    for (int i = 0; i < s_NoteCount; i++) {
        const StoryNote *note = &s_Notes[i];
        if (note->progress < s_NotesDone || note->progress >= progress)
            continue;
        if (note->isFlag)
            Flag_Set(note->id, note->value);
        else
            Var_Set(note->id, note->value);
    }
    s_NotesDone = progress;
}

static void SetProgress(int progress)
{
    AddNotes(progress);
    Var_Set(VAR_STORY_PROGRESS, progress);
    Var_Set(VAR_CHAPTER, progress / 1000);
}

static void PrepareSave(int progress)
{
    if (progress >= 0)
        SetProgress(progress);
    // He wears the school uniform until the first chapter, as in a new game.
    Var_Set(VAR_SHINJI_COSTUME, progress >= 0 && progress < 1000 ? 1 : 0);
    if (progress >= LATE_PROGRESS)
        Var_Set(VAR_RIN_COSTUME, 0);
    if (s_Servant) {
        g_Save.servantLevel = s_ServantLevel;
        Save_SetServant(s_Servant);
        Var_Set(VAR_SERVANT_ID, s_Servant);
        g_Save.servantCostume = g_Save.chosenServantCostume = progress >= ENDING_PROGRESS ? ENDING_COSTUME : 0;
        Var_Set(VAR_SERVANT_COSTUME, g_Save.servantCostume);
    }
    for (const char *flag = s_Flags; flag && *flag; flag = Next(flag)) {
        int id, value;
        if (sscanf(flag, "%x:%x", (unsigned int *)&id, (unsigned int *)&value) == 2)
            Flag_Set(id, value);
    }
}

// A finished game starts New Game+, which is played through as well.
static void StartAgain(int frame)
{
    char text[120];
    snprintf(text, sizeof(text), "story: cleared, time %d, frame %d, flags %d %d %d, money %d", g_Save.clearCount, frame,
        Flag_Get(FLAG_GAME_CLEARED), Flag_Get(FLAG_CLEARED_SERVANT_ROUTE), Flag_Get(FLAG_CLEARED_CCC), g_Save.money);
    Platform_Log(text);
    s_ClearCount = g_Save.clearCount;
    s_LastScene = 0;
    for (int i = 0; i < s_StoryCount; i++) {
        s_Story[i].isPlayed = false;
        s_Story[i].visits = s_Story[i].losses = 0;
    }
}

// A Game Over loads an older save. The run then goes back to the scene it lost, up to MAX_LOSSES times.
static void ReturnToStory(int frame)
{
    char text[80];
    if (!s_LastScene || Var_Get(VAR_STORY_PROGRESS) >= s_LastScene->progress)
        return;
    s_LastScene->isPlayed = ++s_LastScene->losses >= MAX_LOSSES;
    snprintf(text, sizeof(text), "story: back to %d at frame %d", s_LastScene->progress, frame);
    Platform_Log(text);
    s_NotesDone = 0;
    PrepareSave(s_LastScene->progress);
}

static StoryScene *FindNextScene(void)
{
    int progress = Var_Get(VAR_STORY_PROGRESS);
    for (int i = 0; i < s_StoryCount; i++) {
        if (!s_Story[i].isPlayed && s_Story[i].progress >= progress)
            return &s_Story[i];
    }
    return 0;
}

// Plays the story in one go. What a scene leaves behind stays, only the ways between the places are left out.
static int PlayStory(int frame)
{
    static int s_LastIdle;
    char text[120];
    FieldScene *field = (FieldScene *)Field_Get();
    if (g_Save.clearCount > s_ClearCount && field && field->areaId == NEW_GAME_AREA)
        StartAgain(frame);
    if (IsStuck(frame)) {
        s_IsStoryOver = true;
        return 0;
    }
    if (!field || field->state != FIELD_STATE_RUNNING || Event_Get() || Battle_Get()) {
        s_IdleFrames = 0;
        if (frame - s_LastIdle < LOST_FRAMES)
            return 1;
        snprintf(text, sizeof(text), "story: lost at frame %d, area %d, state %d, event %d, battle %d", frame,
            field ? field->areaId : -1, field ? field->state : -1, Event_Get() != 0, Battle_Get() != 0);
        Platform_Log(text);
        s_IsStoryOver = true;
        return 0;
    }
    if (++s_IdleFrames < STORY_IDLE_FRAMES)
        return 1;
    s_IdleFrames = 0;
    s_LastIdle = frame;
    ReturnToStory(frame);
    int progress = Var_Get(VAR_STORY_PROGRESS);
    // A wrong answer can end a talk without any progress. Going on from there would play the next scene twice.
    if (s_LastScene && s_WasAsked && progress == s_LastScene->progress && ++s_LastScene->visits <= MAX_REPLAYS)
        s_LastScene->isPlayed = false;
    s_WasAsked = false;
    StoryScene *next = FindNextScene();
    if (!next) {
        snprintf(text, sizeof(text), "story: over at frame %d, progress %d", frame, progress);
        Platform_Log(text);
        s_IsStoryOver = true;
        return 0;
    }
    if (field->areaId != next->area) {
        // Some areas send the player away at once.
        next->isPlayed = ++next->visits >= MAX_VISITS;
        snprintf(text, sizeof(text), "story: %d, to area %d for %d", progress, next->area, next->progress);
        Platform_Log(text);
        if (next->progress != progress) {
            SetProgress(next->progress);
        }
        GoTo(next->area, 0);
        return 1;
    }
    next->isPlayed = true;
    s_LastScene = next;
    s_SceneCount = 0;
    FindScenes(field);
    snprintf(text, sizeof(text), "story: %d, scene %d-%d of %d at frame %d", progress, next->area, next->scene, next->progress,
        frame);
    Platform_Log(text);
    if (next->progress != progress) {
        SetProgress(next->progress);
    }
    if (next->scene < s_SceneCount) {
        ShowCast();
        Script_PrepareSubAt(&field->script, FREE_SCRIPT, s_Scenes[next->scene]);
    }
    return 1;
}

// Keeps the cursor of a question at one answer. Logs every question once.
static void ChooseAnswer(void)
{
    static bool s_IsOpen;
    static char s_LastQuestion[600];
    static int s_Repeats;
    char text[600];
    int length;
    if (!g_Choice || !Choice_IsActive() || g_Choice->step != CHOICE_WAITS) {
        s_IsOpen = false;
        return;
    }
    if (s_Answer >= 0) {
        g_Choice->row = s_Answer < g_Choice->rowCount ? s_Answer : g_Choice->rowCount - 1;
        while (g_Choice->row > 0 && g_Choice->disabled[g_Choice->row])
            g_Choice->row--;
    }
    // A question that keeps coming back wants another answer.
    if (s_Repeats >= MAX_SAME_ANSWERS)
        g_Choice->row = s_Repeats % g_Choice->rowCount;
    if (s_IsOpen)
        return;
    s_IsOpen = true;
    s_WasAsked = true;
    length = snprintf(text, sizeof(text), "test: question at %d:", Var_Get(VAR_STORY_PROGRESS));
    for (int i = 0; i < g_Choice->rowCount; i++)
        length += snprintf(text + length, sizeof(text) - length, " [%s]", g_Choice->text[i]);
    s_Repeats = strcmp(text, s_LastQuestion) == 0 ? s_Repeats + 1 : 0;
    memcpy(s_LastQuestion, text, sizeof(text));
    Platform_Log(text);
}

int Jump_Update(int frame)
{
    ChooseAnswer();
    char text[80];
    const char *at;
    for (int i = 0; i <= HEAP_CRI; i++)
        CheckHeap(frame, i);
    RunScript(frame);
    LogBattle(frame);
    for (at = s_Areas; at && *at; at = Next(at)) {
        int when, area, entry = 0;
        if (sscanf(at, "%d:%d:%d", &when, &area, &entry) < 2 || when != frame)
            continue;
        snprintf(text, sizeof(text), "test: area %d, entry %d%s", area, entry, Field_Get() ? "" : ", but no field is open");
        Platform_Log(text);
        for (int i = 0; s_HasItems && i < Item_Count(); i++) {
            ItemParam *item = Item_GetByIndex(i);
            Inventory_Add(item->category, item->id, GIVEN_ITEMS);
        }
        if (s_Money > 0)
            g_Save.money = s_Money;
        PrepareSave(s_Progress);
        GoTo(area, entry);
    }
    if (s_ShopStart && frame == s_ShopStart)
        Shop_RequestPack();
    if (s_ShopStart && frame == s_ShopStart + SHOP_LOADING)
        Shop_Open();
    if (s_MovieStart && frame == s_MovieStart) {
        g_GameState.nextState = 2;
        g_GameState.demoId = s_Movie;
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
    }
    // The game reads the file in one of its threads.
    if (s_SelectStart && frame == s_SelectStart)
        Pak_Request("pack/ev_scn_c00_000", 0, -1, 0, 0);
    if (s_SelectStart && frame == s_SelectStart + PACK_FRAMES)
        SvtSelect_Open();
    for (at = s_Battles; at && *at; at = Next(at)) {
        if (atoi(at) != frame)
            continue;
        Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
        Actor *enemy = FindEnemy();
        Platform_Log(player && enemy ? "test: battle" : "test: nobody to fight");
        if (!player || !enemy)
            continue;
        if (s_Enemy >= 0)
            enemy->battleEnemyId = s_Enemy;
        Field_StartBattle((int)player, (int)enemy, s_Enemy >= 0 ? BATTLE_UNLOCKS_HOUGU : 0, 0, 0.0f);
    }
    if (s_StoryStart && frame >= s_StoryStart)
        return s_IsStoryOver ? 0 : PlayStory(frame);
    return !s_SceneStart || frame < s_SceneStart || PlayScene(frame);
}

int Jump_IsWalking(void)
{
    FieldScene *field = (FieldScene *)Field_Get();
    return s_StoryStart && field && field->state == FIELD_STATE_RUNNING && !Event_Get() && !Battle_Get() && !Event_IsActive() &&
        !g_GameState.pauseMode;
}

int Jump_IsFighting(void)
{
    return Battle_Get() != 0;
}

int Jump_IsNaming(void)
{
    return NameEntry_IsOpen();
}
