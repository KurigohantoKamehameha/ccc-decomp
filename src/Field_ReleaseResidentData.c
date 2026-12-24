#include "game/funcs.h"
#include "game/protos.h"
struct Arr1 {
    int count;
    struct E1 { int bankId; } **data;
};
struct Arr2 {
    int count;
    struct E2 { int id; void *pack; } **data;
};
extern struct Arr1 g_ResidentSoundBanks;
extern struct Arr2 g_ResidentEffects;
extern void *g_Sound;
extern void *g_ResidentFile;
extern unsigned char g_ResidentRequested;
void EffectSystem_RemovePack(void *);
void Field_ReleaseResidentData(void) {
    if (g_ResidentSoundBanks.count > 0 && g_ResidentSoundBanks.data) {
        int i;
        for (i = 0; i < g_ResidentSoundBanks.count; i++) {
            if (g_ResidentSoundBanks.data[i]) {
                if (g_ResidentSoundBanks.data[i]->bankId >= 0) {
                    Sound_FreeBank(g_Sound, g_ResidentSoundBanks.data[i]->bankId);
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
                    EffectSystem_RemovePack(g_ResidentEffects.data[i]->pack);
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
