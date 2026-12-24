#include "game/funcs.h"
extern "C" {

typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad00[0x10];
    int step;
} AssetSequence;
typedef struct StateHandler StateHandler;

extern int ResTable_Add(const char *, int);
extern int LayoutRes_CenterScripts(int);

typedef struct {
    AssetBuffer general;
    AssetBuffer records;
    AssetBuffer extra;
    void *models[5];
    void *images[5];
} CachedAssets;
typedef struct {
    char contents[0x60];
} Record;

typedef struct {
    char pad00[0x230];
    AssetSequence sequence;
    char pad244[0x15C];
    Record entries[12];
} Menu;

extern void *memcpy(void *, const void *, unsigned int);
extern CachedAssets g_SgFiles;
extern const StateHandler Sg_Unload_method;
extern const StateHandler Sg_UpdateOpen_method;
extern void Sg_SetState(AssetSequence *, const StateHandler *, unsigned char);
extern void Sg_SetPhase(AssetSequence *, int);
extern const char s_interface_sg_sgselect_dat[1];
extern const char s_interface_sg_sg_prof_dat[1];
extern const char s_interface_sg_sg_details_dat[1];
extern const char s_interface_sg_sg_cursol_dat[1];
extern const char s_interface_sg_sgselect_mob[1];
extern const char s_interface_sg_sg_prof_mob[1];
extern const char s_interface_sg_sg_details_mob[1];
extern const char s_interface_sg_sg_mot_mob_2[1];
extern const char s_interface_sg_sgselect_tex_txb[1];
extern const char s_interface_sg_0000_bin[1];

void Sg_LoadAssets(Menu *menu)
{
    int step = menu->sequence.step;
    switch (step) {
    case 0: {
        g_SgFiles.general.data = 0;
        g_SgFiles.general.size = 0;
        g_SgFiles.records.data = 0;
        g_SgFiles.records.size = 0;
        g_SgFiles.extra.data = 0;
        g_SgFiles.extra.size = 0;
        for (unsigned int index = 0; index < 5; ++index) {
            g_SgFiles.models[index] = 0;
        }
        for (unsigned int index = 0; index < 5; ++index) {
            g_SgFiles.images[index] = 0;
        }
        if (!LayoutRes_Load((void *)(s_interface_sg_sgselect_dat), 0x429, (void *)(1)) ||
            !LayoutRes_Load((void *)(s_interface_sg_sg_prof_dat), 0x42A, (void *)(1)) ||
            !LayoutRes_Load((void *)(s_interface_sg_sg_details_dat), 0x42B, (void *)(1)) ||
            !LayoutRes_Load((void *)(s_interface_sg_sg_cursol_dat), 0x42D, (void *)(1)) ||
            !ResTable_Add(s_interface_sg_sgselect_mob, 0x429) ||
            !ResTable_Add(s_interface_sg_sg_prof_mob, 0x42A) ||
            !ResTable_Add(s_interface_sg_sg_details_mob, 0x42B) ||
            !ResTable_Add(s_interface_sg_sg_mot_mob_2, 0x42D) ||
            !TexBank_Load((void *)(s_interface_sg_sgselect_tex_txb), 0x258, 0)) {
            Sg_SetState(&menu->sequence, &Sg_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x429) ||
            !LayoutRes_CenterScripts(0x42A) ||
            !LayoutRes_CenterScripts(0x42B)) {
            Sg_SetState(&menu->sequence, &Sg_Unload_method, 0);
            return;
        }
        Sg_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        g_SgFiles.records.size = 0;
        g_SgFiles.records.data = File_Load((void *)(s_interface_sg_0000_bin), 0, (int)(&g_SgFiles.records.size), -1, 0, 0);
        AssetSequence *sequence = &menu->sequence;
        const unsigned char *file = static_cast<const unsigned char *>(g_SgFiles.records.data);
        if (!file || !g_SgFiles.records.size) {
            Sg_SetState(sequence, &Sg_Unload_method, 0);
            break;
        }
        if (g_SgFiles.records.size / sizeof(Record) != 12) {
            Sg_SetState(sequence, &Sg_Unload_method, 0);
            break;
        }
        const unsigned char *source = file;
        int index = 0;
        Record *destination = menu->entries;
        do {
            memcpy(destination, source, sizeof(Record));
            ++index;
            source += sizeof(Record);
            ++destination;
        } while (index < 12);
        Sg_SetState(sequence, &Sg_UpdateOpen_method, 0);
        break;
    }
    }
}

}
