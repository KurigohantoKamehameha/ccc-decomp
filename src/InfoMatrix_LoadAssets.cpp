#include "game/funcs.h"
#include "game/info_matrix.h"
extern "C" {

typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct StateHandler StateHandler;

extern int ResTable_Add(const char *, int);
extern int LayoutRes_CenterScripts(int);

struct InfoMatrixCache {
    AssetBuffer records;
    void *models[8];
    void *images[8];
};

extern InfoMatrixCache g_InfoMatrixFiles;
extern StateHandler InfoMatrix_Unload_method, InfoMatrix_UpdateOpen_method;
extern const char *g_InfoMatrixDataPaths[8], *g_InfoMatrixTextPaths[8], *g_InfoMatrixTexPaths[8];
extern void InfoMatrix_SetState(ScreenState *, StateHandler *, int);
extern void InfoMatrix_SetPhase(ScreenState *, int);
extern int FileRef_Load(const char *, AssetBuffer *, unsigned int *);
extern void FileRef_Set(void *, void *, unsigned int);
extern const char s_interface_infomatrixex_0001_dat[1];
extern const char s_interface_infomatrixex_0002_dat[1];
extern const char s_interface_infomatrixex_0003_dat[1];
extern const char s_interface_infomatrixex_0004_dat[1];
extern const char s_interface_infomatrixex_0001_mob[1];
extern const char s_interface_infomatrixex_0002_mob[1];
extern const char s_interface_infomatrixex_0003_mob[1];
extern const char s_interface_infomatrixex_0004_mob[1];
extern const char s_interface_infomatrixex_0000_txb[1];
extern const char s_interface_infomatrixex_msg_bin[1];

void InfoMatrix_LoadAssets(InfoMatrix *menu)
{
    switch (menu->state.phase) {
    case 0: {
        g_InfoMatrixFiles.records.data = 0;
        g_InfoMatrixFiles.records.size = 0;
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = 0;
            g_InfoMatrixFiles.images[i] = 0;
        }
        if (!LayoutRes_Load((void *)(s_interface_infomatrixex_0001_dat), 0x41F, (void *)(1)) ||
            !LayoutRes_Load((void *)(s_interface_infomatrixex_0002_dat), 0x420, (void *)(1)) ||
            !LayoutRes_Load((void *)(s_interface_infomatrixex_0003_dat), 0x421, (void *)(1)) ||
            !LayoutRes_Load((void *)(s_interface_infomatrixex_0004_dat), 0x422, (void *)(1)) ||
            !ResTable_Add(s_interface_infomatrixex_0001_mob, 0x420) ||
            !ResTable_Add(s_interface_infomatrixex_0002_mob, 0x421) ||
            !ResTable_Add(s_interface_infomatrixex_0003_mob, 0x422) ||
            !ResTable_Add(s_interface_infomatrixex_0004_mob, 0x423) ||
            !TexBank_Load((void *)(s_interface_infomatrixex_0000_txb), 0x13D, 0)) {
            InfoMatrix_SetState(&menu->state, &InfoMatrix_Unload_method, 0);
            break;
        }
        if (!LayoutRes_CenterScripts(0x41F) || !LayoutRes_CenterScripts(0x420) || !LayoutRes_CenterScripts(0x421) ||
            !LayoutRes_CenterScripts(0x422)) {
            InfoMatrix_SetState(&menu->state, &InfoMatrix_Unload_method, 0);
            return;
        }
        InfoMatrix_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        if (!FileRef_Load(
                s_interface_infomatrixex_msg_bin, &g_InfoMatrixFiles.records, &g_InfoMatrixFiles.records.size)) {
            InfoMatrix_SetState(&menu->state, &InfoMatrix_Unload_method, 0);
            break;
        }
        ScreenState *sequence = &menu->state;
        FileRef_Set(((char *)&menu->text), g_InfoMatrixFiles.records.data, g_InfoMatrixFiles.records.size);
        for (int i = 0; i < 8; ++i) {
            g_InfoMatrixFiles.models[i] = File_Load((void *)(g_InfoMatrixDataPaths[i]), 0, 0, -1, 0, 0);
            g_InfoMatrixFiles.images[i] = File_Load((void *)(g_InfoMatrixTextPaths[i]), 0, 0, -1, 0, 0);
        }
        for (int i = 0; i < 8; ++i)
            ((void **)&menu->texts)[i] = g_InfoMatrixFiles.images[i];
        for (unsigned int i = 0; i < 8; ++i)
            TexBank_Load((void *)(g_InfoMatrixTexPaths[i]), i + 0x13E, 0);
        InfoMatrix_SetState(sequence, &InfoMatrix_UpdateOpen_method, 0);
        break;
    }
    }
}
}
