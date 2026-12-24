#include "game/field_file.h"
#include "game/effect_system_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/mem_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
struct Arr1 {
    int count;

    struct E1 {
        int bankId;
    } **data;
};
extern struct Arr1 g_ResidentSoundBanks;
extern FieldPackList g_ResidentEffects;
extern void *g_ResidentFile;
extern unsigned char g_ResidentRequested;

void Field_ReleaseResidentData(void)
{
    if (g_ResidentSoundBanks.count > 0 && g_ResidentSoundBanks.data) {
        int i;
        for (i = 0; i < g_ResidentSoundBanks.count; i++) {
            if (g_ResidentSoundBanks.data[i]) {
                if (g_ResidentSoundBanks.data[i]->bankId >= 0) {
                    Sound_FreeBank((Sound *)g_Sound, g_ResidentSoundBanks.data[i]->bankId);
                }
                if (g_ResidentSoundBanks.data[i]) {
                    Mem_Free(g_ResidentSoundBanks.data[i]);
                    g_ResidentSoundBanks.data[i] = 0;
                }
                g_ResidentSoundBanks.data[i] = 0;
            }
        }
        if (g_ResidentSoundBanks.data) {
            Mem_FreeHeap3(g_ResidentSoundBanks.data);
            g_ResidentSoundBanks.data = 0;
        }
        g_ResidentSoundBanks.data = 0;
    }
    if (g_ResidentEffects.count > 0 && g_ResidentEffects.data) {
        int i;
        for (i = 0; i < g_ResidentEffects.count; i++) {
            if (g_ResidentEffects.data[i]) {
                if (g_ResidentEffects.data[i]->pack) {
                    EffectSystem_RemovePack((int)g_ResidentEffects.data[i]->pack);
                    File_Free(g_ResidentEffects.data[i]->pack);
                    g_ResidentEffects.data[i]->pack = 0;
                }
                if (g_ResidentEffects.data[i]) {
                    Mem_Free(g_ResidentEffects.data[i]);
                    g_ResidentEffects.data[i] = 0;
                }
                g_ResidentEffects.data[i] = 0;
            }
        }
        if (g_ResidentEffects.data) {
            Mem_FreeHeap3(g_ResidentEffects.data);
            g_ResidentEffects.data = 0;
        }
        g_ResidentEffects.data = 0;
    }
    if (g_ResidentFile) {
        File_Free(g_ResidentFile);
        g_ResidentFile = 0;
    }
    g_ResidentRequested = 0;
}
}
