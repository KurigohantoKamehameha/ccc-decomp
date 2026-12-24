#include "game/character_data.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"

extern "C" {
extern char s_chr_s_0003_d_mob[1], s_chr_s_0003_mob[1];
extern void *memset(void *, int, unsigned);
extern int sprintf(char *, const char *, ...);
extern void CharaData_GetMotionPak(CharacterData *, int, void **, char *, int, int);
extern void MotionSet_SetPak(void *, int, void *);
extern int CharaId_LoadSoundBank(int);

void Chara_LoadMotion(Actor *actor)
{
    if (actor->settings->flags & 1) {
        char path[128];
        memset(path, 0, sizeof(path));
        int variant = Actor_GetVariant(actor);
        int id = actor->id;
        char *name = g_CharaNames[CharaId_GetBase(id)];
        if (variant >= 0)
            sprintf(path, s_chr_s_0003_d_mob, name, variant);
        else
            sprintf(path, s_chr_s_0003_mob, name);
        CharacterData *entry = CharaData_Find(id);
        if (entry) {
            void *motion = 0;
            CharaData_GetMotionPak(entry, 1, &motion, path, 0, 0);
            MotionSet_SetPak(actor->motionSet, 1, motion);
        }
    }
    if (g_GameState.flags & GAME_DUNGEON) {
        CharacterData *entry = CharaData_Find(actor->id);
        if (entry && (entry->flags & 0x200) && CharaId_LoadSoundBank(entry->id))
            entry->flags |= 0x40;
    }
    if (actor) {
        switch (actor->id) {
        case 34:
        case 39:
            Actor_SetHiShape(actor, 1);
            break;
        }
    }
}
}
