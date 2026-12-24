#include "game/field_file.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/level_globals.h"

extern "C" {
struct Arr1 {
    int count;

    struct E1 {
        int bankId;
    } **data;
};

void Field_ReleaseLevelData(void)
{
    if (((Arr1 *)&g_LevelSoundBanks)->count > 0 && ((Arr1 *)&g_LevelSoundBanks)->data) {
        int i;
        for (i = 0; i < ((Arr1 *)&g_LevelSoundBanks)->count; i++) {
            if (((Arr1 *)&g_LevelSoundBanks)->data[i]) {
                if (((Arr1 *)&g_LevelSoundBanks)->data[i]->bankId >= 0) {
                    Sound_FreeBank((Sound *)g_Sound, ((Arr1 *)&g_LevelSoundBanks)->data[i]->bankId);
                }
                if (((Arr1 *)&g_LevelSoundBanks)->data[i]) {
                    Mem_Free(((Arr1 *)&g_LevelSoundBanks)->data[i]);
                    ((Arr1 *)&g_LevelSoundBanks)->data[i] = 0;
                }
                ((Arr1 *)&g_LevelSoundBanks)->data[i] = 0;
            }
        }
        if (((Arr1 *)&g_LevelSoundBanks)->data) {
            Mem_FreeHeap3(((Arr1 *)&g_LevelSoundBanks)->data);
            ((Arr1 *)&g_LevelSoundBanks)->data = 0;
        }
        ((Arr1 *)&g_LevelSoundBanks)->data = 0;
    }
    if (g_LevelEffects.count > 0 && g_LevelEffects.data) {
        int i;
        for (i = 0; i < g_LevelEffects.count; i++) {
            if (g_LevelEffects.data[i]) {
                if (g_LevelEffects.data[i]->pack) {
                    EffectSystem_RemovePack((int)g_LevelEffects.data[i]->pack);
                    File_Free(g_LevelEffects.data[i]->pack);
                    g_LevelEffects.data[i]->pack = 0;
                }
                if (g_LevelEffects.data[i]) {
                    Mem_Free(g_LevelEffects.data[i]);
                    g_LevelEffects.data[i] = 0;
                }
                g_LevelEffects.data[i] = 0;
            }
        }
        if (g_LevelEffects.data) {
            Mem_FreeHeap3(g_LevelEffects.data);
            g_LevelEffects.data = 0;
        }
        g_LevelEffects.data = 0;
    }
    if (((void *)g_LevelFile)) {
        File_Free(((void *)g_LevelFile));
        g_LevelFile = 0;
    }
    g_LevelRequested = 0;
}
}
